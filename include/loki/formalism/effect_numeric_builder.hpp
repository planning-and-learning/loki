// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef LOKI_FORMALISM_EFFECT_NUMERIC_BUILDER_HPP_
#define LOKI_FORMALISM_EFFECT_NUMERIC_BUILDER_HPP_

#include "loki/formalism/effect_numeric_data.hpp"

#include <urd/elements/builder.hpp>
#include <urd/elements/children.hpp>

namespace urd
{

/// The builder of Effect<NumericTag>: its record's members, each in its built form (urd::built_t).
template<typename C>
struct builder<::loki::formalism::Effect<::loki::formalism::NumericTag>, C>
{
    urd::key<::loki::formalism::Effect<::loki::formalism::NumericTag>> index;
    urd::built_t<::loki::formalism::NumericEffectOperator, C> operation {};
    urd::built_t<urd::index<::loki::formalism::FunctionTerm>, C> function;
    urd::built_t<::loki::formalism::FunctionExpressionVariant, C> expression;

    static constexpr auto fields() noexcept
    {
        return urd::
            Fields<urd::field<"operation", &builder::operation>, urd::field<"function", &builder::function>, urd::field<"expression", &builder::expression>> {};
    }

    static constexpr auto identifying_members() noexcept { return urd::Members<&builder::operation, &builder::function, &builder::expression> {}; }
};

}

#endif
