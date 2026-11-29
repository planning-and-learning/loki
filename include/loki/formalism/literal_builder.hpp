// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef LOKI_FORMALISM_LITERAL_BUILDER_HPP_
#define LOKI_FORMALISM_LITERAL_BUILDER_HPP_

#include "loki/formalism/literal_data.hpp"

#include <urd/elements/builder.hpp>
#include <urd/elements/children.hpp>

namespace urd
{

/// The builder of Literal: its record's members, each in its built form (urd::built_t).
template<typename C>
struct builder<::loki::formalism::Literal, C>
{
    urd::key<::loki::formalism::Literal> index;
    urd::built_t<urd::index<::loki::formalism::Atom>, C> atom;
    urd::built_t<bool, C> polarity = true;

    static constexpr auto fields() noexcept { return urd::Fields<urd::field<"atom", &builder::atom>, urd::field<"polarity", &builder::polarity>> {}; }

    static constexpr auto identifying_members() noexcept { return urd::Members<&builder::atom, &builder::polarity> {}; }
};

}

#endif
