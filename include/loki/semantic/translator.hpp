// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef LOKI_SEMANTIC_TRANSLATOR_HPP_
#define LOKI_SEMANTIC_TRANSLATOR_HPP_

#include "loki/formalism/domain_view.hpp"
#include "loki/formalism/repository.hpp"
#include "loki/formalism/task_view.hpp"
#include "loki/semantic/options.hpp"

#include <memory>

namespace loki::semantic
{

namespace detail
{
struct TranslationStorage;
}

class ProblemTranslationResult;

class DomainTranslationResult
{
public:
    DomainTranslationResult(formalism::DomainView original_domain_, std::shared_ptr<detail::TranslationStorage> storage_);

    [[nodiscard]] formalism::DomainView get_original_domain() const noexcept;
    [[nodiscard]] formalism::DomainView get_translated_domain() const noexcept;
    [[nodiscard]] const formalism::Repository& get_repository() const noexcept;
    formalism::Repository& get_repository() noexcept;

private:
    friend class ProblemTranslationResult;
    friend ProblemTranslationResult translate(formalism::TaskView task, const DomainTranslationResult& result, const TranslatorOptions& options);

    formalism::DomainView m_original_domain;
    std::shared_ptr<detail::TranslationStorage> m_storage;
};

class ProblemTranslationResult
{
public:
    ProblemTranslationResult(formalism::TaskView original_task_, std::shared_ptr<detail::TranslationStorage> storage_, formalism::TaskView translated_task_);

    [[nodiscard]] formalism::TaskView get_original_task() const noexcept;
    [[nodiscard]] formalism::TaskView get_translated_task() const noexcept;
    [[nodiscard]] const formalism::Repository& get_repository() const noexcept;
    formalism::Repository& get_repository() noexcept;

private:
    formalism::TaskView m_original_task;
    std::shared_ptr<detail::TranslationStorage> m_storage;
    formalism::TaskView m_translated_task;
};

DomainTranslationResult translate(formalism::DomainView domain, const TranslatorOptions& options = {});
ProblemTranslationResult translate(formalism::TaskView task, const DomainTranslationResult& result, const TranslatorOptions& options = {});

}  // namespace loki::semantic

#endif
