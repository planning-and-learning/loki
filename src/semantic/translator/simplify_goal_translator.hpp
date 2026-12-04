// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef LOKI_SEMANTIC_TRANSLATOR_SIMPLIFY_GOAL_TRANSLATOR_HPP_
#define LOKI_SEMANTIC_TRANSLATOR_SIMPLIFY_GOAL_TRANSLATOR_HPP_

#include "copy_translator_component.hpp"
#include "loki/formalism/preferences.hpp"

namespace loki::semantic::detail
{

template<typename Derived>
class SimplifyGoalTranslator : public CopyTranslatorComponent<Derived, SimplifyGoalTranslator<Derived>>
{
public:
    explicit SimplifyGoalTranslator(CopyContext& context) : CopyTranslatorComponent<Derived, SimplifyGoalTranslator<Derived>>(context) {}

    formalism::ConditionView make_generated_goal_condition(formalism::ConditionVariant condition);
    formalism::ConditionView simplify_goal_condition(formalism::ConditionView condition);
    formalism::ConditionView simplify_goal_condition_node(formalism::ConditionView condition,
                                                          formalism::EntityView<formalism::Condition<formalism::LiteralTag>>);
    formalism::ConditionView simplify_goal_condition_node(formalism::ConditionView condition,
                                                          formalism::EntityView<formalism::Condition<formalism::NumericConstraintTag>>);
    formalism::ConditionView simplify_goal_condition_node(formalism::ConditionView, formalism::EntityView<formalism::Condition<formalism::AndTag>> node);
    /// A preference counts its violations: it stays in the goal (its condition is a conjunction already).
    formalism::ConditionView simplify_goal_condition_node(formalism::ConditionView condition,
                                                          formalism::EntityView<formalism::Condition<formalism::PreferenceTag>>);
    template<typename T>
    formalism::ConditionView simplify_goal_condition_node(formalism::ConditionView condition, T);
};

template<typename Derived>
formalism::ConditionView SimplifyGoalTranslator<Derived>::simplify_goal_condition_node(formalism::ConditionView condition,
                                                                                       formalism::EntityView<formalism::Condition<formalism::PreferenceTag>>)
{ return condition; }

template<typename Derived>
formalism::ConditionView SimplifyGoalTranslator<Derived>::make_generated_goal_condition(formalism::ConditionVariant condition)
{
    const auto name = urd::flat_string(this->self().next_generated_predicate_name("loki-goal-"));
    auto predicate_data = formalism::checkout<formalism::Predicate>(this->copy_context().builder);
    predicate_data->name = name;
    const auto predicate = this->copy_context().storage->repository.insert(*predicate_data, this->copy_context().storage->builder).first;
    auto atom_data = formalism::checkout<formalism::Atom>(this->copy_context().builder);
    atom_data->predicate = predicate.index();
    const auto atom = this->copy_context().storage->repository.insert(*atom_data, this->copy_context().storage->builder).first.index();
    auto literal_data = formalism::checkout<formalism::Literal>(this->copy_context().builder);
    literal_data->atom = atom;
    literal_data->polarity = true;
    const auto literal = this->copy_context().storage->repository.insert(*literal_data, this->copy_context().storage->builder).first.index();
    auto axiom_data = formalism::checkout<formalism::Axiom>(this->copy_context().builder);
    axiom_data->original_arity = 0;
    axiom_data->head = literal;
    urd::assign(axiom_data->condition, condition);
    const auto axiom = this->copy_context().storage->repository.insert(*axiom_data, this->copy_context().storage->builder).first;
    this->copy_context().generated_predicates.push_back(predicate);
    this->copy_context().generated_axioms.push_back(axiom);
    auto condition_data = formalism::checkout<formalism::Condition<formalism::LiteralTag>>(this->copy_context().builder);
    condition_data->literal = literal;
    return formalism::ConditionView(this->copy_context().storage->repository.insert(*condition_data, this->copy_context().storage->builder).first);
}

template<typename Derived>
formalism::ConditionView SimplifyGoalTranslator<Derived>::simplify_goal_condition(formalism::ConditionView condition)
{
    return std::visit([&](const auto& node) { return this->self().simplify_goal_condition_node(condition, node); }, condition);
}

template<typename Derived>
formalism::ConditionView SimplifyGoalTranslator<Derived>::simplify_goal_condition_node(formalism::ConditionView condition,
                                                                                       formalism::EntityView<formalism::Condition<formalism::LiteralTag>>)
{ return condition; }

template<typename Derived>
formalism::ConditionView
SimplifyGoalTranslator<Derived>::simplify_goal_condition_node(formalism::ConditionView condition,
                                                              formalism::EntityView<formalism::Condition<formalism::NumericConstraintTag>>)
{ return condition; }

template<typename Derived>
formalism::ConditionView SimplifyGoalTranslator<Derived>::simplify_goal_condition_node(formalism::ConditionView,
                                                                                       formalism::EntityView<formalism::Condition<formalism::AndTag>> node)
{
    auto data = formalism::checkout<formalism::Condition<formalism::AndTag>>(this->copy_context().builder);
    for (auto child : node.conditions())
        this->self().append_conjunct(*data, this->self().simplify_goal_condition(child));
    return this->self().make_conjunction(*data);
}

template<typename Derived>
template<typename T>
formalism::ConditionView SimplifyGoalTranslator<Derived>::simplify_goal_condition_node(formalism::ConditionView condition, T)
{
    // A universal preference is a preference per binding: it stays in the goal.
    if (formalism::contains_preference(condition))
        return condition;
    return this->self().make_generated_goal_condition(urd::detail::as_member<formalism::ConditionVariant>(condition));
}

}  // namespace loki::semantic::detail

#endif
