// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef LOKI_FORMALISM_DURATIVE_ACTION_VIEW_HPP_
#define LOKI_FORMALISM_DURATIVE_ACTION_VIEW_HPP_

#include "loki/formalism/declarations.hpp"
#include "loki/formalism/durative_action_data.hpp"

#include <fmt/base.h>
#include <urd/elements/flat_containers.hpp>
#include <urd/elements/view_decl.hpp>
#include <yggdrasil/formalism/declarations.hpp>
#include <yggdrasil/formatting/without_format_spec.hpp>

namespace urd
{
template<typename V>
struct view_mixin<::loki::formalism::DurativeAction, V>
{
    const auto& name() const noexcept { return member<&record_of<V>::name>(*this); }

    const auto& original_name() const noexcept { return member<&record_of<V>::original_name>(*this); }

    auto parameters() const noexcept { return member<&record_of<V>::parameters>(*this); }

    auto original_arity() const noexcept { return member<&record_of<V>::original_arity>(*this); }

    auto duration() const noexcept { return member<&record_of<V>::duration>(*this); }

    auto condition() const noexcept { return member<&record_of<V>::condition>(*this); }

    auto effect() const noexcept { return member<&record_of<V>::effect>(*this); }

    auto arity() const noexcept { return parameters().size(); }

    static constexpr auto functions() noexcept { return urd::Functions<urd::function<"arity", &view_mixin::arity>> {}; }
};
}  // namespace urd

/// Written in PDDL (src/formalism/formatter.cpp).
template<>
struct fmt::formatter<loki::formalism::DurativeActionView, char> : ygg::without_format_spec
{
    fmt::format_context::iterator format(const loki::formalism::DurativeActionView& value, fmt::format_context& ctx) const;
};

#endif
