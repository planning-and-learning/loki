// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef LOKI_SEMANTIC_PARSER_HPP_
#define LOKI_SEMANTIC_PARSER_HPP_

#include "loki/formalism/declarations.hpp"
#include "loki/semantic/options.hpp"

#include <filesystem>
#include <memory>
#include <string>

namespace loki::semantic
{
class Parser
{
public:
    explicit Parser(const std::string& domain_source, ParserOptions options = {});
    explicit Parser(const std::filesystem::path& domain_path, ParserOptions options = {});
    ~Parser();

    Parser(const Parser&) = delete;
    Parser& operator=(const Parser&) = delete;
    Parser(Parser&&) noexcept;
    Parser& operator=(Parser&&) noexcept;

    [[nodiscard]] const formalism::Repository& repository() const noexcept;
    formalism::Repository& repository() noexcept;

    [[nodiscard]] formalism::DomainView get_domain() const noexcept;

    formalism::TaskView parse_task(const std::string& source);
    formalism::TaskView parse_task(const std::filesystem::path& path);

private:
    struct Impl;
    std::unique_ptr<Impl> m_impl;
};
}  // namespace loki::semantic

#endif
