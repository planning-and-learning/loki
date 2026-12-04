// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef LOKI_FORMALISM_EFFECT_PROBABILISTIC_ALTERNATIVE_DATA_HPP_
#define LOKI_FORMALISM_EFFECT_PROBABILISTIC_ALTERNATIVE_DATA_HPP_

#include "loki/formalism/declarations.hpp"
#include "loki/formalism/effects.hpp"

#include <optional>
#include <string>
#include <tuple>
#include <urd/elements/flat_containers.hpp>
#include <utility>
#include <variant>
#include <vector>

namespace urd
{

template<>
struct data<::loki::formalism::EffectProbabilisticAlternative>
{
    urd::key<::loki::formalism::EffectProbabilisticAlternative> index;
    double probability = 0.0;
    ::loki::formalism::EffectVariant effect;

    data() = default;

    data(double probability_, ::loki::formalism::EffectVariant effect_) : index(), probability(probability_), effect(std::move(effect_)) {}

    data(const data& other) = delete;
    data& operator=(const data& other) = delete;
    data(data&& other) = default;
    data& operator=(data&& other) = default;
    ~data() = default;

    static constexpr auto fields() noexcept { return urd::Fields<urd::field<"probability", &data::probability>, urd::field<"effect", &data::effect>> {}; }

    static constexpr auto identifying_members() noexcept { return urd::Members<&data::probability, &data::effect> {}; }

    static constexpr auto cista_members() noexcept { return urd::Members<&data::index, &data::probability, &data::effect> {}; }

    [[nodiscard]] urd::key<::loki::formalism::EffectProbabilisticAlternative> key() const noexcept
    { return urd::key<::loki::formalism::EffectProbabilisticAlternative>(index); }
};

}

#endif
