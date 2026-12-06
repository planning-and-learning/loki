// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef LOKI_FORMALISM_CONDITIONS_HPP_
#define LOKI_FORMALISM_CONDITIONS_HPP_

#include "loki/formalism/declarations.hpp"

#include <boost/mp11.hpp>
#include <urd/elements/flat_containers.hpp>
#include <urd/elements/view.hpp>
#include <urd/repr/sequences/flat_sequence.hpp>
#include <urd/store.hpp>
#include <variant>

// Conditions: one of the family's records, stored as it is, and read through the repository.

namespace loki::formalism
{

/// A condition: one of the family's records. Stored as it is, not interned.
using ConditionVariant = urd::index_variant<boost::mp11::mp_transform<Condition, ConditionTags>>;
using ConditionList = urd::Store<urd::sequence<ConditionVariant>, urd::flat>;
/// A condition read through the repository: the view of the record it holds.
using ConditionView = boost::mp11::mp_apply<std::variant, boost::mp11::mp_transform<EntityView, boost::mp11::mp_transform<Condition, ConditionTags>>>;
using ConditionListView = urd::resolved_range<ConditionList, Repository>;

}  // namespace loki::formalism

#endif
