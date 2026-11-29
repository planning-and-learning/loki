// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef LOKI_FORMALISM_FUNCTION_EXPRESSION_IS_VIOLATED_BUILDER_HPP_
#define LOKI_FORMALISM_FUNCTION_EXPRESSION_IS_VIOLATED_BUILDER_HPP_

#include "loki/formalism/function_expression_is_violated_data.hpp"

#include <urd/elements/builder.hpp>
#include <urd/elements/children.hpp>

namespace urd
{

/// The builder of FunctionExpression<IsViolatedTag>: its record's members, each in its built form (urd::built_t).
template<typename C>
struct builder<::loki::formalism::FunctionExpression<::loki::formalism::IsViolatedTag>, C>
{
    urd::key<::loki::formalism::FunctionExpression<::loki::formalism::IsViolatedTag>> index;
    urd::built_t<urd::flat_string, C> name;

    static constexpr auto fields() noexcept { return urd::Fields<urd::field<"name", &builder::name>> {}; }

    static constexpr auto identifying_members() noexcept { return urd::Members<&builder::name> {}; }
};

}

#endif
