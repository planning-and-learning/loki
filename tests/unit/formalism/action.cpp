// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#include "loki/formalism/action_data.hpp"
#include "loki/formalism/action_view.hpp"
#include "loki/formalism/repository.hpp"

#include <concepts>

using Index = urd::index<loki::formalism::Action>;
using Data = urd::data<loki::formalism::Action>;
using View = urd::index_view<loki::formalism::Action, loki::formalism::Repository>;

static_assert(std::constructible_from<Index, ygg::uint_t>);
static_assert(std::totally_ordered<Index>);
static_assert(std::totally_ordered<Data>);
static_assert(std::totally_ordered<View>);
static_assert(std::same_as<View, loki::formalism::ActionView>);
static_assert(requires(Data& data) {
    data.index;
    data.name;
    data.original_name;
    data.parameters;
    data.original_arity;
    data.precondition;
    data.effect;
    { data == data } -> std::same_as<bool>;
});
static_assert(requires(const View& view) {
    view.index();
    view.name();
    view.original_name();
    view.parameters();
    view.arity();
    view.original_arity();
    view.precondition();
    view.effect();
    { view == view } -> std::same_as<bool>;
    { view < view } -> std::same_as<bool>;
});
