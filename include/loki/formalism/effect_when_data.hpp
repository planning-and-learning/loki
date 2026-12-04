// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef LOKI_FORMALISM_EFFECT_WHEN_DATA_HPP_
#define LOKI_FORMALISM_EFFECT_WHEN_DATA_HPP_

#include "loki/formalism/conditions.hpp"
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
struct data<::loki::formalism::Effect<::loki::formalism::WhenTag>>
{
    urd::key<::loki::formalism::Effect<::loki::formalism::WhenTag>> index;
    ::loki::formalism::ConditionVariant condition;
    ::loki::formalism::EffectVariant effect;

    data() = default;

    data(::loki::formalism::ConditionVariant condition_, ::loki::formalism::EffectVariant effect_) :
        index(),
        condition(std::move(condition_)),
        effect(std::move(effect_))
    {
    }

    data(const data& other) = delete;
    data& operator=(const data& other) = delete;
    data(data&& other) = default;
    data& operator=(data&& other) = default;
    ~data() = default;

    static constexpr auto fields() noexcept { return urd::Fields<urd::field<"condition", &data::condition>, urd::field<"effect", &data::effect>> {}; }

    static constexpr auto identifying_members() noexcept { return urd::Members<&data::condition, &data::effect> {}; }

    static constexpr auto cista_members() noexcept { return urd::Members<&data::index, &data::condition, &data::effect> {}; }

    [[nodiscard]] urd::key<::loki::formalism::Effect<::loki::formalism::WhenTag>> key() const noexcept
    { return urd::key<::loki::formalism::Effect<::loki::formalism::WhenTag>>(index); }
};

}

#endif
