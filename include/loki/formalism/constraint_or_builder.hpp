// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef LOKI_FORMALISM_CONSTRAINT_OR_BUILDER_HPP_
#define LOKI_FORMALISM_CONSTRAINT_OR_BUILDER_HPP_

#include "loki/formalism/constraint_or_data.hpp"

#include <urd/elements/builder.hpp>
#include <urd/elements/children.hpp>

namespace urd
{

/// The builder of Constraint<OrTag>: its record's members, each in its built form (urd::built_t).
template<typename C>
struct builder<::loki::formalism::Constraint<::loki::formalism::OrTag>, C>
{
    urd::key<::loki::formalism::Constraint<::loki::formalism::OrTag>> index;
    urd::built_t<::loki::formalism::ConstraintList, C> constraints;

    static constexpr auto fields() noexcept { return urd::Fields<urd::field<"constraints", &builder::constraints>> {}; }

    static constexpr auto identifying_members() noexcept { return urd::Members<&builder::constraints> {}; }
};

}

#endif
