// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef LOKI_FORMALISM_FUNCTION_EXPRESSION_DURATION_BUILDER_HPP_
#define LOKI_FORMALISM_FUNCTION_EXPRESSION_DURATION_BUILDER_HPP_

#include "loki/formalism/function_expression_duration_data.hpp"

#include <urd/elements/builder.hpp>
#include <urd/elements/children.hpp>

namespace urd
{

/// The builder of FunctionExpression<DurationTag>: its record's members, each in its built form (urd::built_t).
template<typename C>
struct builder<::loki::formalism::FunctionExpression<::loki::formalism::DurationTag>, C>
{
    urd::key<::loki::formalism::FunctionExpression<::loki::formalism::DurationTag>> index;

    static constexpr auto fields() noexcept { return urd::Fields<> {}; }

    static constexpr auto identifying_members() noexcept { return urd::members_of(fields()); }
};

}

#endif
