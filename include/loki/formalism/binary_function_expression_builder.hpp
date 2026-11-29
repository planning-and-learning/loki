// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef LOKI_FORMALISM_BINARY_FUNCTION_EXPRESSION_BUILDER_HPP_
#define LOKI_FORMALISM_BINARY_FUNCTION_EXPRESSION_BUILDER_HPP_

#include "loki/formalism/binary_function_expression_data.hpp"

#include <urd/elements/builder.hpp>
#include <urd/elements/children.hpp>

namespace urd
{

/// The builder of FunctionExpression<BinaryTag>: its record's members, each in its built form (urd::built_t).
template<typename C>
struct builder<::loki::formalism::FunctionExpression<::loki::formalism::BinaryTag>, C>
{
    urd::key<::loki::formalism::FunctionExpression<::loki::formalism::BinaryTag>> index;
    urd::built_t<::loki::formalism::BinaryArithmeticOperator, C> operation {};
    urd::built_t<::loki::formalism::FunctionExpressionVariant, C> left;
    urd::built_t<::loki::formalism::FunctionExpressionVariant, C> right;

    static constexpr auto fields() noexcept
    { return urd::Fields<urd::field<"operation", &builder::operation>, urd::field<"left", &builder::left>, urd::field<"right", &builder::right>> {}; }

    static constexpr auto identifying_members() noexcept { return urd::Members<&builder::operation, &builder::left, &builder::right> {}; }
};

}

#endif
