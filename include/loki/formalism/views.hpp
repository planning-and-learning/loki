// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef LOKI_FORMALISM_VIEWS_HPP_
#define LOKI_FORMALISM_VIEWS_HPP_

#include "loki/formalism/action_view.hpp"
#include "loki/formalism/atom_view.hpp"
#include "loki/formalism/axiom_view.hpp"
#include "loki/formalism/binary_function_expression_view.hpp"
#include "loki/formalism/condition_and_view.hpp"
#include "loki/formalism/condition_exists_view.hpp"
#include "loki/formalism/condition_forall_view.hpp"
#include "loki/formalism/condition_imply_view.hpp"
#include "loki/formalism/condition_literal_view.hpp"
#include "loki/formalism/condition_not_view.hpp"
#include "loki/formalism/condition_numeric_constraint_view.hpp"
#include "loki/formalism/condition_or_view.hpp"
#include "loki/formalism/condition_preference_view.hpp"
#include "loki/formalism/condition_timed_view.hpp"
#include "loki/formalism/constraint_and_view.hpp"
#include "loki/formalism/constraint_exists_view.hpp"
#include "loki/formalism/constraint_forall_view.hpp"
#include "loki/formalism/constraint_modal_view.hpp"
#include "loki/formalism/constraint_not_view.hpp"
#include "loki/formalism/constraint_or_view.hpp"
#include "loki/formalism/constraint_preference_view.hpp"
#include "loki/formalism/constraint_state_view.hpp"
#include "loki/formalism/domain_view.hpp"
#include "loki/formalism/durative_action_view.hpp"
#include "loki/formalism/effect_and_view.hpp"
#include "loki/formalism/effect_forall_view.hpp"
#include "loki/formalism/effect_literal_view.hpp"
#include "loki/formalism/effect_numeric_view.hpp"
#include "loki/formalism/effect_one_of_view.hpp"
#include "loki/formalism/effect_probabilistic_alternative_view.hpp"
#include "loki/formalism/effect_probabilistic_view.hpp"
#include "loki/formalism/effect_timed_view.hpp"
#include "loki/formalism/effect_when_view.hpp"
#include "loki/formalism/function_expression_duration_view.hpp"
#include "loki/formalism/function_expression_is_violated_view.hpp"
#include "loki/formalism/function_expression_number_view.hpp"
#include "loki/formalism/function_skeleton_view.hpp"
#include "loki/formalism/function_term_view.hpp"
#include "loki/formalism/initial_function_value_view.hpp"
#include "loki/formalism/literal_view.hpp"
#include "loki/formalism/metric_view.hpp"
#include "loki/formalism/multi_function_expression_view.hpp"
#include "loki/formalism/object_view.hpp"
#include "loki/formalism/parameter_view.hpp"
#include "loki/formalism/predicate_view.hpp"
#include "loki/formalism/requirement_view.hpp"
#include "loki/formalism/task_view.hpp"
#include "loki/formalism/timed_initial_literal_view.hpp"
#include "loki/formalism/type_view.hpp"
#include "loki/formalism/unary_function_expression_view.hpp"
#include "loki/formalism/variable_view.hpp"

#include <urd/elements/flat_containers.hpp>
#include <urd/elements/view.hpp>
#include <urd/repr/sequences/flat_sequence.hpp>
#include <urd/store.hpp>

namespace loki::formalism
{
/// The views of a list of indices of T, read through the repository.
template<typename T>
using EntityListView = urd::resolved_range<urd::Store<urd::sequence<urd::index<T>>, urd::flat>, Repository>;
}  // namespace loki::formalism

#endif
