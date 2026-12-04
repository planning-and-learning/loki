// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef LOKI_FORMALISM_TIMED_INITIAL_LITERAL_BUILDER_HPP_
#define LOKI_FORMALISM_TIMED_INITIAL_LITERAL_BUILDER_HPP_

#include "loki/formalism/timed_initial_literal_data.hpp"

#include <urd/elements/pack.hpp>
#include <urd/elements/children.hpp>

namespace urd
{

/// The builder of TimedInitialLiteral: its record's members, each the counterpart of its record's.
template<typename C>
struct builder<::loki::formalism::TimedInitialLiteral, C>
{
    urd::key<::loki::formalism::TimedInitialLiteral> index;
    double time = 0.0;
    urd::child<::loki::formalism::Literal, C> literal;

    static constexpr auto fields() noexcept { return urd::Fields<urd::field<"time", &builder::time>, urd::field<"literal", &builder::literal>> {}; }

    static constexpr auto identifying_members() noexcept { return urd::Members<&builder::time, &builder::literal> {}; }
};

}

#endif
