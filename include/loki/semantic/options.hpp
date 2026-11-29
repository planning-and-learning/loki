// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef LOKI_SEMANTIC_OPTIONS_HPP_
#define LOKI_SEMANTIC_OPTIONS_HPP_

namespace loki::semantic
{

struct ParserOptions
{
    bool strict = false;
    // Complete missing :action-costs artifacts instead of erroring; if the domain does not
    // declare :action-costs, injects the requirement, total-cost, and unit-cost effects.
    bool add_action_costs = true;
};

struct TranslatorOptions
{
    bool compile_typing = true;
    bool compile_conditional_effects = false;
    // Add the = predicate and (= o o) initial literals; turn off for consumers with native equality.
    bool materialize_equality = true;
    // Normalize + and * expressions modulo associativity, commutativity, and their units.
    bool normalize_arithmetic_expressions = false;
};

}  // namespace loki::semantic

#endif
