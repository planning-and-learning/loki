// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef LOKI_FORMALISM_CONSTRAINT_PREFERENCE_DATA_HPP_
#define LOKI_FORMALISM_CONSTRAINT_PREFERENCE_DATA_HPP_

#include "loki/formalism/constraints.hpp"
#include "loki/formalism/declarations.hpp"

#include <urd/elements/flat_containers.hpp>
#include <utility>

namespace urd
{

/// A soft PDDL 3 constraint, the name empty if anonymous.
template<>
struct data<::loki::formalism::Constraint<::loki::formalism::PreferenceTag>>
{
    urd::key<::loki::formalism::Constraint<::loki::formalism::PreferenceTag>> index;
    urd::flat_string name;
    ::loki::formalism::ConstraintVariant constraint;

    data() = default;

    data(urd::flat_string name_, ::loki::formalism::ConstraintVariant constraint_) : index(), name(std::move(name_)), constraint(std::move(constraint_)) {}

    data(const data& other) = delete;
    data& operator=(const data& other) = delete;
    data(data&& other) noexcept = default;
    data& operator=(data&& other) noexcept = default;
    ~data() = default;

    static constexpr auto fields() noexcept { return urd::Fields<urd::field<"name", &data::name>, urd::field<"constraint", &data::constraint>> {}; }

    static constexpr auto identifying_members() noexcept { return urd::Members<&data::name, &data::constraint> {}; }

    static constexpr auto cista_members() noexcept { return urd::Members<&data::index, &data::name, &data::constraint> {}; }

    [[nodiscard]] urd::key<::loki::formalism::Constraint<::loki::formalism::PreferenceTag>> key() const noexcept
    { return urd::key<::loki::formalism::Constraint<::loki::formalism::PreferenceTag>>(index); }
};

}

#endif
