// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef LOKI_FORMALISM_DOMAIN_BUILDER_HPP_
#define LOKI_FORMALISM_DOMAIN_BUILDER_HPP_

#include "loki/formalism/domain_data.hpp"

#include <urd/elements/pack.hpp>
#include <urd/elements/children.hpp>

namespace urd
{

/// The builder of Domain: its record's members, each the counterpart of its record's.
template<typename C>
struct builder<::loki::formalism::Domain, C>
{
    urd::key<::loki::formalism::Domain> index;
    urd::flat_string name;
    std::vector<urd::child<::loki::formalism::Requirement, C>> requirements;
    std::vector<urd::child<::loki::formalism::Type, C>> types;
    std::vector<urd::child<::loki::formalism::Object, C>> constants;
    std::vector<urd::child<::loki::formalism::Predicate, C>> predicates;
    std::vector<urd::child<::loki::formalism::FunctionSkeleton, C>> functions;
    std::vector<urd::child<::loki::formalism::Action, C>> actions;
    std::vector<urd::child<::loki::formalism::DurativeAction, C>> durative_actions;
    std::vector<urd::child<::loki::formalism::Axiom, C>> axioms;
    std::optional<urd::child_variant<boost::mp11::mp_transform<::loki::formalism::Constraint, ::loki::formalism::ConstraintTags>, C>> constraints;

    static constexpr auto fields() noexcept
    {
        return urd::Fields<urd::field<"name", &builder::name>,
                           urd::field<"requirements", &builder::requirements>,
                           urd::field<"types", &builder::types>,
                           urd::field<"constants", &builder::constants>,
                           urd::field<"predicates", &builder::predicates>,
                           urd::field<"functions", &builder::functions>,
                           urd::field<"actions", &builder::actions>,
                           urd::field<"durative_actions", &builder::durative_actions>,
                           urd::field<"axioms", &builder::axioms>,
                           urd::field<"constraints", &builder::constraints>> {};
    }

    static constexpr auto identifying_members() noexcept
    {
        return urd::Members<&builder::name,
                            &builder::requirements,
                            &builder::types,
                            &builder::constants,
                            &builder::predicates,
                            &builder::functions,
                            &builder::actions,
                            &builder::durative_actions,
                            &builder::axioms,
                            &builder::constraints> {};
    }
};

}

#endif
