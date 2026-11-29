// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#include "loki/formalism/metric_data.hpp"
#include "loki/formalism/metric_view.hpp"
#include "loki/formalism/repository.hpp"

#include <concepts>

using Index = urd::index<loki::formalism::Metric>;
using Data = urd::data<loki::formalism::Metric>;
using View = urd::index_view<loki::formalism::Metric, loki::formalism::Repository>;

static_assert(std::constructible_from<Index, ygg::uint_t>);
static_assert(std::totally_ordered<Index>);
static_assert(std::totally_ordered<Data>);
static_assert(std::totally_ordered<View>);
static_assert(std::same_as<View, loki::formalism::MetricView>);
static_assert(requires(Data& data) {
    data.index;
    data.optimization_direction;
    data.expression;
    { data == data } -> std::same_as<bool>;
});
static_assert(requires(const View& view) {
    view.index();
    view.optimization_direction();
    view.expression();
    { view == view } -> std::same_as<bool>;
    { view < view } -> std::same_as<bool>;
});

static_assert(std::totally_ordered<loki::formalism::OptimizationDirection>);
static_assert(loki::formalism::OptimizationDirection::Minimize < loki::formalism::OptimizationDirection::Maximize);
