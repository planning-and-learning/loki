// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#include "loki/formalism/constraint_forall_data.hpp"
#include "loki/formalism/constraint_forall_view.hpp"
#include "loki/formalism/repository.hpp"

#include <concepts>

using Index = urd::index<loki::formalism::Constraint<loki::formalism::ForallTag>>;
using Data = urd::data<loki::formalism::Constraint<loki::formalism::ForallTag>>;
using View = urd::index_view<loki::formalism::Constraint<loki::formalism::ForallTag>, loki::formalism::Repository>;

static_assert(std::constructible_from<Index, ygg::uint_t>);
static_assert(std::totally_ordered<Index>);
static_assert(std::totally_ordered<Data>);
static_assert(std::totally_ordered<View>);
static_assert(std::same_as<View, loki::formalism::EntityView<loki::formalism::Constraint<loki::formalism::ForallTag>>>);
static_assert(requires(Data& data) {
    data.index;
    data.parameters;
    data.constraint;
    { data == data } -> std::same_as<bool>;
});
static_assert(requires(const View& view) {
    view.index();
    view.parameters();
    view.constraint();
    { view == view } -> std::same_as<bool>;
    { view < view } -> std::same_as<bool>;
});
