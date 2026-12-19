// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef LOKI_SEMANTIC_AST_MAPPINGS_HPP_
#define LOKI_SEMANTIC_AST_MAPPINGS_HPP_

#include "loki/ast/ast_fwd.hpp"
#include "loki/formalism/enums.hpp"

#include <urd/repr/sequences/sequence.hpp>
#include <urd/store.hpp>
#include <vector>
#include <yggdrasil/diagnostics/declarations.hpp>

namespace loki::semantic
{

// PDDL names in the AST <-> enum mappings, with diagnostics for unknown names.
formalism::RequirementKind requirement_kind(const ast::Requirement& node, const ygg::diagnostics::DiagnosticContext& diagnostics);
urd::Store<urd::sequence<formalism::RequirementKind>> requirement_capabilities(const ast::Requirement& node,
                                                                               const ygg::diagnostics::DiagnosticContext& diagnostics);
formalism::BinaryComparator comparator(const ast::ConditionNumericConstraint& node, const ygg::diagnostics::DiagnosticContext& diagnostics);
formalism::NumericEffectOperator numeric_effect_operator(const ast::EffectNumeric& node, const ygg::diagnostics::DiagnosticContext& diagnostics);

}  // namespace loki::semantic

#endif
