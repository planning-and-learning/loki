// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef LOKI_SEMANTIC_TRANSLATOR_EFFECT_TRANSLATOR_HPP_
#define LOKI_SEMANTIC_TRANSLATOR_EFFECT_TRANSLATOR_HPP_

#include "copy_translator_component.hpp"
#include "loki/formalism/choices.hpp"

#include <optional>

namespace loki::semantic::detail
{

template<typename Derived>
class EffectTranslator : public CopyTranslatorComponent<Derived, EffectTranslator<Derived>>
{
public:
    explicit EffectTranslator(CopyContext& context) : CopyTranslatorComponent<Derived, EffectTranslator<Derived>>(context) {}

    formalism::EntityView<formalism::Effect<formalism::ForallTag>> copy(formalism::EntityView<formalism::Effect<formalism::ForallTag>> source);

    formalism::EffectView copy(formalism::EffectView source);
};

template<typename Derived>
formalism::EntityView<formalism::Effect<formalism::ForallTag>>
EffectTranslator<Derived>::copy(formalism::EntityView<formalism::Effect<formalism::ForallTag>> source)
{
    this->self().increment_quantifications(source.parameters());
    auto parameter_views = this->self().copy_parameter_views(source.parameters());
    this->self().enter_scope(parameter_views);
    // Held as a member (urd::as_member): the typing below replaces it by the index of the effect that wraps it.
    auto effect = urd::detail::as_member<formalism::EffectVariant>(this->self().copy(source.effect()));
    if (this->copy_context().phase == TranslationPhase::CompileTyping)
    {
        auto condition_data = formalism::checkout<formalism::Condition<formalism::AndTag>>(this->copy_context().builder);
        this->self().type_conditions_for_parameters(source.parameters(), *condition_data);
        const auto condition = this->self().make_conjunction(*condition_data);
        auto data = formalism::checkout<formalism::Effect<formalism::WhenTag>>(this->copy_context().builder);
        urd::assign(data->condition, condition);
        urd::assign(data->effect, effect);
        effect = this->copy_context().storage->repository.insert(*data, this->copy_context().storage->builder).first.index();
    }
    auto data = formalism::checkout<formalism::Effect<formalism::ForallTag>>(this->copy_context().builder);
    if (this->self().compiles_typing_now())
        this->self().copy_parameters_without_types(source.parameters(), data->parameters);
    else
        for (auto parameter : parameter_views)
            data->parameters.push_back(parameter.index());
    urd::assign(data->effect, effect);
    const auto out = this->copy_context().storage->repository.insert(*data, this->copy_context().storage->builder).first;
    this->self().leave_scope();
    return out;
}

template<typename Derived>
formalism::EffectView EffectTranslator<Derived>::copy(formalism::EffectView source)
{
    const auto* when = std::get_if<formalism::EntityView<formalism::Effect<formalism::WhenTag>>>(&source);
    if (this->copy_context().phase == TranslationPhase::RemoveUniversalQuantifiers && when && formalism::contains_choice(when->effect()))
    {
        const auto condition = this->self().make_choice_condition(this->self().copy(when->condition()));
        const auto effect = this->self().copy(when->effect());
        auto data = formalism::checkout<formalism::Effect<formalism::WhenTag>>(this->copy_context().builder);
        urd::assign(data->condition, condition);
        urd::assign(data->effect, effect);
        return this->copy_context().storage->repository.insert(*data, this->copy_context().storage->builder).first;
    }
    if (this->copy_context().phase == TranslationPhase::SplitDisjunctiveConditions && when)
    {
        const auto condition = this->self().copy(when->condition());
        const auto effect = this->self().copy(when->effect());
        if (const auto condition_or = this->self().as_or(condition))
        {
            auto data = formalism::checkout<formalism::Effect<formalism::AndTag>>(this->copy_context().builder);
            for (auto part : condition_or->conditions())
            {
                auto when_data = formalism::checkout<formalism::Effect<formalism::WhenTag>>(this->copy_context().builder);
                urd::assign(when_data->condition, part);
                urd::assign(when_data->effect, effect);
                const auto split = this->copy_context().storage->repository.insert(*when_data, this->copy_context().storage->builder).first;
                data->effects.push_back(split.index());
            }
            return this->copy_context().storage->repository.insert(*data, this->copy_context().storage->builder).first;
        }
        auto data = formalism::checkout<formalism::Effect<formalism::WhenTag>>(this->copy_context().builder);
        urd::assign(data->condition, condition);
        urd::assign(data->effect, effect);
        return this->copy_context().storage->repository.insert(*data, this->copy_context().storage->builder).first;
    }

    const auto copied = std::visit([&](const auto& arg) -> formalism::EffectView { return this->self().copy(arg); }, source);
    if (this->copy_context().phase == TranslationPhase::ToEffectNormalForm)
        return this->self().normalize_effect(copied);
    return copied;
}

}  // namespace loki::semantic::detail

#endif
