// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef LOKI_FORMALISM_EFFECT_TIMED_DATA_HPP_
#define LOKI_FORMALISM_EFFECT_TIMED_DATA_HPP_

#include "loki/formalism/declarations.hpp"
#include "loki/formalism/effects.hpp"

#include <urd/elements/flat_containers.hpp>
#include <utility>

namespace urd
{

/// An effect of a durative action that happens at its start or at its end.
template<>
struct data<::loki::formalism::Effect<::loki::formalism::TimedTag>>
{
    urd::key<::loki::formalism::Effect<::loki::formalism::TimedTag>> index;
    ::loki::formalism::TimeSpecifier time {};
    ::loki::formalism::EffectVariant effect;

    data() = default;

    data(::loki::formalism::TimeSpecifier time_, ::loki::formalism::EffectVariant effect_) : index(), time(time_), effect(std::move(effect_)) {}

    data(const data& other) = delete;
    data& operator=(const data& other) = delete;
    data(data&& other) = default;
    data& operator=(data&& other) = default;
    ~data() = default;

    static constexpr auto fields() noexcept { return urd::Fields<urd::field<"time", &data::time>, urd::field<"effect", &data::effect>> {}; }

    static constexpr auto identifying_members() noexcept { return urd::Members<&data::time, &data::effect> {}; }

    static constexpr auto cista_members() noexcept { return urd::Members<&data::index, &data::time, &data::effect> {}; }

    [[nodiscard]] urd::key<::loki::formalism::Effect<::loki::formalism::TimedTag>> key() const noexcept
    { return urd::key<::loki::formalism::Effect<::loki::formalism::TimedTag>>(index); }
};

}

#endif
