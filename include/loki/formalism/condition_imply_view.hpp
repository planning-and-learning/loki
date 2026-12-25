// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef LOKI_FORMALISM_CONDITION_IMPLY_VIEW_HPP_
#define LOKI_FORMALISM_CONDITION_IMPLY_VIEW_HPP_

#include "loki/formalism/condition_imply_data.hpp"
#include "loki/formalism/declarations.hpp"

#include <fmt/base.h>
#include <urd/elements/flat_containers.hpp>
#include <urd/elements/view_decl.hpp>
#include <yggdrasil/formalism/declarations.hpp>
#include <yggdrasil/formatting/without_format_spec.hpp>

namespace urd
{
template<typename V>
struct view_mixin<::loki::formalism::Condition<::loki::formalism::ImplyTag>, V>
{
    auto left() const noexcept { return member<&record_of<V>::left>(*this); }

    auto right() const noexcept { return member<&record_of<V>::right>(*this); }
};
}  // namespace urd

/// Written in PDDL (src/formalism/formatter.cpp).
template<>
struct fmt::formatter<loki::formalism::EntityView<loki::formalism::Condition<loki::formalism::ImplyTag>>, char> : ygg::without_format_spec
{
    fmt::format_context::iterator format(const loki::formalism::EntityView<loki::formalism::Condition<loki::formalism::ImplyTag>>& value,
                                         fmt::format_context& ctx) const;
};

#endif
