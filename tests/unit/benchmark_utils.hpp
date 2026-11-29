// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef LOKI_TESTS_BENCHMARK_UTILS_HPP_
#define LOKI_TESTS_BENCHMARK_UTILS_HPP_

#include <filesystem>
#include <optional>
#include <string>
#include <urd/repr/sequences/sequence.hpp>
#include <urd/store.hpp>
#include <utility>
#include <vector>
#include <yggdrasil/serialization/json_suite.hpp>

namespace loki::tests
{

struct SuiteCase
{
    std::string name;
    std::filesystem::path domain_file;
    std::optional<std::filesystem::path> task_file;
};

inline urd::Store<urd::sequence<SuiteCase>> load_suite_cases(const std::filesystem::path& suite_json,
                                                             const std::optional<std::filesystem::path>& prefix = std::nullopt)
{
    const auto suite_value = ygg::common::load_json_file(suite_json);
    const auto& suite = ygg::common::as_object(suite_value, "suite");
    const auto base = prefix ? *prefix : ygg::common::suite_prefix_path(suite);
    auto result = urd::Store<urd::sequence<SuiteCase>> {};
    for (const auto& case_value : ygg::common::as_array(suite, "cases", "suite"))
    {
        const auto& object = ygg::common::as_object(case_value, "case");
        auto item = SuiteCase { ygg::common::as_string(object, "name", "case"),
                                ygg::common::resolve_path(base, ygg::common::as_string(object, "domain_file", "case")),
                                std::nullopt };
        if (object.if_contains("task_file"))
            item.task_file = ygg::common::resolve_path(base, ygg::common::as_string(object, "task_file", "case"));
        result.push_back(std::move(item));
    }
    return result;
}

inline urd::Store<urd::sequence<SuiteCase>> benchmark_suite_cases()
{ return load_suite_cases(ygg::common::root_path() / "tests/support/data/parser_counts_suite.json", std::filesystem::path(BENCHMARKS_DIR)); }

inline urd::Store<urd::sequence<SuiteCase>> fixture_suite_cases() { return load_suite_cases(ygg::common::root_path() / "tests/support/data/suite.json"); }

// Benchmark cases plus the loki mini-corpus: the exhaustive input set for positive invariants.
inline urd::Store<urd::sequence<SuiteCase>> all_positive_cases()
{
    auto result = benchmark_suite_cases();
    auto fixtures = fixture_suite_cases();
    result.insert(result.end(), fixtures.begin(), fixtures.end());
    return result;
}

inline std::filesystem::path fixture_path(const std::string& case_dir, const std::string& file = "domain.pddl")
{ return ygg::common::root_path() / "tests/support/data" / case_dir / file; }

}  // namespace loki::tests

#endif
