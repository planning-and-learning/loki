// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef LOKI_FORMALISM_PARAMETER_BUILDER_HPP_
#define LOKI_FORMALISM_PARAMETER_BUILDER_HPP_

#include "loki/formalism/parameter_data.hpp"

#include <urd/elements/builder.hpp>
#include <urd/elements/children.hpp>

namespace urd
{

/// The builder of Parameter: its record's members, each in its built form (urd::built_t).
template<typename C>
struct builder<::loki::formalism::Parameter, C>
{
    urd::key<::loki::formalism::Parameter> index;
    urd::built_t<urd::index<::loki::formalism::Variable>, C> variable;
    urd::built_t<urd::flat_vector<urd::index<::loki::formalism::Type>>, C> types;

    static constexpr auto fields() noexcept { return urd::Fields<urd::field<"variable", &builder::variable>, urd::field<"types", &builder::types>> {}; }

    static constexpr auto identifying_members() noexcept { return urd::Members<&builder::variable, &builder::types> {}; }
};

}

#endif
