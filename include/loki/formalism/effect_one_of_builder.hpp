// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef LOKI_FORMALISM_EFFECT_ONE_OF_BUILDER_HPP_
#define LOKI_FORMALISM_EFFECT_ONE_OF_BUILDER_HPP_

#include "loki/formalism/effect_one_of_data.hpp"

#include <urd/elements/builder.hpp>
#include <urd/elements/children.hpp>

namespace urd
{

/// The builder of Effect<OneOfTag>: its record's members, each in its built form (urd::built_t).
template<typename C>
struct builder<::loki::formalism::Effect<::loki::formalism::OneOfTag>, C>
{
    urd::key<::loki::formalism::Effect<::loki::formalism::OneOfTag>> index;
    urd::built_t<::loki::formalism::EffectList, C> effects;

    static constexpr auto fields() noexcept { return urd::Fields<urd::field<"effects", &builder::effects>> {}; }

    static constexpr auto identifying_members() noexcept { return urd::Members<&builder::effects> {}; }
};

}

#endif
