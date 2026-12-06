// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef LOKI_FORMALISM_EFFECT_FORALL_BUILDER_HPP_
#define LOKI_FORMALISM_EFFECT_FORALL_BUILDER_HPP_

#include "loki/formalism/effect_forall_data.hpp"

#include <urd/elements/pack.hpp>
#include <urd/elements/children.hpp>
#include <urd/repr/sequences/sequence.hpp>
#include <urd/store.hpp>

namespace urd
{

/// The builder of Effect<ForallTag>: its record's members, each the counterpart of its record's.
template<typename C>
struct builder<::loki::formalism::Effect<::loki::formalism::ForallTag>, C>
{
    urd::key<::loki::formalism::Effect<::loki::formalism::ForallTag>> index;
    urd::Store<urd::sequence<urd::child<::loki::formalism::Parameter, C>>> parameters;
    urd::child_variant<boost::mp11::mp_transform<::loki::formalism::Effect, ::loki::formalism::EffectTags>, C> effect;

    static constexpr auto fields() noexcept { return urd::Fields<urd::field<"parameters", &builder::parameters>, urd::field<"effect", &builder::effect>> {}; }

    static constexpr auto identifying_members() noexcept { return urd::Members<&builder::parameters, &builder::effect> {}; }
};

}

#endif
