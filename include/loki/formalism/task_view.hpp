// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef LOKI_FORMALISM_TASK_VIEW_HPP_
#define LOKI_FORMALISM_TASK_VIEW_HPP_

#include "loki/formalism/declarations.hpp"
#include "loki/formalism/task_data.hpp"

#include <fmt/base.h>
#include <urd/elements/flat_containers.hpp>
#include <urd/elements/view_decl.hpp>
#include <yggdrasil/formalism/declarations.hpp>
#include <yggdrasil/formatting/without_format_spec.hpp>

namespace urd
{
template<typename V>
struct view_mixin<::loki::formalism::Task, V>
{
    const auto& name() const noexcept { return member<&record_of<V>::name>(*this); }

    auto domain() const noexcept { return member<&record_of<V>::domain>(*this); }

    auto requirements() const noexcept { return member<&record_of<V>::requirements>(*this); }

    auto types() const noexcept { return member<&record_of<V>::types>(*this); }

    auto predicates() const noexcept { return member<&record_of<V>::predicates>(*this); }

    auto objects() const noexcept { return member<&record_of<V>::objects>(*this); }

    auto initial_literals() const noexcept { return member<&record_of<V>::initial_literals>(*this); }

    auto initial_function_values() const noexcept { return member<&record_of<V>::initial_function_values>(*this); }

    auto timed_initial_literals() const noexcept { return member<&record_of<V>::timed_initial_literals>(*this); }

    auto initial_effects() const noexcept { return member<&record_of<V>::initial_effects>(*this); }

    auto goal() const noexcept { return member<&record_of<V>::goal>(*this); }

    auto goal_reward() const noexcept { return member<&record_of<V>::goal_reward>(*this); }

    auto metric() const noexcept { return member<&record_of<V>::metric>(*this); }

    auto axioms() const noexcept { return member<&record_of<V>::axioms>(*this); }

    auto constraints() const noexcept { return member<&record_of<V>::constraints>(*this); }
};
}  // namespace urd

/// Written in PDDL (src/formalism/formatter.cpp).
template<>
struct fmt::formatter<loki::formalism::TaskView, char> : ygg::without_format_spec
{
    fmt::format_context::iterator format(const loki::formalism::TaskView& value, fmt::format_context& ctx) const;
};

#endif
