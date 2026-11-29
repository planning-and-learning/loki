// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#include "module.hpp"

namespace nb = nanobind;

namespace loki::formalism
{

void bind_module_definitions(nb::module_& m)
{
    bind_semantic_errors(m);
    bind_formalism(m);
    bind_semantic_parser(m);
    bind_semantic_translator(m);
}

}  // namespace loki::formalism
