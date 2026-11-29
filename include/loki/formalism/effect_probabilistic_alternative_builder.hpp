// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef LOKI_FORMALISM_EFFECT_PROBABILISTIC_ALTERNATIVE_BUILDER_HPP_
#define LOKI_FORMALISM_EFFECT_PROBABILISTIC_ALTERNATIVE_BUILDER_HPP_

#include "loki/formalism/effect_probabilistic_alternative_data.hpp"

#include <urd/elements/builder.hpp>
#include <urd/elements/children.hpp>

namespace urd
{

/// The builder of EffectProbabilisticAlternative: its record's members, each in its built form (urd::built_t).
template<typename C>
struct builder<::loki::formalism::EffectProbabilisticAlternative, C>
{
    urd::key<::loki::formalism::EffectProbabilisticAlternative> index;
    urd::built_t<double, C> probability = 0.0;
    urd::built_t<::loki::formalism::EffectVariant, C> effect;

    static constexpr auto fields() noexcept { return urd::Fields<urd::field<"probability", &builder::probability>, urd::field<"effect", &builder::effect>> {}; }

    static constexpr auto identifying_members() noexcept { return urd::Members<&builder::probability, &builder::effect> {}; }
};

}

#endif
