// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef LOKI_FORMALISM_CONSTRAINTS_HPP_
#define LOKI_FORMALISM_CONSTRAINTS_HPP_

#include "loki/formalism/declarations.hpp"

#include <boost/mp11.hpp>
#include <urd/elements/flat_containers.hpp>
#include <urd/elements/view.hpp>
#include <urd/repr/sequences/flat_sequence.hpp>
#include <urd/store.hpp>
#include <variant>

// Constraints (PDDL 3): one of the family's records, stored as it is, and read through the repository.

namespace loki::formalism
{

/// A constraint: one of the family's records. Stored as it is, not interned.
using ConstraintVariant = urd::index_variant<boost::mp11::mp_transform<Constraint, ConstraintTags>>;
using ConstraintList = urd::Store<urd::sequence<ConstraintVariant>, urd::flat>;
/// A constraint read through the repository: the view of the record it holds.
using ConstraintView = boost::mp11::mp_apply<std::variant, boost::mp11::mp_transform<EntityView, boost::mp11::mp_transform<Constraint, ConstraintTags>>>;
using ConstraintListView = urd::resolved_range<ConstraintList, Repository>;

}  // namespace loki::formalism

#endif
