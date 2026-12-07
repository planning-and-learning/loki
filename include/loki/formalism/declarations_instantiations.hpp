// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#pragma once

// The writers, comparisons and hashes kept out of line (urd::out_of_line: declarations.hpp) for the builders of
// loki::formalism::Repository, instantiated in loki's formalism/formatter.cpp: included by every source that defines such writers and writes these
// builders, so that it calls them instead of instantiating them once more (brokkr's template rules T3, T16).
#include "loki/formalism/repository.hpp"

#include <urd/out_of_line_instantiations.hpp>

URD_OUT_OF_LINE_EXTERN(loki::formalism::Repository, 51)
