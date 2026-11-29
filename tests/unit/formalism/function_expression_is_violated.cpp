// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#include "loki/formalism/function_expression_is_violated_data.hpp"
#include "loki/formalism/function_expression_is_violated_view.hpp"
#include "loki/formalism/repository.hpp"

#include <concepts>

using Index = urd::index<loki::formalism::FunctionExpression<loki::formalism::IsViolatedTag>>;
using Data = urd::data<loki::formalism::FunctionExpression<loki::formalism::IsViolatedTag>>;
using View = urd::index_view<loki::formalism::FunctionExpression<loki::formalism::IsViolatedTag>, loki::formalism::Repository>;

static_assert(std::constructible_from<Index, ygg::uint_t>);
static_assert(std::totally_ordered<Index>);
static_assert(std::totally_ordered<Data>);
static_assert(std::totally_ordered<View>);
static_assert(std::same_as<View, loki::formalism::EntityView<loki::formalism::FunctionExpression<loki::formalism::IsViolatedTag>>>);
static_assert(requires(Data& data) {
    data.index;
    data.name;
    { data == data } -> std::same_as<bool>;
});
static_assert(requires(const View& view) {
    view.index();
    view.name();
    { view == view } -> std::same_as<bool>;
    { view < view } -> std::same_as<bool>;
});
