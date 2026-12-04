// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef LOKI_FORMALISM_EFFECT_NUMERIC_DATA_HPP_
#define LOKI_FORMALISM_EFFECT_NUMERIC_DATA_HPP_

#include "loki/formalism/declarations.hpp"
#include "loki/formalism/function_expressions.hpp"

#include <optional>
#include <string>
#include <tuple>
#include <urd/elements/flat_containers.hpp>
#include <utility>
#include <variant>
#include <vector>

namespace urd
{

template<>
struct data<::loki::formalism::Effect<::loki::formalism::NumericTag>>
{
    urd::key<::loki::formalism::Effect<::loki::formalism::NumericTag>> index;
    ::loki::formalism::NumericEffectOperator operation {};
    urd::index<::loki::formalism::FunctionTerm> function;
    ::loki::formalism::FunctionExpressionVariant expression;

    data() = default;

    data(::loki::formalism::NumericEffectOperator operation_,
         urd::index<::loki::formalism::FunctionTerm> function_,
         ::loki::formalism::FunctionExpressionVariant expression_) :
        index(),
        operation(operation_),
        function(function_),
        expression(std::move(expression_))
    {
    }

    data(const data& other) = delete;
    data& operator=(const data& other) = delete;
    data(data&& other) = default;
    data& operator=(data&& other) = default;
    ~data() = default;

    static constexpr auto fields() noexcept
    { return urd::Fields<urd::field<"operation", &data::operation>, urd::field<"function", &data::function>, urd::field<"expression", &data::expression>> {}; }

    static constexpr auto identifying_members() noexcept { return urd::Members<&data::operation, &data::function, &data::expression> {}; }

    static constexpr auto cista_members() noexcept { return urd::Members<&data::index, &data::operation, &data::function, &data::expression> {}; }

    [[nodiscard]] urd::key<::loki::formalism::Effect<::loki::formalism::NumericTag>> key() const noexcept
    { return urd::key<::loki::formalism::Effect<::loki::formalism::NumericTag>>(index); }
};

}

#endif
