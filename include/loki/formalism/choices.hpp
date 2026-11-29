// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef LOKI_FORMALISM_CHOICES_HPP_
#define LOKI_FORMALISM_CHOICES_HPP_

#include "loki/formalism/effects.hpp"
#include "loki/formalism/repository.hpp"
#include "loki/formalism/views.hpp"

#include <variant>

namespace loki::formalism
{

/// Whether a oneof or probabilistic effect occurs in the effect.
///
/// A choice is drawn once per application of the effect that holds it, independently of every other choice
/// (PPDDL 1.0, NPDDL): two equal choices are two draws, and a rewrite that duplicates or merges an effect holding
/// a choice changes the semantics, where for a deterministic effect it would not.
inline bool contains_choice(EffectView effect)
{
    return std::visit(
        [](const auto& node) -> bool
        {
            using Node = std::decay_t<decltype(node)>;
            if constexpr (std::same_as<Node, EntityView<Effect<OneOfTag>>> || std::same_as<Node, EntityView<Effect<ProbabilisticTag>>>)
                return true;
            else if constexpr (std::same_as<Node, EntityView<Effect<AndTag>>>)
            {
                for (auto child : node.effects())
                    if (contains_choice(child))
                        return true;
                return false;
            }
            else if constexpr (std::same_as<Node, EntityView<Effect<ForallTag>>> || std::same_as<Node, EntityView<Effect<WhenTag>>>
                               || std::same_as<Node, EntityView<Effect<TimedTag>>>)
                return contains_choice(node.effect());
            else
                return false;
        },
        effect);
}

}  // namespace loki::formalism

#endif
