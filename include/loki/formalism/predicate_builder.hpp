// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef LOKI_FORMALISM_PREDICATE_BUILDER_HPP_
#define LOKI_FORMALISM_PREDICATE_BUILDER_HPP_

#include "loki/formalism/predicate_data.hpp"

#include <urd/elements/builder.hpp>
#include <urd/elements/children.hpp>

namespace urd
{

/// The builder of Predicate: its record's members, each in its built form (urd::built_t).
template<typename C>
struct builder<::loki::formalism::Predicate, C>
{
    urd::key<::loki::formalism::Predicate> index;
    urd::built_t<urd::flat_string, C> name;
    urd::built_t<urd::flat_vector<urd::index<::loki::formalism::Parameter>>, C> parameters;

    static constexpr auto fields() noexcept { return urd::Fields<urd::field<"name", &builder::name>, urd::field<"parameters", &builder::parameters>> {}; }

    static constexpr auto identifying_members() noexcept { return urd::Members<&builder::name, &builder::parameters> {}; }
};

}

#endif
