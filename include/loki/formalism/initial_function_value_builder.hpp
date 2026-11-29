// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef LOKI_FORMALISM_INITIAL_FUNCTION_VALUE_BUILDER_HPP_
#define LOKI_FORMALISM_INITIAL_FUNCTION_VALUE_BUILDER_HPP_

#include "loki/formalism/initial_function_value_data.hpp"

#include <urd/elements/builder.hpp>
#include <urd/elements/children.hpp>

namespace urd
{

/// The builder of InitialFunctionValue: its record's members, each in its built form (urd::built_t).
template<typename C>
struct builder<::loki::formalism::InitialFunctionValue, C>
{
    urd::key<::loki::formalism::InitialFunctionValue> index;
    urd::built_t<urd::index<::loki::formalism::FunctionTerm>, C> function;
    urd::built_t<::loki::formalism::FunctionExpressionVariant, C> value;

    static constexpr auto fields() noexcept { return urd::Fields<urd::field<"function", &builder::function>, urd::field<"value", &builder::value>> {}; }

    static constexpr auto identifying_members() noexcept { return urd::Members<&builder::function, &builder::value> {}; }
};

}

#endif
