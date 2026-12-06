// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef LOKI_FORMALISM_ATOM_BUILDER_HPP_
#define LOKI_FORMALISM_ATOM_BUILDER_HPP_

#include "loki/formalism/atom_data.hpp"

#include <urd/elements/pack.hpp>
#include <urd/elements/children.hpp>
#include <urd/repr/sequences/sequence.hpp>
#include <urd/store.hpp>

namespace urd
{

/// The builder of Atom: its record's members, each the counterpart of its record's.
template<typename C>
struct builder<::loki::formalism::Atom, C>
{
    urd::key<::loki::formalism::Atom> index;
    urd::child<::loki::formalism::Predicate, C> predicate;
    urd::Store<urd::sequence<std::variant<urd::child<::loki::formalism::Variable, C>, urd::child<::loki::formalism::Object, C>>>> terms;

    static constexpr auto fields() noexcept { return urd::Fields<urd::field<"predicate", &builder::predicate>, urd::field<"terms", &builder::terms>> {}; }

    static constexpr auto identifying_members() noexcept { return urd::Members<&builder::predicate, &builder::terms> {}; }
};

}

#endif
