// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef LOKI_FORMALISM_CONSTRAINT_AND_DATA_HPP_
#define LOKI_FORMALISM_CONSTRAINT_AND_DATA_HPP_

#include "loki/formalism/constraints.hpp"
#include "loki/formalism/declarations.hpp"

#include <urd/elements/data.hpp>
#include <urd/elements/flat_containers.hpp>
#include <utility>

namespace urd
{

/// A conjunction of PDDL 3 constraints.
template<>
struct data<::loki::formalism::Constraint<::loki::formalism::AndTag>> : urd::move_only
{
    urd::key<::loki::formalism::Constraint<::loki::formalism::AndTag>> index;
    ::loki::formalism::ConstraintList constraints;

    data() = default;

    explicit data(::loki::formalism::ConstraintList constraints_) : index(), constraints(std::move(constraints_)) {}

    using fields = urd::Fields<urd::field<"constraints", &data::constraints>>;

    [[nodiscard]] urd::key<::loki::formalism::Constraint<::loki::formalism::AndTag>> key() const noexcept
    { return urd::key<::loki::formalism::Constraint<::loki::formalism::AndTag>>(index); }
};

}

#endif
