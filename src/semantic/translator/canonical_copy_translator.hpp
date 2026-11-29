// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef LOKI_SEMANTIC_TRANSLATOR_CANONICAL_COPY_TRANSLATOR_HPP_
#define LOKI_SEMANTIC_TRANSLATOR_CANONICAL_COPY_TRANSLATOR_HPP_

#include "loki/formalism/repository.hpp"

#include <memory>
#include <utility>

namespace loki::semantic::detail
{

struct TranslationStorage;

class CanonicalCopyTranslator
{
public:
    explicit CanonicalCopyTranslator(std::shared_ptr<TranslationStorage> storage);

    std::pair<formalism::DomainView, bool> copy(formalism::DomainView domain);
    std::pair<formalism::TaskView, bool> copy(formalism::TaskView task);

private:
    std::shared_ptr<TranslationStorage> m_storage;

    /// The copy of every entity below the domain and the task: memoized, children copied first.
    template<typename T>
    formalism::EntityView<T> copy_child(formalism::EntityView<T> source);
    /// A task's domain: the translated domain once there is one.
    formalism::DomainView copy_child(formalism::DomainView source);
    /// The copy of a domain or a task and whether it is new: itself where the storage's repository already holds it.
    template<typename T>
    std::pair<formalism::EntityView<T>, bool> copy_root(formalism::EntityView<T> source);
};

inline auto copy(formalism::DomainView source, CanonicalCopyTranslator& context) { return context.copy(source); }

inline auto copy(formalism::TaskView source, CanonicalCopyTranslator& context) { return context.copy(source); }

}  // namespace loki::semantic::detail

#endif
