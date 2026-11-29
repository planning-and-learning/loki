// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef LOKI_FORMALISM_CONSTRAINT_STATE_BUILDER_HPP_
#define LOKI_FORMALISM_CONSTRAINT_STATE_BUILDER_HPP_

#include "loki/formalism/constraint_state_data.hpp"

#include <urd/elements/builder.hpp>
#include <urd/elements/children.hpp>

namespace urd
{

/// The builder of Constraint<StateTag>: its record's members, each in its built form (urd::built_t).
template<typename C>
struct builder<::loki::formalism::Constraint<::loki::formalism::StateTag>, C>
{
    urd::key<::loki::formalism::Constraint<::loki::formalism::StateTag>> index;
    urd::built_t<::loki::formalism::ConditionVariant, C> condition;

    static constexpr auto fields() noexcept { return urd::Fields<urd::field<"condition", &builder::condition>> {}; }

    static constexpr auto identifying_members() noexcept { return urd::Members<&builder::condition> {}; }
};

}

#endif
