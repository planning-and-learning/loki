// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef LOKI_FORMALISM_INITIAL_FUNCTION_VALUE_DATA_HPP_
#define LOKI_FORMALISM_INITIAL_FUNCTION_VALUE_DATA_HPP_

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
struct data<::loki::formalism::InitialFunctionValue>
{
    urd::key<::loki::formalism::InitialFunctionValue> index;
    urd::index<::loki::formalism::FunctionTerm> function;
    ::loki::formalism::FunctionExpressionVariant value;

    data() = default;

    data(urd::index<::loki::formalism::FunctionTerm> function_, ::loki::formalism::FunctionExpressionVariant value_) :
        index(),
        function(function_),
        value(std::move(value_))
    {
    }

    data(const data& other) = delete;
    data& operator=(const data& other) = delete;
    data(data&& other) = default;
    data& operator=(data&& other) = default;
    ~data() = default;

    static constexpr auto fields() noexcept { return urd::Fields<urd::field<"function", &data::function>, urd::field<"value", &data::value>> {}; }

    static constexpr auto identifying_members() noexcept { return urd::Members<&data::function, &data::value> {}; }

    static constexpr auto cista_members() noexcept { return urd::Members<&data::index, &data::function, &data::value> {}; }

    [[nodiscard]] urd::key<::loki::formalism::InitialFunctionValue> key() const noexcept { return urd::key<::loki::formalism::InitialFunctionValue>(index); }
};

}

#endif
