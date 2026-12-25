// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef LOKI_SEMANTIC_TRANSLATOR_SPLIT_DISJUNCTIVE_CONDITIONS_TRANSLATOR_HPP_
#define LOKI_SEMANTIC_TRANSLATOR_SPLIT_DISJUNCTIVE_CONDITIONS_TRANSLATOR_HPP_

#include "copy_translator_component.hpp"

#include <cstddef>
#include <type_traits>
#include <urd/elements/flat_containers.hpp>
#include <urd/repr/maps/unordered_flat_map.hpp>
#include <urd/repr/sequences/sequence.hpp>
#include <urd/repr/values/std_set.hpp>
#include <urd/repr/values/unordered_flat_set.hpp>
#include <urd/store.hpp>
#include <variant>

namespace loki::semantic::detail
{

template<typename Derived>
class SplitDisjunctiveConditionsTranslator : public CopyTranslatorComponent<Derived, SplitDisjunctiveConditionsTranslator<Derived>>
{
public:
    explicit SplitDisjunctiveConditionsTranslator(CopyContext& context) :
        CopyTranslatorComponent<Derived, SplitDisjunctiveConditionsTranslator<Derived>>(context)
    {
    }

    void split_disjunctive_actions(formalism::EntityListView<formalism::Action> actions,
                                   urd::Sequence<urd::child<formalism::Action, formalism::Repository>>& result);
    void split_disjunctive_axioms(formalism::EntityListView<formalism::Axiom> axioms,
                                  urd::Sequence<urd::child<formalism::Axiom, formalism::Repository>>& result);

    /// Each durative action whose duration constraint holds k comparisons (!= ?duration e) split exactly into its 2^k
    /// variants, each != one of (< ?duration e) and (> ?duration e): a duration differs from e exactly when it is below or
    /// above it. The others kept as they are.
    void split_duration_inequalities(formalism::EntityListView<formalism::DurativeAction> actions,
                                     urd::Sequence<urd::child<formalism::DurativeAction, formalism::Repository>>& result);

private:
    /// The comparisons with != in a duration constraint (its conjunctions and timed parts walked).
    [[nodiscard]] std::size_t count_duration_inequalities(formalism::ConditionView condition) const;

    /// The duration constraint with its i-th != (in count_duration_inequalities' order, `next` the next one's i)
    /// replaced by < where bit i of `mask` is set, else by >.
    formalism::ConditionView strict_duration_variant(formalism::ConditionView condition, std::size_t mask, std::size_t& next);
};

template<typename Derived>
void SplitDisjunctiveConditionsTranslator<Derived>::split_disjunctive_actions(formalism::EntityListView<formalism::Action> actions,
                                                                              urd::Sequence<urd::child<formalism::Action, formalism::Repository>>& result)
{
    result.clear();
    auto seen = urd::Set<formalism::ActionView> {};
    for (auto action : actions)
    {
        if (const auto precondition_view = action.precondition())
        {
            const auto precondition = this->self().flatten_condition(precondition_view.value());
            if (const auto condition_or = this->self().as_or(precondition))
            {
                for (auto part : condition_or->conditions())
                {
                    auto action_data = formalism::checkout<formalism::Action>(this->copy_context().builder);
                    action_data->name = action.name();
                    action_data->original_name = action.original_name();
                    for (auto parameter : action.parameters())
                        action_data->parameters.push_back(parameter.index());
                    action_data->original_arity = action.original_arity();
                    urd::assign(action_data->precondition, part);
                    urd::assign(action_data->effect, action.effect());
                    this->self().push_unique(result,
                                             seen,
                                             this->copy_context().storage->repository.insert(*action_data, this->copy_context().storage->builder).first);
                }
                continue;
            }
        }
        this->self().push_unique(result, seen, action);
    }
}

template<typename Derived>
void SplitDisjunctiveConditionsTranslator<Derived>::split_disjunctive_axioms(formalism::EntityListView<formalism::Axiom> axioms,
                                                                             urd::Sequence<urd::child<formalism::Axiom, formalism::Repository>>& result)
{
    result.clear();
    auto seen = urd::Set<formalism::AxiomView> {};
    for (auto axiom : axioms)
    {
        const auto condition = this->self().flatten_condition(axiom.condition());
        if (const auto condition_or = this->self().as_or(condition))
        {
            for (auto part : condition_or->conditions())
            {
                auto axiom_data = formalism::checkout<formalism::Axiom>(this->copy_context().builder);
                for (auto parameter : axiom.parameters())
                    axiom_data->parameters.push_back(parameter.index());
                axiom_data->original_arity = axiom.original_arity();
                axiom_data->head = axiom.head().index();
                urd::assign(axiom_data->condition, part);
                this->self().push_unique(result,
                                         seen,
                                         this->copy_context().storage->repository.insert(*axiom_data, this->copy_context().storage->builder).first);
            }
        }
        else
        {
            this->self().push_unique(result, seen, axiom);
        }
    }
}

template<typename Derived>
void SplitDisjunctiveConditionsTranslator<Derived>::split_duration_inequalities(
    formalism::EntityListView<formalism::DurativeAction> actions,
    urd::Sequence<urd::child<formalism::DurativeAction, formalism::Repository>>& result)
{
    result.clear();
    auto seen = urd::Set<formalism::DurativeActionView> {};
    for (auto action : actions)
    {
        const auto duration = action.duration();
        const auto count = duration.has_value() ? count_duration_inequalities(duration.value()) : std::size_t { 0 };
        if (count == 0)
        {
            this->self().push_unique(result, seen, action);
            continue;
        }
        for (auto mask = std::size_t { 0 }; mask < (std::size_t { 1 } << count); ++mask)
        {
            auto next = std::size_t { 0 };
            const auto variant = strict_duration_variant(duration.value(), mask, next);
            auto action_data = formalism::checkout<formalism::DurativeAction>(this->copy_context().builder);
            action_data->name = action.name();
            action_data->original_name = action.original_name();
            for (auto parameter : action.parameters())
                action_data->parameters.push_back(parameter.index());
            action_data->original_arity = action.original_arity();
            urd::assign(action_data->duration, variant);
            if (const auto condition = action.condition())
                urd::assign(action_data->condition, condition.value());
            if (const auto effect = action.effect())
                urd::assign(action_data->effect, effect.value());
            this->self().push_unique(result, seen, this->copy_context().storage->repository.insert(*action_data, this->copy_context().storage->builder).first);
        }
    }
}

template<typename Derived>
std::size_t SplitDisjunctiveConditionsTranslator<Derived>::count_duration_inequalities(formalism::ConditionView condition) const
{
    return std::visit(
        [this]<typename C>(const C& part) -> std::size_t
        {
            if constexpr (std::is_same_v<C, formalism::EntityView<formalism::Condition<formalism::AndTag>>>)
            {
                auto count = std::size_t { 0 };
                for (const auto nested : part.conditions())
                    count += count_duration_inequalities(nested);
                return count;
            }
            else if constexpr (std::is_same_v<C, formalism::EntityView<formalism::Condition<formalism::TimedTag>>>)
                return count_duration_inequalities(part.condition());
            else if constexpr (std::is_same_v<C, formalism::EntityView<formalism::Condition<formalism::NumericConstraintTag>>>)
                return part.comparator() == formalism::BinaryComparator::Ne ? 1 : 0;
            else
                return 0;
        },
        condition);
}

template<typename Derived>
formalism::ConditionView
SplitDisjunctiveConditionsTranslator<Derived>::strict_duration_variant(formalism::ConditionView condition, std::size_t mask, std::size_t& next)
{
    auto& repository = this->copy_context().storage->repository;
    auto& builder = this->copy_context().storage->builder;
    return std::visit(
        [&]<typename C>(const C& part) -> formalism::ConditionView
        {
            if constexpr (std::is_same_v<C, formalism::EntityView<formalism::Condition<formalism::AndTag>>>)
            {
                auto data = formalism::checkout<formalism::Condition<formalism::AndTag>>(this->copy_context().builder);
                for (const auto nested : part.conditions())
                    urd::append(data->conditions, strict_duration_variant(nested, mask, next));
                return formalism::ConditionView(repository.insert(*data, builder).first);
            }
            else if constexpr (std::is_same_v<C, formalism::EntityView<formalism::Condition<formalism::TimedTag>>>)
            {
                const auto nested = strict_duration_variant(part.condition(), mask, next);
                auto data = formalism::checkout<formalism::Condition<formalism::TimedTag>>(this->copy_context().builder);
                data->time = part.time();
                urd::assign(data->condition, nested);
                return formalism::ConditionView(repository.insert(*data, builder).first);
            }
            else if constexpr (std::is_same_v<C, formalism::EntityView<formalism::Condition<formalism::NumericConstraintTag>>>)
            {
                if (part.comparator() != formalism::BinaryComparator::Ne)
                    return formalism::ConditionView(part);
                const auto below = ((mask >> next++) & 1U) != 0;
                auto data = formalism::checkout<formalism::Condition<formalism::NumericConstraintTag>>(this->copy_context().builder);
                data->comparator = below ? formalism::BinaryComparator::Lt : formalism::BinaryComparator::Gt;
                urd::assign(data->left, part.left());
                urd::assign(data->right, part.right());
                return formalism::ConditionView(repository.insert(*data, builder).first);
            }
            else
                return formalism::ConditionView(part);
        },
        condition);
}

}  // namespace loki::semantic::detail

#endif
