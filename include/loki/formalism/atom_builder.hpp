// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef LOKI_FORMALISM_ATOM_BUILDER_HPP_
#define LOKI_FORMALISM_ATOM_BUILDER_HPP_

#include "loki/formalism/atom_data.hpp"

#include <urd/elements/builder.hpp>
#include <urd/elements/children.hpp>

namespace urd
{

/// The builder of Atom: its record's members, each in its built form (urd::built_t).
template<typename C>
struct builder<::loki::formalism::Atom, C>
{
    urd::key<::loki::formalism::Atom> index;
    urd::built_t<urd::index<::loki::formalism::Predicate>, C> predicate;
    urd::built_t<::loki::formalism::TermList, C> terms;

    static constexpr auto fields() noexcept { return urd::Fields<urd::field<"predicate", &builder::predicate>, urd::field<"terms", &builder::terms>> {}; }

    static constexpr auto identifying_members() noexcept { return urd::Members<&builder::predicate, &builder::terms> {}; }
};

}

#endif
