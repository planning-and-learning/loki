// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef LOKI_FORMALISM_DOMAIN_VIEW_HPP_
#define LOKI_FORMALISM_DOMAIN_VIEW_HPP_

#include "loki/formalism/declarations.hpp"
#include "loki/formalism/domain_data.hpp"

#include <fmt/base.h>
#include <urd/elements/flat_containers.hpp>
#include <urd/elements/view_decl.hpp>
#include <yggdrasil/formalism/declarations.hpp>
#include <yggdrasil/formatting/without_format_spec.hpp>

namespace urd
{
template<typename V>
struct view_mixin<::loki::formalism::Domain, V>
{
    const auto& name() const noexcept { return member<&record_of<V>::name>(*this); }

    auto requirements() const noexcept { return member<&record_of<V>::requirements>(*this); }

    auto types() const noexcept { return member<&record_of<V>::types>(*this); }

    auto constants() const noexcept { return member<&record_of<V>::constants>(*this); }

    auto predicates() const noexcept { return member<&record_of<V>::predicates>(*this); }

    auto functions() const noexcept { return member<&record_of<V>::functions>(*this); }

    auto actions() const noexcept { return member<&record_of<V>::actions>(*this); }

    auto durative_actions() const noexcept { return member<&record_of<V>::durative_actions>(*this); }

    auto axioms() const noexcept { return member<&record_of<V>::axioms>(*this); }

    auto constraints() const noexcept { return member<&record_of<V>::constraints>(*this); }
};
}  // namespace urd

/// Written in PDDL (src/formalism/formatter.cpp).
template<>
struct fmt::formatter<loki::formalism::DomainView, char> : ygg::without_format_spec
{
    fmt::format_context::iterator format(const loki::formalism::DomainView& value, fmt::format_context& ctx) const;
};

#endif
