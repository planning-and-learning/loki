// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef LOKI_PARSER_DIAGNOSTIC_HPP_
#define LOKI_PARSER_DIAGNOSTIC_HPP_

#include <string>
#include <urd/repr/sequences/sequence.hpp>
#include <urd/store.hpp>
#include <vector>
#include <yggdrasil/diagnostics/x3.hpp>

namespace loki::parser
{
using Iterator = std::string::const_iterator;
using Position = boost::spirit::x3::position_tagged;

using ygg::diagnostics::ErrorHandler;
using ErrorHandlerType = ErrorHandler<Iterator>;

}  // namespace loki::parser

#endif
