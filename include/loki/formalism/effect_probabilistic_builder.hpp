// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef LOKI_FORMALISM_EFFECT_PROBABILISTIC_BUILDER_HPP_
#define LOKI_FORMALISM_EFFECT_PROBABILISTIC_BUILDER_HPP_

#include "loki/formalism/effect_probabilistic_data.hpp"

#include <urd/elements/pack.hpp>
#include <urd/elements/children.hpp>
#include <urd/repr/sequences/sequence.hpp>
#include <urd/store.hpp>

namespace urd
{

/// The builder of Effect<ProbabilisticTag>: its record's members, each the counterpart of its record's.
template<typename C>
struct builder<::loki::formalism::Effect<::loki::formalism::ProbabilisticTag>, C>
{
    urd::key<::loki::formalism::Effect<::loki::formalism::ProbabilisticTag>> index;
    urd::Store<urd::sequence<urd::child<::loki::formalism::EffectProbabilisticAlternative, C>>> alternatives;

    static constexpr auto fields() noexcept { return urd::Fields<urd::field<"alternatives", &builder::alternatives>> {}; }

    static constexpr auto identifying_members() noexcept { return urd::Members<&builder::alternatives> {}; }
};

}

#endif
