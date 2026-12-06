// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef LOKI_FORMALISM_INITIAL_FUNCTION_VALUE_VIEW_HPP_
#define LOKI_FORMALISM_INITIAL_FUNCTION_VALUE_VIEW_HPP_

#include "loki/formalism/declarations.hpp"
#include "loki/formalism/initial_function_value_data.hpp"

#include <fmt/base.h>
#include <urd/elements/flat_containers.hpp>
#include <urd/elements/view_decl.hpp>
#include <yggdrasil/formalism/declarations.hpp>
#include <yggdrasil/formatting/without_format_spec.hpp>

namespace urd
{
template<typename V>
struct view_mixin<::loki::formalism::InitialFunctionValue, V>
{
private:
    [[nodiscard]] const V& self() const noexcept { return static_cast<const V&>(*this); }

public:
    auto function() const noexcept { return self().template member<&urd::record_of<V>::function>(); }

    auto value() const noexcept { return self().template member<&urd::record_of<V>::value>(); }
};
}  // namespace urd

/// Written in PDDL (src/formalism/formatter.cpp).
template<>
struct fmt::formatter<loki::formalism::InitialFunctionValueView, char> : ygg::without_format_spec
{
    fmt::format_context::iterator format(const loki::formalism::InitialFunctionValueView& value, fmt::format_context& ctx) const;
};

#endif
