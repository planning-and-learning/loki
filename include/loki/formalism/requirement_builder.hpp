// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef LOKI_FORMALISM_REQUIREMENT_BUILDER_HPP_
#define LOKI_FORMALISM_REQUIREMENT_BUILDER_HPP_

#include "loki/formalism/requirement_data.hpp"

#include <urd/elements/builder.hpp>
#include <urd/elements/children.hpp>

namespace urd
{

/// The builder of Requirement: its record's members, each in its built form (urd::built_t).
template<typename C>
struct builder<::loki::formalism::Requirement, C>
{
    urd::key<::loki::formalism::Requirement> index;
    urd::built_t<::loki::formalism::RequirementKind, C> kind {};

    static constexpr auto fields() noexcept { return urd::Fields<urd::field<"kind", &builder::kind>> {}; }

    static constexpr auto identifying_members() noexcept { return urd::Members<&builder::kind> {}; }
};

}

#endif
