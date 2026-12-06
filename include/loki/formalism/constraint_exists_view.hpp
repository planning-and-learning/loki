// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef LOKI_FORMALISM_CONSTRAINT_EXISTS_VIEW_HPP_
#define LOKI_FORMALISM_CONSTRAINT_EXISTS_VIEW_HPP_

#include "loki/formalism/constraint_exists_data.hpp"
#include "loki/formalism/declarations.hpp"

#include <fmt/base.h>
#include <urd/elements/flat_containers.hpp>
#include <urd/elements/view_decl.hpp>
#include <yggdrasil/formalism/declarations.hpp>
#include <yggdrasil/formatting/without_format_spec.hpp>

namespace urd
{
template<typename V>
struct view_mixin<::loki::formalism::Constraint<::loki::formalism::ExistsTag>, V>
{
private:
    [[nodiscard]] const V& self() const noexcept { return static_cast<const V&>(*this); }

public:
    auto parameters() const noexcept { return self().template member<&urd::record_of<V>::parameters>(); }

    auto constraint() const noexcept { return self().template member<&urd::record_of<V>::constraint>(); }
};
}  // namespace urd

/// Written in PDDL (src/formalism/formatter.cpp).
template<>
struct fmt::formatter<loki::formalism::EntityView<loki::formalism::Constraint<loki::formalism::ExistsTag>>, char> : ygg::without_format_spec
{
    fmt::format_context::iterator format(const loki::formalism::EntityView<loki::formalism::Constraint<loki::formalism::ExistsTag>>& value,
                                         fmt::format_context& ctx) const;
};

#endif
