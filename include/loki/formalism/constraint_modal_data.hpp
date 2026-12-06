// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef LOKI_FORMALISM_CONSTRAINT_MODAL_DATA_HPP_
#define LOKI_FORMALISM_CONSTRAINT_MODAL_DATA_HPP_

#include "loki/formalism/constraints.hpp"
#include "loki/formalism/declarations.hpp"

#include <urd/elements/flat_containers.hpp>
#include <urd/repr/sequences/flat_sequence.hpp>
#include <urd/store.hpp>
#include <utility>

namespace urd
{

/// A modal formula over the state trajectory: its operator, its numbers (PDDL 3's time bounds, or a metric operator's interval),
/// and its operands in order.
template<>
struct data<::loki::formalism::Constraint<::loki::formalism::ModalTag>>
{
    urd::key<::loki::formalism::Constraint<::loki::formalism::ModalTag>> index;
    ::loki::formalism::ConstraintOperator operation {};
    urd::Store<urd::sequence<double>, urd::flat> numbers;
    ::loki::formalism::ConstraintList constraints;

    data() = default;

    data(::loki::formalism::ConstraintOperator operation_, urd::Store<urd::sequence<double>, urd::flat> numbers_, ::loki::formalism::ConstraintList constraints_) :
        index(),
        operation(operation_),
        numbers(std::move(numbers_)),
        constraints(std::move(constraints_))
    {
    }

    data(const data& other) = delete;
    data& operator=(const data& other) = delete;
    data(data&& other) = default;
    data& operator=(data&& other) = default;
    ~data() = default;

    static constexpr auto fields() noexcept
    { return urd::Fields<urd::field<"operation", &data::operation>, urd::field<"numbers", &data::numbers>, urd::field<"constraints", &data::constraints>> {}; }

    static constexpr auto identifying_members() noexcept { return urd::Members<&data::operation, &data::numbers, &data::constraints> {}; }

    static constexpr auto cista_members() noexcept { return urd::Members<&data::index, &data::operation, &data::numbers, &data::constraints> {}; }

    [[nodiscard]] urd::key<::loki::formalism::Constraint<::loki::formalism::ModalTag>> key() const noexcept
    { return urd::key<::loki::formalism::Constraint<::loki::formalism::ModalTag>>(index); }
};

}

#endif
