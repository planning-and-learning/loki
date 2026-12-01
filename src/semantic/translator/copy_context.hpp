// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef LOKI_SEMANTIC_TRANSLATOR_COPY_CONTEXT_HPP_
#define LOKI_SEMANTIC_TRANSLATOR_COPY_CONTEXT_HPP_

#include "common.hpp"
#include "loki/formalism/conditions.hpp"
#include "loki/formalism/repository.hpp"

#include <string>
#include <urd/repr/maps/std_map.hpp>
#include <urd/repr/maps/unordered_flat_map.hpp>
#include <urd/repr/sequences/sequence.hpp>
#include <urd/repr/values/std_set.hpp>
#include <urd/repr/values/unordered_flat_set.hpp>
#include <urd/repr/wrappers/scoped.hpp>
#include <urd/store.hpp>
#include <utility>

namespace loki::semantic::detail
{

using ScopedFreeParameter = std::pair<formalism::ParameterView, formalism::VariableView>;
using GeneratedUniversalConditionKey = std::pair<urd::Store<urd::sequence<ScopedFreeParameter>>, formalism::ConditionView>;

struct CopyContext
{
    formalism::Builder builder;
    std::shared_ptr<TranslationStorage> storage;
    urd::Store<urd::map<formalism::VariableView, size_t>> num_quantifications;
    /// The parameters in scope with their variables, innermost scope last.
    urd::Store<urd::sequence<ScopedFreeParameter>> active_parameters;
    /// The size of active_parameters at the start of each open scope, innermost last.
    urd::Store<urd::sequence<size_t>> active_parameter_scopes;
    /// The renamed variables in force: an inner quantifier's binding shadows an outer one until its scope ends.
    urd::Store<urd::map<formalism::VariableView, formalism::VariableView>, urd::scoped> variable_bindings;
    /// The targets of the bindings shadowed in the open scopes, by name: still taken while their scope is open.
    urd::Store<urd::map<std::string, formalism::VariableView>, urd::scoped> shadowed_variable_names;
    urd::Store<urd::set<std::string>> renamed_variable_names;
    urd::Store<urd::set<std::string>> used_predicate_names;
    urd::Store<urd::sequence<formalism::PredicateView>> generated_predicates;
    urd::Store<urd::sequence<formalism::AxiomView>> generated_axioms;
    urd::Store<urd::map<GeneratedUniversalConditionKey, formalism::ConditionView>> generated_universal_conditions;
    urd::Store<urd::map<GeneratedUniversalConditionKey, formalism::ConditionView>> generated_choice_conditions;
    urd::Store<urd::map<GeneratedUniversalConditionKey, formalism::ConditionView>> generated_timed_conditions;
    urd::Store<urd::map<GeneratedUniversalConditionKey, formalism::ConditionView>> generated_preference_conditions;
    size_t num_generated_axioms = 0;
    urd::Store<urd::map<formalism::TypeView, formalism::PredicateView>> type_predicates;
    bool compile_typing = true;
    /// Whether renaming uniquifies the binders of constraints (TranslatorOptions::uniquify_constraint_variables).
    bool uniquify_constraint_variables = false;
    /// Whether the binders being renamed are uniquified: each keeps its name only if no enclosing binding and no earlier
    /// binder of its naming scope took it (the binders of a constraint, and of a universal preference of an action).
    bool uniquifying = false;
    /// The names the binders of the naming scope took while uniquifying.
    urd::Store<urd::set<std::string>> binder_names;
    bool renaming_enabled = true;
    TranslationPhase phase = TranslationPhase::ToNegationNormalForm;
};

/// Turns renaming_enabled off until the end of its scope, then restores what it was.
class RenamingDisabled
{
public:
    explicit RenamingDisabled(CopyContext& context) : m_context(context), m_previous(std::exchange(context.renaming_enabled, false)) {}

    RenamingDisabled(const RenamingDisabled&) = delete;
    RenamingDisabled& operator=(const RenamingDisabled&) = delete;
    RenamingDisabled(RenamingDisabled&&) = delete;
    RenamingDisabled& operator=(RenamingDisabled&&) = delete;

    ~RenamingDisabled() { m_context.renaming_enabled = m_previous; }

private:
    CopyContext& m_context;
    bool m_previous;
};

/// Sets uniquifying to `value` until the end of its scope, then restores what it was.
class UniquifyingScope
{
public:
    UniquifyingScope(CopyContext& context, bool value) : m_context(context), m_previous(std::exchange(context.uniquifying, value)) {}

    UniquifyingScope(const UniquifyingScope&) = delete;
    UniquifyingScope& operator=(const UniquifyingScope&) = delete;
    UniquifyingScope(UniquifyingScope&&) = delete;
    UniquifyingScope& operator=(UniquifyingScope&&) = delete;

    ~UniquifyingScope() { m_context.uniquifying = m_previous; }

private:
    CopyContext& m_context;
    bool m_previous;
};

class CopyContextOwner
{
public:
    explicit CopyContextOwner(std::shared_ptr<TranslationStorage> storage, bool compile_typing, TranslationPhase phase, bool uniquify_constraint_variables)
    {
        m_context.storage = std::move(storage);
        m_context.compile_typing = compile_typing;
        m_context.phase = phase;
        m_context.uniquify_constraint_variables = uniquify_constraint_variables;
    }

    CopyContext& context() noexcept { return m_context; }

    [[nodiscard]] const CopyContext& context() const noexcept { return m_context; }

private:
    CopyContext m_context;
};

}  // namespace loki::semantic::detail

#endif
