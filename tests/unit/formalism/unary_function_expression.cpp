// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#include "loki/formalism/repository.hpp"
#include "loki/formalism/unary_function_expression_data.hpp"
#include "loki/formalism/unary_function_expression_view.hpp"

#include <concepts>

using Index = urd::index<loki::formalism::FunctionExpression<loki::formalism::UnaryTag>>;
using Data = urd::data<loki::formalism::FunctionExpression<loki::formalism::UnaryTag>>;
using View = urd::index_view<loki::formalism::FunctionExpression<loki::formalism::UnaryTag>, loki::formalism::Repository>;

static_assert(std::constructible_from<Index, ygg::uint_t>);
static_assert(std::totally_ordered<Index>);
static_assert(std::totally_ordered<Data>);
static_assert(std::totally_ordered<View>);
static_assert(std::same_as<View, loki::formalism::EntityView<loki::formalism::FunctionExpression<loki::formalism::UnaryTag>>>);
static_assert(requires(Data& data) {
    data.index;
    data.operation;
    data.expression;
    { data == data } -> std::same_as<bool>;
});
static_assert(requires(const View& view) {
    view.index();
    view.operation();
    view.expression();
    { view == view } -> std::same_as<bool>;
    { view < view } -> std::same_as<bool>;
});
