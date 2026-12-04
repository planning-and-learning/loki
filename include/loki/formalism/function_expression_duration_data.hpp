// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef LOKI_FORMALISM_FUNCTION_EXPRESSION_DURATION_DATA_HPP_
#define LOKI_FORMALISM_FUNCTION_EXPRESSION_DURATION_DATA_HPP_

#include "loki/formalism/declarations.hpp"

#include <urd/elements/flat_containers.hpp>
#include <utility>

namespace urd
{

/// The duration of the durative action it occurs in: ?duration.
template<>
struct data<::loki::formalism::FunctionExpression<::loki::formalism::DurationTag>>
{
    urd::key<::loki::formalism::FunctionExpression<::loki::formalism::DurationTag>> index;

    data() = default;

    data(const data& other) = delete;
    data& operator=(const data& other) = delete;
    data(data&& other) = default;
    data& operator=(data&& other) = default;
    ~data() = default;

    static constexpr auto fields() noexcept { return urd::Fields<> {}; }

    static constexpr auto identifying_members() noexcept { return urd::members_of(fields()); }

    static constexpr auto cista_members() noexcept { return urd::Members<&data::index> {}; }

    [[nodiscard]] urd::key<::loki::formalism::FunctionExpression<::loki::formalism::DurationTag>> key() const noexcept
    { return urd::key<::loki::formalism::FunctionExpression<::loki::formalism::DurationTag>>(index); }
};

}

#endif
