// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef LOKI_FORMALISM_CONDITION_NUMERIC_CONSTRAINT_DATA_HPP_
#define LOKI_FORMALISM_CONDITION_NUMERIC_CONSTRAINT_DATA_HPP_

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
struct data<::loki::formalism::Condition<::loki::formalism::NumericConstraintTag>>
{
    urd::key<::loki::formalism::Condition<::loki::formalism::NumericConstraintTag>> index;
    ::loki::formalism::BinaryComparator comparator {};
    ::loki::formalism::FunctionExpressionVariant left;
    ::loki::formalism::FunctionExpressionVariant right;

    data() = default;

    data(::loki::formalism::BinaryComparator comparator_,
         ::loki::formalism::FunctionExpressionVariant left_,
         ::loki::formalism::FunctionExpressionVariant right_) :
        index(),
        comparator(comparator_),
        left(std::move(left_)),
        right(std::move(right_))
    {
    }

    data(const data& other) = delete;
    data& operator=(const data& other) = delete;
    data(data&& other) = default;
    data& operator=(data&& other) = default;
    ~data() = default;

    static constexpr auto fields() noexcept
    { return urd::Fields<urd::field<"comparator", &data::comparator>, urd::field<"left", &data::left>, urd::field<"right", &data::right>> {}; }

    static constexpr auto identifying_members() noexcept { return urd::Members<&data::comparator, &data::left, &data::right> {}; }

    static constexpr auto cista_members() noexcept { return urd::Members<&data::index, &data::comparator, &data::left, &data::right> {}; }

    [[nodiscard]] urd::key<::loki::formalism::Condition<::loki::formalism::NumericConstraintTag>> key() const noexcept
    { return urd::key<::loki::formalism::Condition<::loki::formalism::NumericConstraintTag>>(index); }
};

}

#endif
