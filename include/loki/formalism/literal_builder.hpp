// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef LOKI_FORMALISM_LITERAL_BUILDER_HPP_
#define LOKI_FORMALISM_LITERAL_BUILDER_HPP_

#include "loki/formalism/literal_data.hpp"

#include <urd/elements/pack.hpp>
#include <urd/elements/children.hpp>

namespace urd
{

/// The builder of Literal: its record's members, each the counterpart of its record's.
template<typename C>
struct builder<::loki::formalism::Literal, C>
{
    urd::key<::loki::formalism::Literal> index;
    urd::child<::loki::formalism::Atom, C> atom;
    bool polarity = true;

    static constexpr auto fields() noexcept { return urd::Fields<urd::field<"atom", &builder::atom>, urd::field<"polarity", &builder::polarity>> {}; }

    static constexpr auto identifying_members() noexcept { return urd::Members<&builder::atom, &builder::polarity> {}; }
};

}

#endif
