// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#include "utils.hpp"

#include <benchmark/benchmark.h>
#include <cmath>
#include <iostream>
#include <numeric>
#include <random>
#include <urd/repr/sequences/sequence.hpp>
#include <urd/store.hpp>

namespace loki::benchmarks
{

namespace
{
struct AtomAccessResult
{
    size_t atom_identifier = 0;
    loki::formalism::PredicateView atom_predicate;
    urd::Store<urd::sequence<loki::formalism::TermView>> atom_terms;
};
}  // namespace

static AtomAccessResult access_atom_data(loki::formalism::AtomView atom)
{
    const auto atom_identifier = atom.index().value;
    const auto atom_predicate = atom.predicate();
    auto atom_terms = urd::Store<urd::sequence<loki::formalism::TermView>>();
    for (const auto& term : atom.terms())
    {
        atom_terms.push_back(term);
    }

    return AtomAccessResult {
        atom_identifier,
        atom_predicate,
        atom_terms,
    };
}

/// @brief In this benchmark, we evaluate the performance of accessing data in sequence
static void BM_IterateAtoms(benchmark::State& state)
{
    const size_t num_atoms = state.range(0);
    const size_t num_predicates = 100;
    // Choose num_objects sufficiently large, we cast to size_t to stay slightly below to fit into the cache
    const size_t num_objects = static_cast<size_t>(std::sqrt(static_cast<double>(num_atoms) / static_cast<double>(num_predicates)));
    auto repository = loki::formalism::Repository();
    auto builder = loki::formalism::Builder {};
    auto atoms = create_atoms(num_objects, num_predicates, repository, builder);
    benchmark::DoNotOptimize(atoms);

    for ([[maybe_unused]] auto _ : state)
    {
        for (const auto& atom : atoms)
        {
            auto atom_access_data = access_atom_data(atom);
            benchmark::DoNotOptimize(atom_access_data);
        }
    }

    state.SetBytesProcessed(state.iterations() * static_cast<int64_t>(atoms.size() * sizeof(loki::formalism::AtomView)));
}

static void BM_RandomlyIterateAtoms(benchmark::State& state)
{
    const size_t num_atoms = state.range(0);
    const size_t num_predicates = 100;
    const size_t num_objects = static_cast<size_t>(std::sqrt(static_cast<double>(num_atoms) / static_cast<double>(num_predicates)));
    auto repository = loki::formalism::Repository();
    auto builder = loki::formalism::Builder {};
    auto atoms = create_atoms(num_objects, num_predicates, repository, builder);
    benchmark::DoNotOptimize(atoms);

    std::random_device rd;   // Obtain a random number from hardware
    std::mt19937 eng(rd());  // Seed the generator

    for ([[maybe_unused]] auto _ : state)
    {
        urd::Store<urd::sequence<int>> indices(atoms.size());
        std::iota(indices.begin(), indices.end(), 0);
        std::shuffle(indices.begin(), indices.end(), eng);

        for (int index : indices)
        {
            auto atom_access_data = access_atom_data(atoms[index]);
            benchmark::DoNotOptimize(atom_access_data);
        }
    }

    state.SetBytesProcessed(state.iterations() * static_cast<int64_t>(atoms.size() * sizeof(loki::formalism::AtomView)));
}

}

// Tetralith has Intel Xeon Gold 6130 with L1=512KB, L2=8192KB, L3=22528KB
// sizeof(loki::AtomImpl)=56 => 9142 fit into L1, 146285 fit into L2, 402285 fit into L3

// we just choose some reasonable numbers that can be observed in planning tasks
BENCHMARK(loki::benchmarks::BM_IterateAtoms)->Arg(100);     // small tasks
BENCHMARK(loki::benchmarks::BM_IterateAtoms)->Arg(1000);    // medium tasks
BENCHMARK(loki::benchmarks::BM_IterateAtoms)->Arg(10000);   // large tasks
BENCHMARK(loki::benchmarks::BM_IterateAtoms)->Arg(100000);  // huge tasks

BENCHMARK(loki::benchmarks::BM_RandomlyIterateAtoms)->Arg(100);
BENCHMARK(loki::benchmarks::BM_RandomlyIterateAtoms)->Arg(1000);
BENCHMARK(loki::benchmarks::BM_RandomlyIterateAtoms)->Arg(10000);
BENCHMARK(loki::benchmarks::BM_RandomlyIterateAtoms)->Arg(100000);

BENCHMARK_MAIN();
