// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef LOKI_SEMANTIC_TRANSLATOR_COPY_TRANSLATOR_FACADE_HPP_
#define LOKI_SEMANTIC_TRANSLATOR_COPY_TRANSLATOR_FACADE_HPP_

#include "copy_translator_component.hpp"
#include "infer_requirements.hpp"
#include "loki/semantic/errors.hpp"

#include <algorithm>
#include <limits>
#include <urd/elements/flat_containers.hpp>
#include <urd/repr/maps/unordered_flat_map.hpp>
#include <urd/repr/sequences/sequence.hpp>
#include <urd/repr/values/std_set.hpp>
#include <urd/repr/values/unordered_flat_set.hpp>
#include <urd/store.hpp>

namespace loki::semantic::detail
{

template<typename Derived>
class CopyTranslatorFacade : public CopyTranslatorComponent<Derived, CopyTranslatorFacade<Derived>>
{
public:
    explicit CopyTranslatorFacade(CopyContext& context) : CopyTranslatorComponent<Derived, CopyTranslatorFacade<Derived>>(context) {}

    template<typename T>
    void push_unique(urd::Store<urd::sequence<urd::child<T, formalism::Repository>>>& list,
                     urd::Store<urd::set<formalism::EntityView<T>>>& seen,
                     formalism::EntityView<T> value);

    [[nodiscard]] urd::Store<urd::set<std::string>> used_predicate_names() const;

    std::string next_generated_predicate_name(std::string_view prefix);

    std::pair<formalism::DomainView, bool> copy(formalism::DomainView domain);

    std::pair<formalism::TaskView, bool> copy(formalism::TaskView task);
};

template<typename Derived>
template<typename T>
void CopyTranslatorFacade<Derived>::push_unique(urd::Store<urd::sequence<urd::child<T, formalism::Repository>>>& list,
                                                urd::Store<urd::set<formalism::EntityView<T>>>& seen,
                                                formalism::EntityView<T> value)
{
    if (seen.insert(value).second)
        list.push_back(value.index());
}

template<typename Derived>
urd::Store<urd::set<std::string>> CopyTranslatorFacade<Derived>::used_predicate_names() const
{
    auto names = this->copy_context().used_predicate_names;
    if (this->copy_context().storage->translated_domain)
    {
        for (auto predicate : this->copy_context().storage->translated().predicates())
            names.insert(std::string(predicate.name()));
    }
    return names;
}

template<typename Derived>
std::string CopyTranslatorFacade<Derived>::next_generated_predicate_name(std::string_view prefix)
{
    auto used = this->self().used_predicate_names();
    while (true)
    {
        auto name = std::string(prefix) + std::to_string(this->copy_context().num_generated_axioms++);
        if (used.insert(name).second)
        {
            this->copy_context().used_predicate_names.insert(name);
            return name;
        }
    }
}

template<typename Derived>
std::pair<formalism::DomainView, bool> CopyTranslatorFacade<Derived>::copy(formalism::DomainView domain)
{
    if (auto mapped = find_mapped(this->copy_context().storage->maps, domain))
        return { *mapped, false };
    auto data = formalism::checkout<formalism::Domain>(this->copy_context().builder);
    data->name = domain.name();
    this->self().template copy_list<formalism::Requirement>(domain.requirements(), data->requirements);
    this->self().template copy_list<formalism::Type>(domain.types(), data->types);
    this->self().template copy_list<formalism::Object>(domain.constants(), data->constants);
    this->self().template copy_list<formalism::Predicate>(domain.predicates(), data->predicates);
    this->self().template copy_list<formalism::FunctionSkeleton>(domain.functions(), data->functions);
    this->self().template copy_list<formalism::Action>(domain.actions(), data->actions);
    this->self().template copy_list<formalism::DurativeAction>(domain.durative_actions(), data->durative_actions);
    this->self().template copy_list<formalism::Axiom>(domain.axioms(), data->axioms);
    if (const auto constraints = domain.constraints())
    {
        if (this->copy_context().phase == TranslationPhase::RenameQuantifiedVariables && this->copy_context().uniquify_constraint_variables)
        {
            // The domain's constraints: one naming scope.
            this->copy_context().binder_names.clear();
            const auto renamed = this->self().rename_constraint_variables(constraints.value());
            const auto renaming_disabled = RenamingDisabled(this->copy_context());
            urd::assign(data->constraints, this->self().copy(renamed));
        }
        else
            urd::assign(data->constraints, this->self().copy(constraints.value()));
    }
    else
        data->constraints = {};

    auto [copied_domain, copied_inserted] = this->copy_context().storage->repository.insert(*data, this->copy_context().storage->builder);
    this->copy_context().storage->translated_domain = copied_domain;
    data->index = {};

    switch (this->copy_context().phase)
    {
        case TranslationPhase::RemoveUniversalQuantifiers:
            this->self().append_generated_domain_objects(*data);
            break;
        case TranslationPhase::SplitDisjunctiveConditions:
            this->self().split_disjunctive_actions(copied_domain.actions(), data->actions);
            this->self().split_disjunctive_axioms(copied_domain.axioms(), data->axioms);
            this->self().split_duration_inequalities(copied_domain.durative_actions(), data->durative_actions);
            break;
        case TranslationPhase::CompileConditionalEffects:
            this->self().compile_conditional_effect_actions(copied_domain.actions(), data->actions);
            break;
        case TranslationPhase::CompileTyping:
            this->self().compile_typing_to_domain(*data, copied_domain);
            // The derived predicates that guard universal preferences by the types of their parameters.
            this->self().append_generated_domain_objects(*data);
            break;
        case TranslationPhase::MaterializeEquality:
            this->self().add_equality_predicate_to_domain(*data, copied_domain);
            break;
        case TranslationPhase::InferRequirements:
            this->self().set_requirements(infer_requirements(copied_domain), data->requirements);
            break;
        default:
            // data is unchanged since the first insert, so a second insert would only re-canonicalize it.
            remember(this->copy_context().storage->maps, domain, copied_domain);
            return { copied_domain, copied_inserted };
    }

    auto [view, inserted] = this->copy_context().storage->repository.insert(*data, this->copy_context().storage->builder);
    this->copy_context().storage->translated_domain = view;
    remember(this->copy_context().storage->maps, domain, view);
    return { view, inserted || (copied_inserted && view == copied_domain) };
}

template<typename Derived>
std::pair<formalism::TaskView, bool> CopyTranslatorFacade<Derived>::copy(formalism::TaskView task)
{
    if (auto mapped = find_mapped(this->copy_context().storage->maps, task))
        return { *mapped, false };
    auto data = formalism::checkout<formalism::Task>(this->copy_context().builder);
    data->name = task.name();
    data->domain = this->copy_context().storage->translated().index();
    this->self().template copy_list<formalism::Requirement>(task.requirements(), data->requirements);
    this->self().template copy_list<formalism::Object>(task.objects(), data->objects);
    this->self().template copy_list<formalism::Literal>(task.initial_literals(), data->initial_literals);
    this->self().template copy_list<formalism::InitialFunctionValue>(task.initial_function_values(), data->initial_function_values);
    this->self().template copy_list<formalism::TimedInitialLiteral>(task.timed_initial_literals(), data->timed_initial_literals);
    // A probabilistic initial element stays one, its outcomes normalized (EffectTranslator, ToEffectNormalFormTranslator).
    for (auto effect : task.initial_effects())
    {
        const auto copied = this->self().copy(formalism::EffectView(effect));
        if (const auto* probabilistic = std::get_if<formalism::EntityView<formalism::Effect<formalism::ProbabilisticTag>>>(&copied))
            data->initial_effects.emplace_back(probabilistic->index());
        else
        {
            // Normalized to a single certain outcome: a probabilistic element of probability 1.
            auto alternative = formalism::checkout<formalism::EffectProbabilisticAlternative>(this->copy_context().builder);
            alternative->probability = 1.0;
            urd::assign(alternative->effect, copied);
            auto element = formalism::checkout<formalism::Effect<formalism::ProbabilisticTag>>(this->copy_context().builder);
            element->alternatives.emplace_back(
                this->copy_context().storage->repository.insert(*alternative, this->copy_context().storage->builder).first.index());
            data->initial_effects.emplace_back(this->copy_context().storage->repository.insert(*element, this->copy_context().storage->builder).first.index());
        }
    }

    if (this->copy_context().phase == TranslationPhase::RenameQuantifiedVariables && this->copy_context().uniquify_constraint_variables)
    {
        // The task's goal preferences and constraints: one naming scope, after the domain's constraints (their names taken).
        this->copy_context().binder_names.clear();
        if (const auto domain_constraints = this->copy_context().storage->translated().constraints())
            this->self().take_binder_names(domain_constraints.value());
    }
    if (const auto goal = task.goal())
    {
        if (this->copy_context().phase == TranslationPhase::RenameQuantifiedVariables)
        {
            this->copy_context().num_quantifications.clear();
            this->self().enter_variable_scope();
            const auto renamed_goal = this->self().rename_variables(goal.value());
            this->self().leave_variable_scope();
            const auto renaming_disabled = RenamingDisabled(this->copy_context());
            urd::assign(data->goal, this->self().copy(renamed_goal));
        }
        else
        {
            urd::assign(data->goal, this->self().copy(goal.value()));
        }
    }
    else
    {
        data->goal = {};
    }

    data->goal_reward = task.goal_reward();
    if (const auto metric = task.metric())
        urd::assign(data->metric, this->self().copy(metric.value()));
    else
        data->metric = {};
    this->self().template copy_list<formalism::Predicate>(task.predicates(), data->predicates);
    this->self().template copy_list<formalism::Axiom>(task.axioms(), data->axioms);
    this->self().template copy_list<formalism::Type>(task.types(), data->types);
    if (const auto constraints = task.constraints())
    {
        if (this->copy_context().phase == TranslationPhase::RenameQuantifiedVariables && this->copy_context().uniquify_constraint_variables)
        {
            const auto renamed = this->self().rename_constraint_variables(constraints.value());
            const auto renaming_disabled = RenamingDisabled(this->copy_context());
            urd::assign(data->constraints, this->self().copy(renamed));
        }
        else
            urd::assign(data->constraints, this->self().copy(constraints.value()));
    }
    else
        data->constraints = {};

    auto [copied_task, copied_inserted] = this->copy_context().storage->repository.insert(*data, this->copy_context().storage->builder);
    data->index = {};

    switch (this->copy_context().phase)
    {
        case TranslationPhase::RemoveUniversalQuantifiers:
        case TranslationPhase::SimplifyGoal:
        case TranslationPhase::CompileTyping:
        {
            if (this->copy_context().phase == TranslationPhase::SimplifyGoal && data->goal)
                urd::assign(data->goal, this->self().simplify_goal_condition(copied_task.goal().value()));

            // The task's predicates and axioms, then the generated ones not among them, each list written once (urd::store).
            auto existing_predicates = urd::Store<urd::set<formalism::PredicateView>> {};
            auto predicates = urd::Store<urd::sequence<formalism::PredicateView>> {};
            for (auto predicate : copied_task.predicates())
                if (existing_predicates.insert(predicate).second)
                    predicates.push_back(predicate);
            for (auto predicate : this->copy_context().generated_predicates)
                if (existing_predicates.insert(predicate).second)
                    predicates.push_back(predicate);
            urd::assign(data->predicates, predicates);

            auto existing_axioms = urd::Store<urd::set<formalism::AxiomView>> {};
            auto axioms = urd::Store<urd::sequence<formalism::AxiomView>> {};
            for (auto axiom : copied_task.axioms())
                if (existing_axioms.insert(axiom).second)
                    axioms.push_back(axiom);
            for (auto axiom : this->copy_context().generated_axioms)
                if (existing_axioms.insert(axiom).second)
                    axioms.push_back(axiom);
            urd::assign(data->axioms, axioms);
            // After the merge, which rewrites the predicates: the type predicates of the task's own types join them.
            if (this->copy_context().phase == TranslationPhase::CompileTyping)
                this->self().initialize_type_literals(*data, task);
            break;
        }
        case TranslationPhase::SplitDisjunctiveConditions:
            this->self().split_disjunctive_axioms(copied_task.axioms(), data->axioms);
            break;
        case TranslationPhase::MaterializeEquality:
            this->self().materialize_equality(*data, task);
            break;
        case TranslationPhase::EvaluateInitialFunctionValues:
            this->self().evaluate_initial_function_values(copied_task.initial_function_values(), data->initial_function_values);
            break;
        case TranslationPhase::InferRequirements:
            this->self().set_requirements(infer_requirements(copied_task, this->copy_context().storage->translated()), data->requirements);
            break;
        default:
            // data is unchanged since the first insert, so a second insert would only re-canonicalize it.
            remember(this->copy_context().storage->maps, task, copied_task);
            return { copied_task, copied_inserted };
    }

    auto [view, inserted] = this->copy_context().storage->repository.insert(*data, this->copy_context().storage->builder);
    remember(this->copy_context().storage->maps, task, view);
    return { view, inserted || (copied_inserted && view == copied_task) };
}

}  // namespace loki::semantic::detail

#endif
