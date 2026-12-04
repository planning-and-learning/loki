// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef LOKI_FORMALISM_EFFECT_ONE_OF_DATA_HPP_
#define LOKI_FORMALISM_EFFECT_ONE_OF_DATA_HPP_

#include "loki/formalism/declarations.hpp"
#include "loki/formalism/effects.hpp"

#include <optional>
#include <string>
#include <tuple>
#include <urd/elements/flat_containers.hpp>
#include <urd/repr/sequences/sequence.hpp>
#include <urd/store.hpp>
#include <utility>
#include <variant>
#include <vector>

namespace urd
{

template<>
struct data<::loki::formalism::Effect<::loki::formalism::OneOfTag>>
{
    urd::key<::loki::formalism::Effect<::loki::formalism::OneOfTag>> index;
    ::loki::formalism::EffectList effects;

    data() = default;

    data(::loki::formalism::EffectList effects_) : index(), effects(std::move(effects_)) {}

    data(const data& other) = delete;
    data& operator=(const data& other) = delete;
    data(data&& other) = default;
    data& operator=(data&& other) = default;
    ~data() = default;

    static constexpr auto fields() noexcept { return urd::Fields<urd::field<"effects", &data::effects>> {}; }

    static constexpr auto identifying_members() noexcept { return urd::Members<&data::effects> {}; }

    static constexpr auto cista_members() noexcept { return urd::Members<&data::index, &data::effects> {}; }

    [[nodiscard]] urd::key<::loki::formalism::Effect<::loki::formalism::OneOfTag>> key() const noexcept
    { return urd::key<::loki::formalism::Effect<::loki::formalism::OneOfTag>>(index); }
};

}

#endif
