// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef LOKI_FORMALISM_EFFECT_PROBABILISTIC_ALTERNATIVE_BUILDER_HPP_
#define LOKI_FORMALISM_EFFECT_PROBABILISTIC_ALTERNATIVE_BUILDER_HPP_

#include "loki/formalism/effect_probabilistic_alternative_data.hpp"

#include <urd/elements/pack.hpp>
#include <urd/elements/children.hpp>

namespace urd
{

/// The builder of EffectProbabilisticAlternative: its record's members, each the counterpart of its record's.
template<typename C>
struct builder<::loki::formalism::EffectProbabilisticAlternative, C>
{
    urd::key<::loki::formalism::EffectProbabilisticAlternative> index;
    double probability = 0.0;
    urd::child_variant<boost::mp11::mp_transform<::loki::formalism::Effect, ::loki::formalism::EffectTags>, C> effect;

    static constexpr auto fields() noexcept { return urd::Fields<urd::field<"probability", &builder::probability>, urd::field<"effect", &builder::effect>> {}; }

    static constexpr auto identifying_members() noexcept { return urd::Members<&builder::probability, &builder::effect> {}; }
};

}

#endif
