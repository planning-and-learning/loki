// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef LOKI_FORMALISM_DURATIVE_ACTION_BUILDER_HPP_
#define LOKI_FORMALISM_DURATIVE_ACTION_BUILDER_HPP_

#include "loki/formalism/durative_action_data.hpp"

#include <urd/elements/pack.hpp>
#include <urd/elements/children.hpp>
#include <urd/repr/sequences/sequence.hpp>
#include <urd/store.hpp>

namespace urd
{

/// The builder of DurativeAction: its record's members, each the counterpart of its record's.
template<typename C>
struct builder<::loki::formalism::DurativeAction, C>
{
    urd::key<::loki::formalism::DurativeAction> index;
    urd::flat_string name;
    urd::flat_string original_name;
    urd::Store<urd::sequence<urd::child<::loki::formalism::Parameter, C>>> parameters;
    ygg::uint_t original_arity = 0;
    std::optional<urd::child_variant<boost::mp11::mp_transform<::loki::formalism::Condition, ::loki::formalism::ConditionTags>, C>> duration;
    std::optional<urd::child_variant<boost::mp11::mp_transform<::loki::formalism::Condition, ::loki::formalism::ConditionTags>, C>> condition;
    std::optional<urd::child_variant<boost::mp11::mp_transform<::loki::formalism::Effect, ::loki::formalism::EffectTags>, C>> effect;

    static constexpr auto fields() noexcept
    {
        return urd::Fields<urd::field<"name", &builder::name>,
                           urd::field<"original_name", &builder::original_name>,
                           urd::field<"parameters", &builder::parameters>,
                           urd::field<"original_arity", &builder::original_arity>,
                           urd::field<"duration", &builder::duration>,
                           urd::field<"condition", &builder::condition>,
                           urd::field<"effect", &builder::effect>> {};
    }

    static constexpr auto identifying_members() noexcept
    {
        return urd::
            Members<&builder::original_name, &builder::parameters, &builder::original_arity, &builder::duration, &builder::condition, &builder::effect> {};
    }
};

}

#endif
