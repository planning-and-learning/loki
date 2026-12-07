// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef LOKI_SEMANTIC_TRANSLATOR_RENAME_QUANTIFIED_VARIABLES_TRANSLATOR_HPP_
#define LOKI_SEMANTIC_TRANSLATOR_RENAME_QUANTIFIED_VARIABLES_TRANSLATOR_HPP_

#include "copy_translator_component.hpp"
#include "loki/formalism/constraints.hpp"
#include "loki/formalism/preferences.hpp"

#include <string>
#include <urd/elements/flat_containers.hpp>
#include <variant>

namespace loki::semantic::detail
{

template<typename Derived>
class RenameQuantifiedVariablesTranslator : public CopyTranslatorComponent<Derived, RenameQuantifiedVariablesTranslator<Derived>>
{
public:
    explicit RenameQuantifiedVariablesTranslator(CopyContext& context) : CopyTranslatorComponent<Derived, RenameQuantifiedVariablesTranslator<Derived>>(context)
    {
    }

    void enter_variable_scope();
    void leave_variable_scope();
    /// Binds source to target in the innermost scope, unless that scope bound source already.
    void bind_variable(formalism::VariableView source, formalism::VariableView target);

    /// Every entity below an action, an axiom, a goal or a constraint: its children renamed in a scope of its own, so that
    /// the parameters of a binder (its first children) bind their variables for its other children only.
    template<typename T>
    formalism::EntityView<T> rename_variables(formalism::EntityView<T> source)
    { return rename_children(source); }

    /// A universal condition: its binders uniquified where it quantifies a preference (uniquify_constraint_variables), as a
    /// constraint's are; renamed as any other otherwise.
    formalism::EntityView<formalism::Condition<formalism::ForallTag>>
    rename_variables(formalism::EntityView<formalism::Condition<formalism::ForallTag>> source);
    /// A preference of a condition: the binders of its condition are not uniquified (they become the body of a generated
    /// axiom). A state formula of a constraint's are: its existentials become the constraint's own.
    formalism::EntityView<formalism::Condition<formalism::PreferenceTag>>
    rename_variables(formalism::EntityView<formalism::Condition<formalism::PreferenceTag>> source);
    template<typename... Vs>
    std::variant<Vs...> rename_variables(const std::variant<Vs...>& source);
    /// A bound variable is renamed to its binding's target, a free one copied.
    formalism::VariableView rename_variables(formalism::VariableView source);
    /// A parameter binds its variable to a fresh one, in the scope of the binder it belongs to.
    formalism::ParameterView rename_variables(formalism::ParameterView source);

    /// Declarations and constants hold no quantified variables: copied.
    formalism::PredicateView rename_variables(formalism::PredicateView source) { return this->self().copy(source); }

    formalism::FunctionSkeletonView rename_variables(formalism::FunctionSkeletonView source) { return this->self().copy(source); }

    formalism::TypeView rename_variables(formalism::TypeView source) { return this->self().copy(source); }

    formalism::ObjectView rename_variables(formalism::ObjectView source) { return this->self().copy(source); }

    formalism::EntityView<formalism::FunctionExpression<formalism::NumberTag>>
    rename_variables(formalism::EntityView<formalism::FunctionExpression<formalism::NumberTag>> source)
    { return this->self().copy(source); }

    formalism::ActionView rename_action_variables(formalism::ActionView source);
    formalism::AxiomView rename_axiom_variables(formalism::AxiomView source);
    /// Constraints (a domain's, or a task's): their binders uniquified in the naming scope (uniquify_constraint_variables).
    formalism::ConstraintView rename_constraint_variables(formalism::ConstraintView source);
    /// Takes the names of the binders of `source` (a domain's constraints, when a task's are uniquified after them).
    void take_binder_names(formalism::ConstraintView source);

private:
    template<typename T>
    formalism::EntityView<T> rename_children(formalism::EntityView<T> source);

    formalism::VariableView fresh_variable(formalism::VariableView source);
};

template<typename Derived>
void RenameQuantifiedVariablesTranslator<Derived>::enter_variable_scope()
{
    this->copy_context().variable_bindings.push_scope();
    this->copy_context().shadowed_variable_names.push_scope();
}

template<typename Derived>
void RenameQuantifiedVariablesTranslator<Derived>::leave_variable_scope()
{
    this->copy_context().variable_bindings.pop_scope();
    this->copy_context().shadowed_variable_names.pop_scope();
}

template<typename Derived>
void RenameQuantifiedVariablesTranslator<Derived>::bind_variable(formalism::VariableView source, formalism::VariableView target)
{
    auto& bindings = this->copy_context().variable_bindings;
    if (bindings.bound_in_scope(source))
        return;
    if (const auto outer = bindings.find(source); outer != bindings.end())
        this->copy_context().shadowed_variable_names.insert_or_assign(std::string(outer->second.name()), outer->second);
    bindings.insert_or_assign(source, target);
}

template<typename Derived>
formalism::VariableView RenameQuantifiedVariablesTranslator<Derived>::rename_variables(formalism::VariableView source)
{
    const auto& bindings = this->copy_context().variable_bindings;
    if (const auto mapped = bindings.find(source); mapped != bindings.end())
        return mapped->second;
    return this->self().copy(source);
}

template<typename Derived>
formalism::VariableView RenameQuantifiedVariablesTranslator<Derived>::fresh_variable(formalism::VariableView source)
{
    // Pure capture avoidance: keep the name unless this binding shadows an enclosing one.
    // Sibling scopes may share names; the existential-lifting phase uniquifies where scopes
    // actually merge, which keeps renaming idempotent across repeated translations.
    // Uniquifying (a constraint's binders): keep it also only if no earlier binder of the naming scope took it. A second
    // translation finds every such name taken once, and keeps them all.
    auto& binder_names = this->copy_context().binder_names;
    const auto uniquifying = this->copy_context().uniquifying;
    if (!this->copy_context().variable_bindings.contains(source) && (!uniquifying || !binder_names.contains(std::string(source.name()))))
    {
        if (uniquifying)
            binder_names.insert(std::string(source.name()));
        return this->self().copy(source);
    }

    // Pick the first suffix that neither an enclosing binding nor an earlier rename in this
    // action uses; earlier renames may later be lifted into the action parameters, so reusing
    // one would shadow it on the next translation and break idempotence.
    auto taken = this->copy_context().renamed_variable_names;
    for (const auto& [_, target] : this->copy_context().variable_bindings)
        taken.insert(std::string(target.name()));
    for (const auto& [name, _] : this->copy_context().shadowed_variable_names)
        taken.insert(name);
    if (uniquifying)
        for (const auto& name : binder_names)
            taken.insert(name);
    for (auto k = std::size_t { 0 };; ++k)
    {
        auto name = std::string(source.name()) + "_" + std::to_string(k);
        if (!taken.contains(name))
        {
            this->copy_context().renamed_variable_names.insert(name);
            if (uniquifying)
                binder_names.insert(name);
            auto data = formalism::checkout<formalism::Variable>(this->copy_context().builder);
            data->name = urd::flat_string(name);
            return this->copy_context().storage->repository.insert(*data, this->copy_context().storage->builder).first;
        }
    }
}

template<typename Derived>
formalism::ParameterView RenameQuantifiedVariablesTranslator<Derived>::rename_variables(formalism::ParameterView source)
{
    const auto variable = this->self().fresh_variable(source.variable());
    this->self().bind_variable(source.variable(), variable);
    auto data = formalism::checkout<formalism::Parameter>(this->copy_context().builder);
    data->variable = variable.index();
    this->self().template copy_list<formalism::Type>(source.types(), data->types);
    return this->copy_context().storage->repository.insert(*data, this->copy_context().storage->builder).first;
}

template<typename Derived>
template<typename T>
formalism::EntityView<T> RenameQuantifiedVariablesTranslator<Derived>::rename_children(formalism::EntityView<T> source)
{
    this->self().enter_variable_scope();
    const auto target = rebuild(*this->copy_context().storage, source, [&](auto child) { return this->self().rename_variables(child); });
    this->self().leave_variable_scope();
    return target;
}

template<typename Derived>
template<typename... Vs>
std::variant<Vs...> RenameQuantifiedVariablesTranslator<Derived>::rename_variables(const std::variant<Vs...>& source)
{
    return std::visit([&](auto alternative) -> std::variant<Vs...> { return this->self().rename_variables(alternative); }, source);
}

template<typename Derived>
formalism::EntityView<formalism::Condition<formalism::ForallTag>>
RenameQuantifiedVariablesTranslator<Derived>::rename_variables(formalism::EntityView<formalism::Condition<formalism::ForallTag>> source)
{
    const auto scope =
        UniquifyingScope(this->copy_context(), this->copy_context().uniquify_constraint_variables && formalism::contains_preference(source.condition()));
    return rename_children(source);
}

template<typename Derived>
formalism::EntityView<formalism::Condition<formalism::PreferenceTag>>
RenameQuantifiedVariablesTranslator<Derived>::rename_variables(formalism::EntityView<formalism::Condition<formalism::PreferenceTag>> source)
{
    const auto scope = UniquifyingScope(this->copy_context(), false);
    return rename_children(source);
}

template<typename Derived>
formalism::ActionView RenameQuantifiedVariablesTranslator<Derived>::rename_action_variables(formalism::ActionView source)
{
    this->copy_context().num_quantifications.clear();
    this->copy_context().renamed_variable_names.clear();
    this->copy_context().binder_names.clear();
    return this->self().rename_variables(source);
}

template<typename Derived>
formalism::AxiomView RenameQuantifiedVariablesTranslator<Derived>::rename_axiom_variables(formalism::AxiomView source)
{
    this->copy_context().num_quantifications.clear();
    this->copy_context().renamed_variable_names.clear();
    this->copy_context().binder_names.clear();
    return this->self().rename_variables(source);
}

template<typename Derived>
formalism::ConstraintView RenameQuantifiedVariablesTranslator<Derived>::rename_constraint_variables(formalism::ConstraintView source)
{
    this->copy_context().num_quantifications.clear();
    this->copy_context().renamed_variable_names.clear();
    const auto scope = UniquifyingScope(this->copy_context(), this->copy_context().uniquify_constraint_variables);
    this->self().enter_variable_scope();
    const auto target = this->self().rename_variables(source);
    this->self().leave_variable_scope();
    return target;
}

template<typename Derived>
void RenameQuantifiedVariablesTranslator<Derived>::take_binder_names(formalism::ConstraintView source)
{
    std::visit(
        [&](const auto& node)
        {
            using Node = std::decay_t<decltype(node)>;
            if constexpr (std::same_as<Node, formalism::EntityView<formalism::Constraint<formalism::ExistsTag>>>
                          || std::same_as<Node, formalism::EntityView<formalism::Constraint<formalism::ForallTag>>>)
            {
                for (const auto parameter : node.parameters())
                    this->copy_context().binder_names.insert(std::string(parameter.variable().name()));
                take_binder_names(node.constraint());
            }
            else if constexpr (std::same_as<Node, formalism::EntityView<formalism::Constraint<formalism::AndTag>>>
                               || std::same_as<Node, formalism::EntityView<formalism::Constraint<formalism::OrTag>>>
                               || std::same_as<Node, formalism::EntityView<formalism::Constraint<formalism::ModalTag>>>)
            {
                for (const auto child : node.constraints())
                    take_binder_names(child);
            }
            else if constexpr (std::same_as<Node, formalism::EntityView<formalism::Constraint<formalism::NotTag>>>
                               || std::same_as<Node, formalism::EntityView<formalism::Constraint<formalism::PreferenceTag>>>)
                take_binder_names(node.constraint());
        },
        source);
}

}  // namespace loki::semantic::detail

#endif
