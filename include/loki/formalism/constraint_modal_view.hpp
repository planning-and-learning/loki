// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef LOKI_FORMALISM_CONSTRAINT_MODAL_VIEW_HPP_
#define LOKI_FORMALISM_CONSTRAINT_MODAL_VIEW_HPP_

#include "loki/formalism/constraint_modal_data.hpp"
#include "loki/formalism/declarations.hpp"

#include <fmt/base.h>
#include <urd/elements/flat_containers.hpp>
#include <urd/elements/view_decl.hpp>
#include <yggdrasil/formalism/declarations.hpp>
#include <yggdrasil/formatting/without_format_spec.hpp>

namespace urd
{
template<typename V>
struct view_mixin<::loki::formalism::Constraint<::loki::formalism::ModalTag>, V>
{
    auto operation() const noexcept { return member<&record_of<V>::operation>(*this); }

    auto numbers() const noexcept { return member<&record_of<V>::numbers>(*this); }

    auto constraints() const noexcept { return member<&record_of<V>::constraints>(*this); }
};
}  // namespace urd

/// Written in PDDL (src/formalism/formatter.cpp).
template<>
struct fmt::formatter<loki::formalism::EntityView<loki::formalism::Constraint<loki::formalism::ModalTag>>, char> : ygg::without_format_spec
{
    fmt::format_context::iterator format(const loki::formalism::EntityView<loki::formalism::Constraint<loki::formalism::ModalTag>>& value,
                                         fmt::format_context& ctx) const;
};

#endif
