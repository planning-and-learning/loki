// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#include "loki/formalism/effect_numeric_data.hpp"
#include "loki/formalism/effect_numeric_view.hpp"
#include "loki/formalism/repository.hpp"

#include <concepts>

using Index = urd::index<loki::formalism::Effect<loki::formalism::NumericTag>>;
using Data = urd::data<loki::formalism::Effect<loki::formalism::NumericTag>>;
using View = urd::index_view<loki::formalism::Effect<loki::formalism::NumericTag>, loki::formalism::Repository>;

static_assert(std::constructible_from<Index, ygg::uint_t>);
static_assert(std::totally_ordered<Index>);
static_assert(std::totally_ordered<Data>);
static_assert(std::totally_ordered<View>);
static_assert(std::same_as<View, loki::formalism::EntityView<loki::formalism::Effect<loki::formalism::NumericTag>>>);
static_assert(requires(Data& data) {
    data.index;
    data.operation;
    data.function;
    data.expression;
    { data == data } -> std::same_as<bool>;
});
static_assert(requires(const View& view) {
    view.index();
    view.operation();
    view.function();
    view.expression();
    { view == view } -> std::same_as<bool>;
    { view < view } -> std::same_as<bool>;
});
