// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef LOKI_PARSER_CONFIG_HPP_
#define LOKI_PARSER_CONFIG_HPP_

#include "loki/parser/diagnostic.hpp"

#include <yggdrasil/diagnostics/x3.hpp>

namespace loki::parser
{
using Context = ygg::diagnostics::ParserContext<ErrorHandlerType>;
}

#endif
