// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef LOKI_FORMALISM_CONDITION_LITERAL_BUILDER_HPP_
#define LOKI_FORMALISM_CONDITION_LITERAL_BUILDER_HPP_

#include "loki/formalism/condition_literal_data.hpp"

#include <urd/elements/builder.hpp>
#include <urd/elements/children.hpp>

namespace urd
{

/// The builder of Condition<LiteralTag>: its record's members, each in its built form (urd::built_t).
template<typename C>
struct builder<::loki::formalism::Condition<::loki::formalism::LiteralTag>, C>
{
    urd::key<::loki::formalism::Condition<::loki::formalism::LiteralTag>> index;
    urd::built_t<urd::index<::loki::formalism::Literal>, C> literal;

    static constexpr auto fields() noexcept { return urd::Fields<urd::field<"literal", &builder::literal>> {}; }

    static constexpr auto identifying_members() noexcept { return urd::Members<&builder::literal> {}; }
};

}

#endif
