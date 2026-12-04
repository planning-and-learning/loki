// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef LOKI_FORMALISM_MULTI_FUNCTION_EXPRESSION_DATA_HPP_
#define LOKI_FORMALISM_MULTI_FUNCTION_EXPRESSION_DATA_HPP_

#include "loki/formalism/declarations.hpp"
#include "loki/formalism/function_expressions.hpp"

#include <optional>
#include <string>
#include <tuple>
#include <urd/elements/flat_containers.hpp>
#include <urd/repr/sequences/sequence.hpp>
#include <urd/store.hpp>
#include <utility>
#include <variant>
#include <vector>

namespace urd
{

template<>
struct data<::loki::formalism::FunctionExpression<::loki::formalism::MultiTag>>
{
    urd::key<::loki::formalism::FunctionExpression<::loki::formalism::MultiTag>> index;
    ::loki::formalism::MultiArithmeticOperator operation {};
    ::loki::formalism::FunctionExpressionList args;

    data() = default;

    data(::loki::formalism::MultiArithmeticOperator operation_, ::loki::formalism::FunctionExpressionList args_) :
        index(),
        operation(operation_),
        args(std::move(args_))
    {
    }

    data(const data& other) = delete;
    data& operator=(const data& other) = delete;
    data(data&& other) = default;
    data& operator=(data&& other) = default;
    ~data() = default;

    static constexpr auto fields() noexcept { return urd::Fields<urd::field<"operation", &data::operation>, urd::field<"args", &data::args>> {}; }

    static constexpr auto identifying_members() noexcept { return urd::Members<&data::operation, &data::args> {}; }

    static constexpr auto cista_members() noexcept { return urd::Members<&data::index, &data::operation, &data::args> {}; }

    [[nodiscard]] urd::key<::loki::formalism::FunctionExpression<::loki::formalism::MultiTag>> key() const noexcept
    { return urd::key<::loki::formalism::FunctionExpression<::loki::formalism::MultiTag>>(index); }
};

}

#endif
