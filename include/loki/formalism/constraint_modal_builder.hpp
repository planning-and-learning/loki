// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef LOKI_FORMALISM_CONSTRAINT_MODAL_BUILDER_HPP_
#define LOKI_FORMALISM_CONSTRAINT_MODAL_BUILDER_HPP_

#include "loki/formalism/constraint_modal_data.hpp"

#include <urd/elements/builder.hpp>
#include <urd/elements/children.hpp>

namespace urd
{

/// The builder of Constraint<ModalTag>: its record's members, each in its built form (urd::built_t).
template<typename C>
struct builder<::loki::formalism::Constraint<::loki::formalism::ModalTag>, C>
{
    urd::key<::loki::formalism::Constraint<::loki::formalism::ModalTag>> index;
    urd::built_t<::loki::formalism::ConstraintOperator, C> operation {};
    urd::built_t<urd::flat_vector<double>, C> numbers;
    urd::built_t<::loki::formalism::ConstraintList, C> constraints;

    static constexpr auto fields() noexcept
    {
        return urd::
            Fields<urd::field<"operation", &builder::operation>, urd::field<"numbers", &builder::numbers>, urd::field<"constraints", &builder::constraints>> {};
    }

    static constexpr auto identifying_members() noexcept { return urd::Members<&builder::operation, &builder::numbers, &builder::constraints> {}; }
};

}

#endif
