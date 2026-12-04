// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef LOKI_FORMALISM_CONDITION_NUMERIC_CONSTRAINT_BUILDER_HPP_
#define LOKI_FORMALISM_CONDITION_NUMERIC_CONSTRAINT_BUILDER_HPP_

#include "loki/formalism/condition_numeric_constraint_data.hpp"

#include <urd/elements/pack.hpp>
#include <urd/elements/children.hpp>

namespace urd
{

/// The builder of Condition<NumericConstraintTag>: its record's members, each the counterpart of its record's.
template<typename C>
struct builder<::loki::formalism::Condition<::loki::formalism::NumericConstraintTag>, C>
{
    urd::key<::loki::formalism::Condition<::loki::formalism::NumericConstraintTag>> index;
    ::loki::formalism::BinaryComparator comparator {};
    urd::child_variant<::loki::formalism::FunctionExpressionTypes, C> left;
    urd::child_variant<::loki::formalism::FunctionExpressionTypes, C> right;

    static constexpr auto fields() noexcept
    { return urd::Fields<urd::field<"comparator", &builder::comparator>, urd::field<"left", &builder::left>, urd::field<"right", &builder::right>> {}; }

    static constexpr auto identifying_members() noexcept { return urd::Members<&builder::comparator, &builder::left, &builder::right> {}; }
};

}

#endif
