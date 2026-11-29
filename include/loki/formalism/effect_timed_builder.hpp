// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef LOKI_FORMALISM_EFFECT_TIMED_BUILDER_HPP_
#define LOKI_FORMALISM_EFFECT_TIMED_BUILDER_HPP_

#include "loki/formalism/effect_timed_data.hpp"

#include <urd/elements/builder.hpp>
#include <urd/elements/children.hpp>

namespace urd
{

/// The builder of Effect<TimedTag>: its record's members, each in its built form (urd::built_t).
template<typename C>
struct builder<::loki::formalism::Effect<::loki::formalism::TimedTag>, C>
{
    urd::key<::loki::formalism::Effect<::loki::formalism::TimedTag>> index;
    urd::built_t<::loki::formalism::TimeSpecifier, C> time {};
    urd::built_t<::loki::formalism::EffectVariant, C> effect;

    static constexpr auto fields() noexcept { return urd::Fields<urd::field<"time", &builder::time>, urd::field<"effect", &builder::effect>> {}; }

    static constexpr auto identifying_members() noexcept { return urd::Members<&builder::time, &builder::effect> {}; }
};

}

#endif
