// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#include "utils.hpp"

#include <benchmark/benchmark.h>
#include <iostream>
#include <random>

namespace loki::benchmarks
{

/// @brief In this benchmark, we evaluate the performance of constructing atoms.
static void BM_ConstructAtoms(benchmark::State& state)
{
    const size_t num_objects = 100;
    const size_t num_predicates = 10;

    for ([[maybe_unused]] auto _ : state)
    {
        auto repository = loki::formalism::Repository();
        auto builder = loki::formalism::Builder {};

        auto atoms = create_atoms(num_objects, num_predicates, repository, builder);
        benchmark::DoNotOptimize(atoms);
    }
}

}

BENCHMARK(loki::benchmarks::BM_ConstructAtoms);

BENCHMARK_MAIN();
