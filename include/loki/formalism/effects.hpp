// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef LOKI_FORMALISM_EFFECTS_HPP_
#define LOKI_FORMALISM_EFFECTS_HPP_

#include "loki/formalism/declarations.hpp"

#include <boost/mp11.hpp>
#include <urd/elements/flat_containers.hpp>
#include <urd/elements/view.hpp>
#include <urd/repr/sequences/flat_sequence.hpp>
#include <urd/store.hpp>
#include <variant>

// Effects: one of the family's records, stored as it is, and read through the repository.

namespace loki::formalism
{

/// An effect: one of the family's records. Stored as it is, not interned.
using EffectVariant = urd::index_variant<boost::mp11::mp_transform<Effect, EffectTags>>;
using EffectList = urd::Store<urd::sequence<EffectVariant>, urd::flat>;
/// An effect read through the repository: the view of the record it holds.
using EffectView = boost::mp11::mp_apply<std::variant, boost::mp11::mp_transform<EntityView, boost::mp11::mp_transform<Effect, EffectTags>>>;
using EffectListView = urd::resolved_range<EffectList, Repository>;

}  // namespace loki::formalism

#endif
