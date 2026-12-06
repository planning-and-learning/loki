// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef LOKI_FORMALISM_TASK_BUILDER_HPP_
#define LOKI_FORMALISM_TASK_BUILDER_HPP_

#include "loki/formalism/task_data.hpp"

#include <urd/elements/pack.hpp>
#include <urd/elements/children.hpp>
#include <urd/repr/sequences/sequence.hpp>
#include <urd/store.hpp>

namespace urd
{

/// The builder of Task: its record's members, each the counterpart of its record's.
template<typename C>
struct builder<::loki::formalism::Task, C>
{
    urd::key<::loki::formalism::Task> index;
    urd::flat_string name;
    urd::child<::loki::formalism::Domain, C> domain;
    urd::Store<urd::sequence<urd::child<::loki::formalism::Requirement, C>>> requirements;
    urd::Store<urd::sequence<urd::child<::loki::formalism::Type, C>>> types;
    urd::Store<urd::sequence<urd::child<::loki::formalism::Predicate, C>>> predicates;
    urd::Store<urd::sequence<urd::child<::loki::formalism::Object, C>>> objects;
    urd::Store<urd::sequence<urd::child<::loki::formalism::Literal, C>>> initial_literals;
    urd::Store<urd::sequence<urd::child<::loki::formalism::InitialFunctionValue, C>>> initial_function_values;
    urd::Store<urd::sequence<urd::child<::loki::formalism::TimedInitialLiteral, C>>> timed_initial_literals;
    urd::Store<urd::sequence<urd::child<::loki::formalism::Effect<::loki::formalism::ProbabilisticTag>, C>>> initial_effects;
    std::optional<urd::child_variant<boost::mp11::mp_transform<::loki::formalism::Condition, ::loki::formalism::ConditionTags>, C>> goal;
    std::optional<double> goal_reward;
    std::optional<urd::child<::loki::formalism::Metric, C>> metric;
    urd::Store<urd::sequence<urd::child<::loki::formalism::Axiom, C>>> axioms;
    std::optional<urd::child_variant<boost::mp11::mp_transform<::loki::formalism::Constraint, ::loki::formalism::ConstraintTags>, C>> constraints;

    static constexpr auto fields() noexcept
    {
        return urd::Fields<urd::field<"name", &builder::name>,
                           urd::field<"domain", &builder::domain>,
                           urd::field<"requirements", &builder::requirements>,
                           urd::field<"types", &builder::types>,
                           urd::field<"predicates", &builder::predicates>,
                           urd::field<"objects", &builder::objects>,
                           urd::field<"initial_literals", &builder::initial_literals>,
                           urd::field<"initial_function_values", &builder::initial_function_values>,
                           urd::field<"timed_initial_literals", &builder::timed_initial_literals>,
                           urd::field<"initial_effects", &builder::initial_effects>,
                           urd::field<"goal", &builder::goal>,
                           urd::field<"goal_reward", &builder::goal_reward>,
                           urd::field<"metric", &builder::metric>,
                           urd::field<"axioms", &builder::axioms>,
                           urd::field<"constraints", &builder::constraints>> {};
    }

    static constexpr auto identifying_members() noexcept
    {
        return urd::Members<&builder::name,
                            &builder::domain,
                            &builder::requirements,
                            &builder::types,
                            &builder::predicates,
                            &builder::objects,
                            &builder::initial_literals,
                            &builder::initial_function_values,
                            &builder::timed_initial_literals,
                            &builder::initial_effects,
                            &builder::goal,
                            &builder::goal_reward,
                            &builder::metric,
                            &builder::axioms,
                            &builder::constraints> {};
    }
};

}

#endif
