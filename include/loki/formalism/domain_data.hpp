// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef LOKI_FORMALISM_DOMAIN_DATA_HPP_
#define LOKI_FORMALISM_DOMAIN_DATA_HPP_

#include "loki/formalism/constraints.hpp"
#include "loki/formalism/declarations.hpp"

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
struct data<::loki::formalism::Domain>
{
    urd::key<::loki::formalism::Domain> index;
    urd::flat_string name;
    urd::Store<urd::sequence<urd::index<::loki::formalism::Requirement>>, urd::flat> requirements;
    urd::Store<urd::sequence<urd::index<::loki::formalism::Type>>, urd::flat> types;
    urd::Store<urd::sequence<urd::index<::loki::formalism::Object>>, urd::flat> constants;
    urd::Store<urd::sequence<urd::index<::loki::formalism::Predicate>>, urd::flat> predicates;
    urd::Store<urd::sequence<urd::index<::loki::formalism::FunctionSkeleton>>, urd::flat> functions;
    urd::Store<urd::sequence<urd::index<::loki::formalism::Action>>, urd::flat> actions;
    urd::Store<urd::sequence<urd::index<::loki::formalism::DurativeAction>>, urd::flat> durative_actions;
    urd::Store<urd::sequence<urd::index<::loki::formalism::Axiom>>, urd::flat> axioms;
    urd::flat_optional<::loki::formalism::ConstraintVariant> constraints;

    data() = default;

    data(urd::flat_string name_,
         urd::Store<urd::sequence<urd::index<::loki::formalism::Requirement>>, urd::flat> requirements_,
         urd::Store<urd::sequence<urd::index<::loki::formalism::Type>>, urd::flat> types_,
         urd::Store<urd::sequence<urd::index<::loki::formalism::Object>>, urd::flat> constants_,
         urd::Store<urd::sequence<urd::index<::loki::formalism::Predicate>>, urd::flat> predicates_,
         urd::Store<urd::sequence<urd::index<::loki::formalism::FunctionSkeleton>>, urd::flat> functions_,
         urd::Store<urd::sequence<urd::index<::loki::formalism::Action>>, urd::flat> actions_,
         urd::Store<urd::sequence<urd::index<::loki::formalism::DurativeAction>>, urd::flat> durative_actions_,
         urd::Store<urd::sequence<urd::index<::loki::formalism::Axiom>>, urd::flat> axioms_,
         urd::flat_optional<::loki::formalism::ConstraintVariant> constraints_) :
        index(),
        name(std::move(name_)),
        requirements(std::move(requirements_)),
        types(std::move(types_)),
        constants(std::move(constants_)),
        predicates(std::move(predicates_)),
        functions(std::move(functions_)),
        actions(std::move(actions_)),
        durative_actions(std::move(durative_actions_)),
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
                           urd::field<"requirements", &data::requirements>,
                           urd::field<"types", &data::types>,
                           urd::field<"constants", &data::constants>,
                           urd::field<"predicates", &data::predicates>,
                           urd::field<"functions", &data::functions>,
                           urd::field<"actions", &data::actions>,
                           urd::field<"durative_actions", &data::durative_actions>,
                           urd::field<"axioms", &data::axioms>,
                           urd::field<"constraints", &data::constraints>> {};
    }

    static constexpr auto identifying_members() noexcept
    {
        return urd::Members<&data::name,
                            &data::requirements,
                            &data::types,
                            &data::constants,
                            &data::predicates,
                            &data::functions,
                            &data::actions,
                            &data::durative_actions,
                            &data::axioms,
                            &data::constraints> {};
    }

    static constexpr auto cista_members() noexcept
    {
        return urd::Members<&data::index,
                            &data::name,
                            &data::requirements,
                            &data::types,
                            &data::constants,
                            &data::predicates,
                            &data::functions,
                            &data::actions,
                            &data::durative_actions,
                            &data::axioms,
                            &data::constraints> {};
    }

    [[nodiscard]] urd::key<::loki::formalism::Domain> key() const noexcept { return urd::key<::loki::formalism::Domain>(index); }
};

}

#endif
