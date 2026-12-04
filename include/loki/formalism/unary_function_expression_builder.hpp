// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef LOKI_FORMALISM_UNARY_FUNCTION_EXPRESSION_BUILDER_HPP_
#define LOKI_FORMALISM_UNARY_FUNCTION_EXPRESSION_BUILDER_HPP_

#include "loki/formalism/unary_function_expression_data.hpp"

#include <urd/elements/pack.hpp>
#include <urd/elements/children.hpp>

namespace urd
{

/// The builder of FunctionExpression<UnaryTag>: its record's members, each the counterpart of its record's.
template<typename C>
struct builder<::loki::formalism::FunctionExpression<::loki::formalism::UnaryTag>, C>
{
    urd::key<::loki::formalism::FunctionExpression<::loki::formalism::UnaryTag>> index;
    ::loki::formalism::UnaryArithmeticOperator operation {};
    urd::child_variant<::loki::formalism::FunctionExpressionTypes, C> expression;

    static constexpr auto fields() noexcept
    { return urd::Fields<urd::field<"operation", &builder::operation>, urd::field<"expression", &builder::expression>> {}; }

    static constexpr auto identifying_members() noexcept { return urd::Members<&builder::operation, &builder::expression> {}; }
};

}

#endif
