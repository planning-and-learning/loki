// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef LOKI_FORMALISM_TASK_DATA_HPP_
#define LOKI_FORMALISM_TASK_DATA_HPP_

#include "loki/formalism/conditions.hpp"
#include "loki/formalism/constraints.hpp"
#include "loki/formalism/declarations.hpp"
#include "loki/formalism/effects.hpp"

#include <cista/containers/optional.h>
#include <cista/containers/string.h>
#include <optional>
#include <string>
#include <tuple>
#include <urd/elements/flat_containers.hpp>
#include <urd/repr/sequences/flat_sequence.hpp>
#include <urd/repr/sequences/sequence.hpp>
#include <urd/store.hpp>
#include <utility>
#include <variant>
#include <vector>

namespace urd
{

template<>
struct data<::loki::formalism::Task>
{
    urd::key<::loki::formalism::Task> index;
    urd::flat_string name;
    urd::index<::loki::formalism::Domain> domain;
    urd::Store<urd::sequence<urd::index<::loki::formalism::Requirement>>, urd::flat> requirements;
    urd::Store<urd::sequence<urd::index<::loki::formalism::Type>>, urd::flat> types;
    urd::Store<urd::sequence<urd::index<::loki::formalism::Predicate>>, urd::flat> predicates;
    urd::Store<urd::sequence<urd::index<::loki::formalism::Object>>, urd::flat> objects;
    urd::Store<urd::sequence<urd::index<::loki::formalism::Literal>>, urd::flat> initial_literals;
    urd::Store<urd::sequence<urd::index<::loki::formalism::InitialFunctionValue>>, urd::flat> initial_function_values;
    urd::Store<urd::sequence<urd::index<::loki::formalism::TimedInitialLiteral>>, urd::flat> timed_initial_literals;
    urd::Store<urd::sequence<urd::index<::loki::formalism::Effect<::loki::formalism::ProbabilisticTag>>>, urd::flat> initial_effects;
    urd::flat_optional<::loki::formalism::ConditionVariant> goal;
    urd::flat_optional<double> goal_reward;
    urd::flat_optional<urd::index<::loki::formalism::Metric>> metric;
    urd::Store<urd::sequence<urd::index<::loki::formalism::Axiom>>, urd::flat> axioms;
    urd::flat_optional<::loki::formalism::ConstraintVariant> constraints;

    data() = default;

    data(urd::flat_string name_,
         urd::index<::loki::formalism::Domain> domain_,
         urd::Store<urd::sequence<urd::index<::loki::formalism::Requirement>>, urd::flat> requirements_,
         urd::Store<urd::sequence<urd::index<::loki::formalism::Type>>, urd::flat> types_,
         urd::Store<urd::sequence<urd::index<::loki::formalism::Predicate>>, urd::flat> predicates_,
         urd::Store<urd::sequence<urd::index<::loki::formalism::Object>>, urd::flat> objects_,
         urd::Store<urd::sequence<urd::index<::loki::formalism::Literal>>, urd::flat> initial_literals_,
         urd::Store<urd::sequence<urd::index<::loki::formalism::InitialFunctionValue>>, urd::flat> initial_function_values_,
         urd::Store<urd::sequence<urd::index<::loki::formalism::TimedInitialLiteral>>, urd::flat> timed_initial_literals_,
         urd::Store<urd::sequence<urd::index<::loki::formalism::Effect<::loki::formalism::ProbabilisticTag>>>, urd::flat> initial_effects_,
         urd::flat_optional<::loki::formalism::ConditionVariant> goal_,
         urd::flat_optional<double> goal_reward_,
         urd::flat_optional<urd::index<::loki::formalism::Metric>> metric_,
         urd::Store<urd::sequence<urd::index<::loki::formalism::Axiom>>, urd::flat> axioms_,
         urd::flat_optional<::loki::formalism::ConstraintVariant> constraints_) :
        index(),
        name(std::move(name_)),
        domain(domain_),
        requirements(std::move(requirements_)),
        types(std::move(types_)),
        predicates(std::move(predicates_)),
        objects(std::move(objects_)),
        initial_literals(std::move(initial_literals_)),
        initial_function_values(std::move(initial_function_values_)),
        timed_initial_literals(std::move(timed_initial_literals_)),
        initial_effects(std::move(initial_effects_)),
        goal(std::move(goal_)),
        goal_reward(std::move(goal_reward_)),
        metric(std::move(metric_)),
        axioms(std::move(axioms_)),
        constraints(std::move(constraints_))
    {
    }

    data(const data& other) = delete;
    data& operator=(const data& other) = delete;
    data(data&& other) noexcept = default;
    data& operator=(data&& other) noexcept = default;
    ~data() = default;

    static constexpr auto fields() noexcept
    {
        return urd::Fields<urd::field<"name", &data::name>,
                           urd::field<"domain", &data::domain>,
                           urd::field<"requirements", &data::requirements>,
                           urd::field<"types", &data::types>,
                           urd::field<"predicates", &data::predicates>,
                           urd::field<"objects", &data::objects>,
                           urd::field<"initial_literals", &data::initial_literals>,
                           urd::field<"initial_function_values", &data::initial_function_values>,
                           urd::field<"timed_initial_literals", &data::timed_initial_literals>,
                           urd::field<"initial_effects", &data::initial_effects>,
                           urd::field<"goal", &data::goal>,
                           urd::field<"goal_reward", &data::goal_reward>,
                           urd::field<"metric", &data::metric>,
                           urd::field<"axioms", &data::axioms>,
                           urd::field<"constraints", &data::constraints>> {};
    }

    static constexpr auto identifying_members() noexcept
    {
        return urd::Members<&data::name,
                            &data::domain,
                            &data::requirements,
                            &data::types,
                            &data::predicates,
                            &data::objects,
                            &data::initial_literals,
                            &data::initial_function_values,
                            &data::timed_initial_literals,
                            &data::initial_effects,
                            &data::goal,
                            &data::goal_reward,
                            &data::metric,
                            &data::axioms,
                            &data::constraints> {};
    }

    static constexpr auto cista_members() noexcept
    {
        return urd::Members<&data::index,
                            &data::name,
                            &data::domain,
                            &data::requirements,
                            &data::types,
                            &data::predicates,
                            &data::objects,
                            &data::initial_literals,
                            &data::initial_function_values,
                            &data::timed_initial_literals,
                            &data::initial_effects,
                            &data::goal,
                            &data::goal_reward,
                            &data::metric,
                            &data::axioms,
                            &data::constraints> {};
    }

    [[nodiscard]] urd::key<::loki::formalism::Task> key() const noexcept { return urd::key<::loki::formalism::Task>(index); }
};

}

#endif
