// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef LOKI_FORMALISM_METRIC_DATA_HPP_
#define LOKI_FORMALISM_METRIC_DATA_HPP_

#include "loki/formalism/declarations.hpp"
#include "loki/formalism/enums.hpp"
#include "loki/formalism/function_expressions.hpp"

#include <tuple>
#include <urd/elements/flat_containers.hpp>
#include <utility>

namespace urd
{

template<>
struct data<::loki::formalism::Metric>
{
    urd::key<::loki::formalism::Metric> index;
    ::loki::formalism::OptimizationDirection optimization_direction = ::loki::formalism::OptimizationDirection::Minimize;
    ::loki::formalism::FunctionExpressionVariant expression;

    data() = default;

    data(::loki::formalism::OptimizationDirection optimization_direction_, ::loki::formalism::FunctionExpressionVariant expression_) :
        index(),
        optimization_direction(optimization_direction_),
        expression(std::move(expression_))
    {
    }

    data(const data& other) = delete;
    data& operator=(const data& other) = delete;
    data(data&& other) = default;
    data& operator=(data&& other) = default;
    ~data() = default;

    static constexpr auto fields() noexcept
    { return urd::Fields<urd::field<"optimization_direction", &data::optimization_direction>, urd::field<"expression", &data::expression>> {}; }

    static constexpr auto identifying_members() noexcept { return urd::Members<&data::optimization_direction, &data::expression> {}; }

    static constexpr auto cista_members() noexcept { return urd::Members<&data::index, &data::optimization_direction, &data::expression> {}; }

    [[nodiscard]] urd::key<::loki::formalism::Metric> key() const noexcept { return urd::key<::loki::formalism::Metric>(index); }
};

}

#endif
