// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef LOKI_FORMALISM_CONSTRAINT_PREFERENCE_BUILDER_HPP_
#define LOKI_FORMALISM_CONSTRAINT_PREFERENCE_BUILDER_HPP_

#include "loki/formalism/constraint_preference_data.hpp"

#include <urd/elements/builder.hpp>
#include <urd/elements/children.hpp>

namespace urd
{

/// The builder of Constraint<PreferenceTag>: its record's members, each in its built form (urd::built_t).
template<typename C>
struct builder<::loki::formalism::Constraint<::loki::formalism::PreferenceTag>, C>
{
    urd::key<::loki::formalism::Constraint<::loki::formalism::PreferenceTag>> index;
    urd::built_t<urd::flat_string, C> name;
    urd::built_t<::loki::formalism::ConstraintVariant, C> constraint;

    static constexpr auto fields() noexcept { return urd::Fields<urd::field<"name", &builder::name>, urd::field<"constraint", &builder::constraint>> {}; }

    static constexpr auto identifying_members() noexcept { return urd::Members<&builder::name, &builder::constraint> {}; }
};

}

#endif
