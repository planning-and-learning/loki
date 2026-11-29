// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef LOKI_SEMANTIC_TRANSLATOR_COPY_TRANSLATOR_COMPONENT_HPP_
#define LOKI_SEMANTIC_TRANSLATOR_COPY_TRANSLATOR_COMPONENT_HPP_

#include "copy_context.hpp"
#include "loki/formalism/repository.hpp"

namespace loki::semantic::detail
{

template<typename Derived, typename Component>
class CopyTranslatorComponent
{
protected:
    explicit CopyTranslatorComponent(CopyContext& context) : m_context(&context) {}

    Derived& self() noexcept { return static_cast<Derived&>(static_cast<Component&>(*this)); }

    [[nodiscard]] const Derived& self() const noexcept { return static_cast<const Derived&>(static_cast<const Component&>(*this)); }

    [[nodiscard]] CopyContext& copy_context() const noexcept { return *m_context; }

private:
    CopyContext* m_context;
};

}  // namespace loki::semantic::detail

#endif
