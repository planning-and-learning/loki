// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef LOKI_FORMALISM_METRIC_BUILDER_HPP_
#define LOKI_FORMALISM_METRIC_BUILDER_HPP_

#include "loki/formalism/metric_data.hpp"

#include <urd/elements/builder.hpp>
#include <urd/elements/children.hpp>

namespace urd
{

/// The builder of Metric: its record's members, each in its built form (urd::built_t).
template<typename C>
struct builder<::loki::formalism::Metric, C>
{
    urd::key<::loki::formalism::Metric> index;
    urd::built_t<::loki::formalism::OptimizationDirection, C> optimization_direction = ::loki::formalism::OptimizationDirection::Minimize;
    urd::built_t<::loki::formalism::FunctionExpressionVariant, C> expression;

    static constexpr auto fields() noexcept
    { return urd::Fields<urd::field<"optimization_direction", &builder::optimization_direction>, urd::field<"expression", &builder::expression>> {}; }

    static constexpr auto identifying_members() noexcept { return urd::Members<&builder::optimization_direction, &builder::expression> {}; }
};

}

#endif
