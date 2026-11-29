// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef LOKI_SEMANTIC_DIAGNOSTICS_HPP_
#define LOKI_SEMANTIC_DIAGNOSTICS_HPP_

#include "loki/parser/diagnostic.hpp"
#include "loki/semantic/errors.hpp"

#include <functional>
#include <optional>
#include <string>

namespace loki::semantic
{

struct DiagnosticContext
{
    std::optional<std::reference_wrapper<const parser::ErrorHandlerType>> active;

    struct Scope
    {
        DiagnosticContext& diagnostics;
        std::optional<std::reference_wrapper<const parser::ErrorHandlerType>> previous;

        Scope(DiagnosticContext& diagnostics, const parser::ErrorHandlerType& error_handler);
        ~Scope();

        Scope(const Scope&) = delete;
        Scope& operator=(const Scope&) = delete;
        Scope(Scope&&) = delete;
        Scope& operator=(Scope&&) = delete;
    };

    static ygg::diagnostics::ParseError parse_error(const parser::ErrorHandlerType& error_handler, const std::string& fallback, parser::Iterator position);

    template<typename Node, typename Error>
    [[noreturn]] void throw_at(const Node& node, Error error) const
    {
        if (active)
            error.set_diagnostic(active->get().make_diagnostic(node, error.message()));
        throw error;
    }
};

}  // namespace loki::semantic

#endif
