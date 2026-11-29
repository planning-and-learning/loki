// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#include "loki/formalism/repository.hpp"
#include "loki/formalism/task_data.hpp"
#include "loki/formalism/task_view.hpp"

#include <concepts>

using Index = urd::index<loki::formalism::Task>;
using Data = urd::data<loki::formalism::Task>;
using View = urd::index_view<loki::formalism::Task, loki::formalism::Repository>;

static_assert(std::constructible_from<Index, ygg::uint_t>);
static_assert(std::totally_ordered<Index>);
static_assert(std::totally_ordered<Data>);
static_assert(std::totally_ordered<View>);
static_assert(std::same_as<View, loki::formalism::TaskView>);
static_assert(requires(Data& data) {
    data.index;
    data.name;
    data.domain;
    data.requirements;
    data.types;
    data.predicates;
    data.objects;
    data.initial_literals;
    data.initial_function_values;
    data.goal;
    data.metric;
    data.axioms;
    { data == data } -> std::same_as<bool>;
});
static_assert(requires(const View& view) {
    view.index();
    view.name();
    view.domain();
    view.requirements();
    view.types();
    view.predicates();
    view.objects();
    view.initial_literals();
    view.initial_function_values();
    view.goal();
    view.metric();
    view.axioms();
    { view == view } -> std::same_as<bool>;
    { view < view } -> std::same_as<bool>;
});
