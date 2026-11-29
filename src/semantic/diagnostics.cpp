// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#include "diagnostics.hpp"

namespace loki::semantic
{

DiagnosticContext::Scope::Scope(DiagnosticContext& diagnostics_, const parser::ErrorHandlerType& error_handler) :
    diagnostics(diagnostics_),
    previous(diagnostics_.active)
{ diagnostics.active = std::cref(error_handler); }

DiagnosticContext::Scope::~Scope() { diagnostics.active = previous; }

ygg::diagnostics::ParseError
DiagnosticContext::parse_error(const parser::ErrorHandlerType& error_handler, const std::string& fallback, parser::Iterator position)
{
    auto error = ygg::diagnostics::ParseError(fallback);
    error.set_diagnostic(error_handler.diagnostic(fallback, position));
    return error;
}

}  // namespace loki::semantic
