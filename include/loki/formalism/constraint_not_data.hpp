// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef LOKI_FORMALISM_CONSTRAINT_NOT_DATA_HPP_
#define LOKI_FORMALISM_CONSTRAINT_NOT_DATA_HPP_

#include "loki/formalism/constraints.hpp"
#include "loki/formalism/declarations.hpp"

#include <urd/elements/flat_containers.hpp>
#include <utility>

namespace urd
{

/// The negation of a formula over the state trajectory (:trajectory-formulas).
template<>
struct data<::loki::formalism::Constraint<::loki::formalism::NotTag>>
{
    urd::key<::loki::formalism::Constraint<::loki::formalism::NotTag>> index;
    ::loki::formalism::ConstraintVariant constraint;

    data() = default;

    explicit data(::loki::formalism::ConstraintVariant constraint_) : index(), constraint(std::move(constraint_)) {}

    data(const data& other) = delete;
    data& operator=(const data& other) = delete;
    data(data&& other) = default;
    data& operator=(data&& other) = default;
    ~data() = default;

    static constexpr auto fields() noexcept { return urd::Fields<urd::field<"constraint", &data::constraint>> {}; }

    static constexpr auto identifying_members() noexcept { return urd::Members<&data::constraint> {}; }

    static constexpr auto cista_members() noexcept { return urd::Members<&data::index, &data::constraint> {}; }

    [[nodiscard]] urd::key<::loki::formalism::Constraint<::loki::formalism::NotTag>> key() const noexcept
    { return urd::key<::loki::formalism::Constraint<::loki::formalism::NotTag>>(index); }
};

}

#endif
