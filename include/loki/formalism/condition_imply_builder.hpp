// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef LOKI_FORMALISM_CONDITION_IMPLY_BUILDER_HPP_
#define LOKI_FORMALISM_CONDITION_IMPLY_BUILDER_HPP_

#include "loki/formalism/condition_imply_data.hpp"

#include <urd/elements/pack.hpp>
#include <urd/elements/children.hpp>

namespace urd
{

/// The builder of Condition<ImplyTag>: its record's members, each the counterpart of its record's.
template<typename C>
struct builder<::loki::formalism::Condition<::loki::formalism::ImplyTag>, C>
{
    urd::key<::loki::formalism::Condition<::loki::formalism::ImplyTag>> index;
    urd::child_variant<boost::mp11::mp_transform<::loki::formalism::Condition, ::loki::formalism::ConditionTags>, C> left;
    urd::child_variant<boost::mp11::mp_transform<::loki::formalism::Condition, ::loki::formalism::ConditionTags>, C> right;

    static constexpr auto fields() noexcept { return urd::Fields<urd::field<"left", &builder::left>, urd::field<"right", &builder::right>> {}; }

    static constexpr auto identifying_members() noexcept { return urd::Members<&builder::left, &builder::right> {}; }
};

}

#endif
