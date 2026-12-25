// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef LOKI_FORMALISM_CONDITION_NUMERIC_CONSTRAINT_VIEW_HPP_
#define LOKI_FORMALISM_CONDITION_NUMERIC_CONSTRAINT_VIEW_HPP_

#include "loki/formalism/condition_numeric_constraint_data.hpp"
#include "loki/formalism/declarations.hpp"

#include <fmt/base.h>
#include <urd/elements/flat_containers.hpp>
#include <urd/elements/view_decl.hpp>
#include <yggdrasil/formalism/declarations.hpp>
#include <yggdrasil/formatting/without_format_spec.hpp>

namespace urd
{
template<typename V>
struct view_mixin<::loki::formalism::Condition<::loki::formalism::NumericConstraintTag>, V>
{
    auto comparator() const noexcept { return member<&record_of<V>::comparator>(*this); }

    auto left() const noexcept { return member<&record_of<V>::left>(*this); }

    auto right() const noexcept { return member<&record_of<V>::right>(*this); }
};
}  // namespace urd

/// Written in PDDL (src/formalism/formatter.cpp).
template<>
struct fmt::formatter<loki::formalism::EntityView<loki::formalism::Condition<loki::formalism::NumericConstraintTag>>, char> : ygg::without_format_spec
{
    fmt::format_context::iterator format(const loki::formalism::EntityView<loki::formalism::Condition<loki::formalism::NumericConstraintTag>>& value,
                                         fmt::format_context& ctx) const;
};

#endif
