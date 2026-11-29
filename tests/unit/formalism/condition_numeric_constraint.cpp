// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#include "loki/formalism/condition_numeric_constraint_data.hpp"
#include "loki/formalism/condition_numeric_constraint_view.hpp"
#include "loki/formalism/repository.hpp"

#include <concepts>

using Index = urd::index<loki::formalism::Condition<loki::formalism::NumericConstraintTag>>;
using Data = urd::data<loki::formalism::Condition<loki::formalism::NumericConstraintTag>>;
using View = urd::index_view<loki::formalism::Condition<loki::formalism::NumericConstraintTag>, loki::formalism::Repository>;

static_assert(std::constructible_from<Index, ygg::uint_t>);
static_assert(std::totally_ordered<Index>);
static_assert(std::totally_ordered<Data>);
static_assert(std::totally_ordered<View>);
static_assert(std::same_as<View, loki::formalism::EntityView<loki::formalism::Condition<loki::formalism::NumericConstraintTag>>>);
static_assert(requires(Data& data) {
    data.index;
    data.comparator;
    data.left;
    data.right;
    { data == data } -> std::same_as<bool>;
});
static_assert(requires(const View& view) {
    view.index();
    view.comparator();
    view.left();
    view.right();
    { view == view } -> std::same_as<bool>;
    { view < view } -> std::same_as<bool>;
});
