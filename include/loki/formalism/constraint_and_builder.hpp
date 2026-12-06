// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef LOKI_FORMALISM_CONSTRAINT_AND_BUILDER_HPP_
#define LOKI_FORMALISM_CONSTRAINT_AND_BUILDER_HPP_

#include "loki/formalism/constraint_and_data.hpp"

#include <urd/elements/pack.hpp>
#include <urd/elements/children.hpp>
#include <urd/repr/sequences/sequence.hpp>
#include <urd/store.hpp>

namespace urd
{

/// The builder of Constraint<AndTag>: its record's members, each the counterpart of its record's.
template<typename C>
struct builder<::loki::formalism::Constraint<::loki::formalism::AndTag>, C>
{
    urd::key<::loki::formalism::Constraint<::loki::formalism::AndTag>> index;
    urd::Store<urd::sequence<urd::child_variant<boost::mp11::mp_transform<::loki::formalism::Constraint, ::loki::formalism::ConstraintTags>, C>>> constraints;

    static constexpr auto fields() noexcept { return urd::Fields<urd::field<"constraints", &builder::constraints>> {}; }

    static constexpr auto identifying_members() noexcept { return urd::Members<&builder::constraints> {}; }
};

}

#endif
