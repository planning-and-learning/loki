// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef LOKI_FORMALISM_EFFECT_WHEN_BUILDER_HPP_
#define LOKI_FORMALISM_EFFECT_WHEN_BUILDER_HPP_

#include "loki/formalism/effect_when_data.hpp"

#include <urd/elements/builder.hpp>
#include <urd/elements/children.hpp>

namespace urd
{

/// The builder of Effect<WhenTag>: its record's members, each in its built form (urd::built_t).
template<typename C>
struct builder<::loki::formalism::Effect<::loki::formalism::WhenTag>, C>
{
    urd::key<::loki::formalism::Effect<::loki::formalism::WhenTag>> index;
    urd::built_t<::loki::formalism::ConditionVariant, C> condition;
    urd::built_t<::loki::formalism::EffectVariant, C> effect;

    static constexpr auto fields() noexcept { return urd::Fields<urd::field<"condition", &builder::condition>, urd::field<"effect", &builder::effect>> {}; }

    static constexpr auto identifying_members() noexcept { return urd::Members<&builder::condition, &builder::effect> {}; }
};

}

#endif
