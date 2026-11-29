// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef LOKI_SEMANTIC_MAPPINGS_HPP_
#define LOKI_SEMANTIC_MAPPINGS_HPP_

#include "loki/formalism/enums.hpp"

#include <string>
#include <urd/repr/sequences/sequence.hpp>
#include <urd/store.hpp>
#include <vector>

namespace loki::semantic
{

// Lowercase an owned PDDL source buffer before parsing.
std::string lowercase(std::string text);
// Semantic keys strip the requirement marker after source normalization.
std::string key(std::string text);

// PDDL name <-> enum mappings.
urd::Store<urd::sequence<formalism::RequirementKind>> requirement_capabilities(formalism::RequirementKind kind);
formalism::BinaryArithmeticOperator binary_operator(std::string op);
formalism::MultiArithmeticOperator multi_operator(std::string op);

}  // namespace loki::semantic

#endif
