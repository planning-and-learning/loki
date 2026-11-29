// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef LOKI_FORMALISM_TYPE_BUILDER_HPP_
#define LOKI_FORMALISM_TYPE_BUILDER_HPP_

#include "loki/formalism/type_data.hpp"

#include <urd/elements/builder.hpp>
#include <urd/elements/children.hpp>

namespace urd
{

/// The builder of Type: its record's members, each in its built form (urd::built_t).
template<typename C>
struct builder<::loki::formalism::Type, C>
{
    urd::key<::loki::formalism::Type> index;
    urd::built_t<urd::flat_string, C> name;
    urd::built_t<urd::flat_vector<urd::index<::loki::formalism::Type>>, C> bases;

    static constexpr auto fields() noexcept { return urd::Fields<urd::field<"name", &builder::name>, urd::field<"bases", &builder::bases>> {}; }

    static constexpr auto identifying_members() noexcept { return urd::Members<&builder::name, &builder::bases> {}; }
};

}

#endif
