// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef LOKI_FORMALISM_TIMED_INITIAL_LITERAL_DATA_HPP_
#define LOKI_FORMALISM_TIMED_INITIAL_LITERAL_DATA_HPP_

#include "loki/formalism/declarations.hpp"

#include <urd/elements/flat_containers.hpp>
#include <utility>

namespace urd
{

/// A literal that becomes true at a time point of a task: (at time literal).
template<>
struct data<::loki::formalism::TimedInitialLiteral>
{
    urd::key<::loki::formalism::TimedInitialLiteral> index;
    double time = 0.0;
    urd::index<::loki::formalism::Literal> literal;

    data() = default;

    data(double time_, urd::index<::loki::formalism::Literal> literal_) : index(), time(time_), literal(literal_) {}

    data(const data& other) = delete;
    data& operator=(const data& other) = delete;
    data(data&& other) = default;
    data& operator=(data&& other) = default;
    ~data() = default;

    static constexpr auto fields() noexcept { return urd::Fields<urd::field<"time", &data::time>, urd::field<"literal", &data::literal>> {}; }

    static constexpr auto identifying_members() noexcept { return urd::Members<&data::time, &data::literal> {}; }

    static constexpr auto cista_members() noexcept { return urd::Members<&data::index, &data::time, &data::literal> {}; }

    [[nodiscard]] urd::key<::loki::formalism::TimedInitialLiteral> key() const noexcept { return urd::key<::loki::formalism::TimedInitialLiteral>(index); }
};

}

#endif
