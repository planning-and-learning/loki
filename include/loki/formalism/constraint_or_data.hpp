// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef LOKI_FORMALISM_CONSTRAINT_OR_DATA_HPP_
#define LOKI_FORMALISM_CONSTRAINT_OR_DATA_HPP_

#include "loki/formalism/constraints.hpp"
#include "loki/formalism/declarations.hpp"

#include <urd/elements/flat_containers.hpp>
#include <utility>

namespace urd
{

/// A disjunction of formulas over the state trajectory (:trajectory-formulas).
template<>
struct data<::loki::formalism::Constraint<::loki::formalism::OrTag>>
{
    urd::key<::loki::formalism::Constraint<::loki::formalism::OrTag>> index;
    ::loki::formalism::ConstraintList constraints;

    data() = default;

    explicit data(::loki::formalism::ConstraintList constraints_) : index(), constraints(std::move(constraints_)) {}

    data(const data& other) = delete;
    data& operator=(const data& other) = delete;
    data(data&& other) = default;
    data& operator=(data&& other) = default;
    ~data() = default;

    static constexpr auto fields() noexcept { return urd::Fields<urd::field<"constraints", &data::constraints>> {}; }

    static constexpr auto identifying_members() noexcept { return urd::Members<&data::constraints> {}; }

    static constexpr auto cista_members() noexcept { return urd::Members<&data::index, &data::constraints> {}; }

    [[nodiscard]] urd::key<::loki::formalism::Constraint<::loki::formalism::OrTag>> key() const noexcept
    { return urd::key<::loki::formalism::Constraint<::loki::formalism::OrTag>>(index); }
};

}

#endif
