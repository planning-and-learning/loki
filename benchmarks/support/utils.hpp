// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef LOKI_BENCHMARKS_UTILS_HPP_
#define LOKI_BENCHMARKS_UTILS_HPP_

#include <loki/loki.hpp>
#include <urd/repr/sequences/sequence.hpp>
#include <urd/store.hpp>
#include <vector>

namespace loki::benchmarks
{

using AtomList = urd::Store<urd::sequence<formalism::AtomView>>;

extern AtomList create_atoms(size_t num_objects, size_t num_predicates, formalism::Repository& repository, formalism::Builder& builder);

}

#endif
