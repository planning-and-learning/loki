// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef LOKI_FORMALISM_FUNCTION_EXPRESSION_NUMBER_BUILDER_HPP_
#define LOKI_FORMALISM_FUNCTION_EXPRESSION_NUMBER_BUILDER_HPP_

#include "loki/formalism/function_expression_number_data.hpp"

#include <urd/elements/builder.hpp>
#include <urd/elements/children.hpp>

namespace urd
{

/// The builder of FunctionExpression<NumberTag>: its record's members, each in its built form (urd::built_t).
template<typename C>
struct builder<::loki::formalism::FunctionExpression<::loki::formalism::NumberTag>, C>
{
    urd::key<::loki::formalism::FunctionExpression<::loki::formalism::NumberTag>> index;
    urd::built_t<double, C> value = 0.0;

    static constexpr auto fields() noexcept { return urd::Fields<urd::field<"value", &builder::value>> {}; }

    static constexpr auto identifying_members() noexcept { return urd::Members<&builder::value> {}; }
};

}

#endif
