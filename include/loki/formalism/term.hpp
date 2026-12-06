// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef LOKI_FORMALISM_TERM_HPP_
#define LOKI_FORMALISM_TERM_HPP_

#include "loki/formalism/declarations.hpp"

#include <boost/mp11.hpp>
#include <urd/elements/flat_containers.hpp>
#include <urd/elements/view.hpp>
#include <urd/repr/sequences/flat_sequence.hpp>
#include <urd/store.hpp>
#include <variant>

// Terms: a variable or an object, stored as it is, and read through the repository.

namespace loki::formalism
{

/// A term: a variable or an object. Stored as it is, not interned.
using Term = urd::flat_variant<urd::index<Variable>, urd::index<Object>>;
using TermList = urd::Store<urd::sequence<Term>, urd::flat>;
/// A term read through the repository: its variable's or its object's view.
using TermView = std::variant<VariableView, ObjectView>;
using TermListView = urd::resolved_range<TermList, Repository>;

}  // namespace loki::formalism

#endif
