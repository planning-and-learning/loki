// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef LOKI_FORMALISM_ACTION_VIEW_HPP_
#define LOKI_FORMALISM_ACTION_VIEW_HPP_

#include "loki/formalism/action_data.hpp"
#include "loki/formalism/declarations.hpp"

#include <fmt/base.h>
#include <urd/elements/flat_containers.hpp>
#include <urd/elements/view_decl.hpp>
#include <yggdrasil/formalism/declarations.hpp>
#include <yggdrasil/formatting/without_format_spec.hpp>

namespace urd
{
template<typename V>
struct view_mixin<::loki::formalism::Action, V>
{
    const auto& name() const noexcept { return member<&record_of<V>::name>(*this); }

    const auto& original_name() const noexcept { return member<&record_of<V>::original_name>(*this); }

    auto parameters() const noexcept { return member<&record_of<V>::parameters>(*this); }

    auto original_arity() const noexcept { return member<&record_of<V>::original_arity>(*this); }

    auto precondition() const noexcept { return member<&record_of<V>::precondition>(*this); }

    auto effect() const noexcept { return member<&record_of<V>::effect>(*this); }

    auto arity() const noexcept { return parameters().size(); }

    static constexpr auto functions() noexcept { return urd::Functions<urd::function<"arity", &view_mixin::arity>> {}; }
};
}  // namespace urd

/// Written in PDDL (src/formalism/formatter.cpp).
template<>
struct fmt::formatter<loki::formalism::ActionView, char> : ygg::without_format_spec
{
    fmt::format_context::iterator format(const loki::formalism::ActionView& value, fmt::format_context& ctx) const;
};

#endif
