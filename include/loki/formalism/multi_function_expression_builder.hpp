// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef LOKI_FORMALISM_MULTI_FUNCTION_EXPRESSION_BUILDER_HPP_
#define LOKI_FORMALISM_MULTI_FUNCTION_EXPRESSION_BUILDER_HPP_

#include "loki/formalism/multi_function_expression_data.hpp"

#include <urd/elements/pack.hpp>
#include <urd/elements/children.hpp>
#include <urd/repr/sequences/sequence.hpp>
#include <urd/store.hpp>

namespace urd
{

/// The builder of FunctionExpression<MultiTag>: its record's members, each the counterpart of its record's.
template<typename C>
struct builder<::loki::formalism::FunctionExpression<::loki::formalism::MultiTag>, C>
{
    urd::key<::loki::formalism::FunctionExpression<::loki::formalism::MultiTag>> index;
    ::loki::formalism::MultiArithmeticOperator operation {};
    urd::Store<urd::sequence<urd::child_variant<::loki::formalism::FunctionExpressionTypes, C>>> args;

    static constexpr auto fields() noexcept { return urd::Fields<urd::field<"operation", &builder::operation>, urd::field<"args", &builder::args>> {}; }

    static constexpr auto identifying_members() noexcept { return urd::Members<&builder::operation, &builder::args> {}; }
};

}

#endif
