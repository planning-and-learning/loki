// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef LOKI_FORMALISM_EFFECT_ONE_OF_BUILDER_HPP_
#define LOKI_FORMALISM_EFFECT_ONE_OF_BUILDER_HPP_

#include "loki/formalism/effect_one_of_data.hpp"

#include <urd/elements/pack.hpp>
#include <urd/elements/children.hpp>
#include <urd/repr/sequences/sequence.hpp>
#include <urd/store.hpp>

namespace urd
{

/// The builder of Effect<OneOfTag>: its record's members, each the counterpart of its record's.
template<typename C>
struct builder<::loki::formalism::Effect<::loki::formalism::OneOfTag>, C>
{
    urd::key<::loki::formalism::Effect<::loki::formalism::OneOfTag>> index;
    urd::Store<urd::sequence<urd::child_variant<boost::mp11::mp_transform<::loki::formalism::Effect, ::loki::formalism::EffectTags>, C>>> effects;

    static constexpr auto fields() noexcept { return urd::Fields<urd::field<"effects", &builder::effects>> {}; }

    static constexpr auto identifying_members() noexcept { return urd::Members<&builder::effects> {}; }
};

}

#endif
