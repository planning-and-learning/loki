// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef LOKI_FORMALISM_FUNCTION_EXPRESSIONS_HPP_
#define LOKI_FORMALISM_FUNCTION_EXPRESSIONS_HPP_

#include "loki/formalism/declarations.hpp"

#include <boost/mp11.hpp>
#include <urd/elements/flat_containers.hpp>
#include <urd/elements/view.hpp>
#include <urd/repr/sequences/flat_sequence.hpp>
#include <urd/store.hpp>
#include <variant>

// Function expressions: one of the family's records, stored as it is, and read through the repository.

namespace loki::formalism
{

/// A function expression: one of the family's records. Stored as it is, not interned.
using FunctionExpressionVariant = urd::index_variant<FunctionExpressionTypes>;
using FunctionExpressionList = urd::Store<urd::sequence<FunctionExpressionVariant>, urd::flat>;
/// A function expression read through the repository: the view of the record it holds.
using FunctionExpressionView = boost::mp11::mp_apply<std::variant, boost::mp11::mp_transform<EntityView, FunctionExpressionTypes>>;
using FunctionExpressionListView = urd::resolved_range<FunctionExpressionList, Repository>;

}  // namespace loki::formalism

#endif
