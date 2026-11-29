// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#include "module.hpp"

#include <filesystem>
#include <loki/formalism/domain_view.hpp>
#include <loki/formalism/repository.hpp>
#include <loki/formalism/task_view.hpp>
#include <loki/semantic/parser.hpp>
#include <nanobind/stl/filesystem.h>
#include <nanobind/stl/string.h>
#include <string>

namespace nb = nanobind;

namespace loki::formalism
{

void bind_semantic_parser(nb::module_& m)
{
    using namespace nb::literals;
    nb::class_<semantic::ParserOptions>(m, "ParserOptions", "Options controlling semantic parser validation.")
        .def(nb::init<>())
        .def_rw("strict", &semantic::ParserOptions::strict, "Enable stricter semantic validation for requirements, arity, and type compatibility.")
        .def_rw("add_action_costs", &semantic::ParserOptions::add_action_costs, "Complete missing :action-costs artifacts while parsing.");

    nb::class_<semantic::Parser>(m, "Parser", "Parse a PDDL domain once and parse matching tasks against it.")
        .def(nb::init<const std::string&, semantic::ParserOptions>(), "domain_source"_a, "options"_a, "Parse a PDDL domain from a source string.")
        .def(nb::init<const std::filesystem::path&, semantic::ParserOptions>(), "domain_path"_a, "options"_a, "Parse a PDDL domain from a filesystem path.")
        .def("domain", &semantic::Parser::get_domain, "Return the parsed domain view.")
        .def("repository",
             nb::overload_cast<>(&semantic::Parser::repository),
             nb::rv_policy::reference_internal,
             "Return the repository that owns parsed domain and task objects.")
        .def("parse_task",
             nb::overload_cast<const std::string&>(&semantic::Parser::parse_task),
             "source"_a,
             "Parse a PDDL problem from a source string using this parser domain.")
        .def("parse_task",
             nb::overload_cast<const std::filesystem::path&>(&semantic::Parser::parse_task),
             "path"_a,
             "Parse a PDDL problem from a filesystem path using this parser domain.");
}

}  // namespace loki::formalism
