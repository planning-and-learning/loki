// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef LOKI_SEMANTIC_TRANSLATOR_INFER_REQUIREMENTS_HPP_
#define LOKI_SEMANTIC_TRANSLATOR_INFER_REQUIREMENTS_HPP_

#include "loki/formalism/repository.hpp"

#include <urd/repr/sequences/sequence.hpp>
#include <urd/store.hpp>
#include <vector>

namespace loki::semantic::detail
{

/// The atomic requirements that the strict parser demands for the domain, sorted: exactly those its constructs use, plus :strips.
urd::Store<urd::sequence<formalism::RequirementKind>> infer_requirements(formalism::DomainView domain);

/// The atomic requirements that the strict parser demands for the task beyond those of `domain`, sorted.
urd::Store<urd::sequence<formalism::RequirementKind>> infer_requirements(formalism::TaskView task, formalism::DomainView domain);

}  // namespace loki::semantic::detail

#endif
