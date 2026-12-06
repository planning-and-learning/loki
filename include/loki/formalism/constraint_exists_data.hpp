// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef LOKI_FORMALISM_CONSTRAINT_EXISTS_DATA_HPP_
#define LOKI_FORMALISM_CONSTRAINT_EXISTS_DATA_HPP_

#include "loki/formalism/constraints.hpp"
#include "loki/formalism/declarations.hpp"

#include <urd/elements/flat_containers.hpp>
#include <urd/repr/sequences/flat_sequence.hpp>
#include <urd/store.hpp>
#include <utility>

namespace urd
{

/// A formula over the state trajectory for some binding of its parameters (:trajectory-formulas).
template<>
struct data<::loki::formalism::Constraint<::loki::formalism::ExistsTag>>
{
    urd::key<::loki::formalism::Constraint<::loki::formalism::ExistsTag>> index;
    urd::Store<urd::sequence<urd::index<::loki::formalism::Parameter>>, urd::flat> parameters;
    ::loki::formalism::ConstraintVariant constraint;

    data() = default;

    data(urd::Store<urd::sequence<urd::index<::loki::formalism::Parameter>>, urd::flat> parameters_, ::loki::formalism::ConstraintVariant constraint_) :
        index(),
        parameters(std::move(parameters_)),
        constraint(std::move(constraint_))
    {
    }

    data(const data& other) = delete;
    data& operator=(const data& other) = delete;
    data(data&& other) = default;
    data& operator=(data&& other) = default;
    ~data() = default;

    static constexpr auto fields() noexcept { return urd::Fields<urd::field<"parameters", &data::parameters>, urd::field<"constraint", &data::constraint>> {}; }

    static constexpr auto identifying_members() noexcept { return urd::Members<&data::parameters, &data::constraint> {}; }

    static constexpr auto cista_members() noexcept { return urd::Members<&data::index, &data::parameters, &data::constraint> {}; }

    [[nodiscard]] urd::key<::loki::formalism::Constraint<::loki::formalism::ExistsTag>> key() const noexcept
    { return urd::key<::loki::formalism::Constraint<::loki::formalism::ExistsTag>>(index); }
};

}

#endif
