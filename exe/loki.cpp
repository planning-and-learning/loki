// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#include <argparse/argparse.hpp>
#include <cstdlib>
#include <exception>
#include <filesystem>
#include <fmt/format.h>
#include <fstream>
#include <iostream>
#include <loki/semantic/options.hpp>
#include <loki/semantic/parser.hpp>
#include <loki/semantic/translator.hpp>
#include <span>
#include <stdexcept>
#include <string>
#include <string_view>

#ifndef LOKI_VERSION
#define LOKI_VERSION "unknown"
#endif

static constexpr auto version = LOKI_VERSION;

static void write_file(const std::filesystem::path& path, std::string_view text)
{
    auto out = std::ofstream(path);
    if (!out)
        throw std::runtime_error("Could not open output file: " + path.string());

    out << text;
    if (!out)
        throw std::runtime_error("Could not write output file: " + path.string());
}

static int run(const argparse::ArgumentParser& program)
{
    const auto domain_filepath = std::filesystem::path(program.get<std::string>("domain"));
    const auto problem_filepath = std::filesystem::path(program.get<std::string>("problem"));
    const auto verbose = program.get<bool>("--verbose");

    if (problem_filepath.empty() && program.is_used("--out-problem"))
        throw std::runtime_error("--out-problem requires a problem file.");

    auto parser_options = loki::semantic::ParserOptions();
    parser_options.strict = program.get<bool>("--strict");
    parser_options.add_action_costs = program.get<bool>("--add-action-costs");

    auto translator_options = loki::semantic::TranslatorOptions();
    translator_options.compile_typing = program.get<bool>("--compile-typing");
    translator_options.compile_conditional_effects = program.get<bool>("--compile-conditional-effects");
    translator_options.materialize_equality = program.get<bool>("--materialize-equality");
    translator_options.normalize_arithmetic_expressions = program.get<bool>("--normalize-arithmetic-expressions");
    translator_options.uniquify_constraint_variables = program.get<bool>("--uniquify-constraint-variables");

    auto parser = loki::semantic::Parser(domain_filepath, parser_options);
    const auto domain = parser.get_domain();

    const auto domain_translation_result = loki::semantic::translate(domain, translator_options);
    const auto translated_domain_text = fmt::format("{}", domain_translation_result.get_translated_domain());
    if (verbose)
        std::cout << translated_domain_text << '\n';

    if (program.is_used("--out-domain"))
        write_file(program.get<std::string>("--out-domain"), translated_domain_text);

    if (!problem_filepath.empty())
    {
        auto task = parser.parse_task(problem_filepath);

        const auto translated_task_result = loki::semantic::translate(task, domain_translation_result, translator_options);
        const auto translated_task_text = fmt::format("{}", translated_task_result.get_translated_task());
        if (verbose)
            std::cout << translated_task_text << '\n';

        if (program.is_used("--out-problem"))
            write_file(program.get<std::string>("--out-problem"), translated_task_text);
    }

    return 0;
}

int main(int argc, char** argv)
{
    const auto arguments = std::span(argv, static_cast<size_t>(argc));
    try
    {
        auto program = argparse::ArgumentParser("loki", version, argparse::default_arguments::help);
        program.add_argument("-V", "--version").default_value(false).implicit_value(true).help("Print version information and exit.");

        program.add_argument("domain").required().help("The path to the PDDL domain file.");
        program.add_argument("problem").default_value(std::string {}).help("The path to the PDDL problem file.");
        program.add_argument("-d", "--out-domain").help("The path to the output PDDL domain file.");
        program.add_argument("-p", "--out-problem").help("The path to the output PDDL problem file.");
        program.add_argument("-s", "--strict")
            .default_value(false)
            .implicit_value(true)
            .help("Enable strict semantic checks for requirements, arity, and type compatibility.");
        program.add_argument("-v", "--verbose").default_value(false).implicit_value(true).help("Enable verbose console prints.");
        program.add_argument("--add-action-costs")
            .default_value(false)
            .implicit_value(true)
            .help("Complete missing :action-costs artifacts; without :action-costs, inject the requirement, total-cost, and unit-cost effects.");
        program.add_argument("--compile-typing")
            .default_value(false)
            .implicit_value(true)
            .help("Compile typing away into type predicates and remove type annotations.");
        program.add_argument("--compile-conditional-effects")
            .default_value(false)
            .implicit_value(true)
            .help("Split actions to eliminate top-level conditional effects after effect normalization.");
        program.add_argument("--materialize-equality")
            .default_value(false)
            .implicit_value(true)
            .help("Add the = predicate and (= o o) initial literals for consumers without native equality handling.");
        program.add_argument("--normalize-arithmetic-expressions")
            .default_value(false)
            .implicit_value(true)
            .help("Normalize addition and multiplication modulo associativity, commutativity, and identity elements.");
        program.add_argument("--uniquify-constraint-variables")
            .default_value(false)
            .implicit_value(true)
            .help("Give every binder of the constraints and of actions' preferences a variable of its own.");

        // Before parsing, which would first demand the domain file.
        if (arguments.size() == 2 && (std::string_view(arguments[1]) == "-V" || std::string_view(arguments[1]) == "--version"))
        {
            std::cout << version << '\n';
            return 0;
        }

        try
        {
            program.parse_args(argc, argv);
        }
        catch (const std::runtime_error& err)
        {
            std::cerr << err.what() << "\n";
            std::cerr << program;
            return 1;
        }

        return run(program);
    }
    catch (const std::exception& err)
    {
        std::cerr << err.what() << "\n";
        return 1;
    }
}
