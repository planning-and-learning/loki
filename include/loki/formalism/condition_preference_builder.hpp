// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef LOKI_FORMALISM_CONDITION_PREFERENCE_BUILDER_HPP_
#define LOKI_FORMALISM_CONDITION_PREFERENCE_BUILDER_HPP_

#include "loki/formalism/condition_preference_data.hpp"

#include <urd/elements/pack.hpp>
#include <urd/elements/children.hpp>

namespace urd
{

/// The builder of Condition<PreferenceTag>: its record's members, each the counterpart of its record's.
template<typename C>
struct builder<::loki::formalism::Condition<::loki::formalism::PreferenceTag>, C>
{
    urd::key<::loki::formalism::Condition<::loki::formalism::PreferenceTag>> index;
    urd::flat_string name;
    urd::child_variant<boost::mp11::mp_transform<::loki::formalism::Condition, ::loki::formalism::ConditionTags>, C> condition;

    static constexpr auto fields() noexcept { return urd::Fields<urd::field<"name", &builder::name>, urd::field<"condition", &builder::condition>> {}; }

    static constexpr auto identifying_members() noexcept { return urd::Members<&builder::name, &builder::condition> {}; }
};

}

#endif
