// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef LOKI_FORMALISM_CONSTRAINT_STATE_DATA_HPP_
#define LOKI_FORMALISM_CONSTRAINT_STATE_DATA_HPP_

#include "loki/formalism/conditions.hpp"
#include "loki/formalism/declarations.hpp"

#include <urd/elements/flat_containers.hpp>
#include <utility>

namespace urd
{

/// A goal description as a formula over the state trajectory: it holds at the position it is read at.
template<>
struct data<::loki::formalism::Constraint<::loki::formalism::StateTag>>
{
    urd::key<::loki::formalism::Constraint<::loki::formalism::StateTag>> index;
    ::loki::formalism::ConditionVariant condition;

    data() = default;

    explicit data(::loki::formalism::ConditionVariant condition_) : index(), condition(std::move(condition_)) {}

    data(const data& other) = delete;
    data& operator=(const data& other) = delete;
    data(data&& other) = default;
    data& operator=(data&& other) = default;
    ~data() = default;

    static constexpr auto fields() noexcept { return urd::Fields<urd::field<"condition", &data::condition>> {}; }

    static constexpr auto identifying_members() noexcept { return urd::Members<&data::condition> {}; }

    static constexpr auto cista_members() noexcept { return urd::Members<&data::index, &data::condition> {}; }

    [[nodiscard]] urd::key<::loki::formalism::Constraint<::loki::formalism::StateTag>> key() const noexcept
    { return urd::key<::loki::formalism::Constraint<::loki::formalism::StateTag>>(index); }
};

}

#endif
