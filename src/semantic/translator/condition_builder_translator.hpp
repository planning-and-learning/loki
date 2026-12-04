// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef LOKI_SEMANTIC_TRANSLATOR_CONDITION_BUILDER_TRANSLATOR_HPP_
#define LOKI_SEMANTIC_TRANSLATOR_CONDITION_BUILDER_TRANSLATOR_HPP_

#include "copy_translator_component.hpp"

namespace loki::semantic::detail
{

template<typename Derived>
class ConditionBuilderTranslator : public CopyTranslatorComponent<Derived, ConditionBuilderTranslator<Derived>>
{
public:
    explicit ConditionBuilderTranslator(CopyContext& context) : CopyTranslatorComponent<Derived, ConditionBuilderTranslator<Derived>>(context) {}

    [[nodiscard]] std::optional<formalism::EntityView<formalism::Condition<formalism::OrTag>>> as_or(formalism::ConditionView condition) const;
    formalism::ConditionView flatten_condition(formalism::ConditionView condition);
    void append_conjunct(urd::builder<formalism::Condition<formalism::AndTag>, formalism::Repository>& data, formalism::ConditionView condition);
    void append_disjunct(urd::builder<formalism::Condition<formalism::OrTag>, formalism::Repository>& data, formalism::ConditionView condition);
    formalism::ConditionView make_conjunction(urd::builder<formalism::Condition<formalism::AndTag>, formalism::Repository>& data);
    formalism::ConditionView make_disjunction(urd::builder<formalism::Condition<formalism::OrTag>, formalism::Repository>& data);
};

template<typename Derived>
std::optional<formalism::EntityView<formalism::Condition<formalism::OrTag>>>
ConditionBuilderTranslator<Derived>::as_or(formalism::ConditionView condition) const
{
    if (std::holds_alternative<formalism::EntityView<formalism::Condition<formalism::OrTag>>>(condition))
        return std::get<formalism::EntityView<formalism::Condition<formalism::OrTag>>>(condition);
    return std::nullopt;
}

template<typename Derived>
formalism::ConditionView ConditionBuilderTranslator<Derived>::flatten_condition(formalism::ConditionView condition)
{
    return std::visit(
        [&]<typename Node>(const Node& node) -> formalism::ConditionView
        {
            if constexpr (std::is_same_v<Node, formalism::EntityView<formalism::Condition<formalism::AndTag>>>)
            {
                auto data = formalism::checkout<formalism::Condition<formalism::AndTag>>(this->copy_context().builder);
                for (auto child : node.conditions())
                {
                    const auto flat = this->self().flatten_condition(child);
                    std::visit(
                        [&]<typename FlatNode>(const FlatNode& flat_node)
                        {
                            if constexpr (std::is_same_v<FlatNode, formalism::EntityView<formalism::Condition<formalism::AndTag>>>)
                            {
                                for (auto part : flat_node.conditions())
                                    urd::append(data->conditions, part);
                            }
                            else
                            {
                                urd::append(data->conditions, flat);
                            }
                        },
                        flat);
                }
                return formalism::ConditionView(this->copy_context().storage->repository.insert(*data, this->copy_context().storage->builder).first);
            }
            else if constexpr (std::is_same_v<Node, formalism::EntityView<formalism::Condition<formalism::OrTag>>>)
            {
                auto data = formalism::checkout<formalism::Condition<formalism::OrTag>>(this->copy_context().builder);
                for (auto child : node.conditions())
                {
                    const auto flat = this->self().flatten_condition(child);
                    std::visit(
                        [&]<typename FlatNode>(const FlatNode& flat_node)
                        {
                            if constexpr (std::is_same_v<FlatNode, formalism::EntityView<formalism::Condition<formalism::OrTag>>>)
                            {
                                for (auto part : flat_node.conditions())
                                    urd::append(data->conditions, part);
                            }
                            else
                            {
                                urd::append(data->conditions, flat);
                            }
                        },
                        flat);
                }
                return formalism::ConditionView(this->copy_context().storage->repository.insert(*data, this->copy_context().storage->builder).first);
            }
            else if constexpr (std::is_same_v<Node, formalism::EntityView<formalism::Condition<formalism::ExistsTag>>>)
            {
                const auto flat = this->self().flatten_condition(node.condition());
                return std::visit(
                    [&]<typename FlatNode>(const FlatNode& flat_node) -> formalism::ConditionView
                    {
                        if constexpr (std::is_same_v<FlatNode, formalism::EntityView<formalism::Condition<formalism::ExistsTag>>>)
                        {
                            auto data = formalism::checkout<formalism::Condition<formalism::ExistsTag>>(this->copy_context().builder);
                            for (auto parameter : node.parameters())
                                data->parameters.push_back(parameter.index());
                            for (auto parameter : flat_node.parameters())
                                data->parameters.push_back(parameter.index());
                            urd::assign(data->condition, flat_node.condition());
                            return formalism::ConditionView(
                                this->copy_context().storage->repository.insert(*data, this->copy_context().storage->builder).first);
                        }
                        else
                        {
                            auto data = formalism::checkout<formalism::Condition<formalism::ExistsTag>>(this->copy_context().builder);
                            for (auto parameter : node.parameters())
                                data->parameters.push_back(parameter.index());
                            urd::assign(data->condition, flat);
                            return formalism::ConditionView(
                                this->copy_context().storage->repository.insert(*data, this->copy_context().storage->builder).first);
                        }
                    },
                    flat);
            }
            else if constexpr (std::is_same_v<Node, formalism::EntityView<formalism::Condition<formalism::ForallTag>>>)
            {
                const auto flat = this->self().flatten_condition(node.condition());
                return std::visit(
                    [&]<typename FlatNode>(const FlatNode& flat_node) -> formalism::ConditionView
                    {
                        if constexpr (std::is_same_v<FlatNode, formalism::EntityView<formalism::Condition<formalism::ForallTag>>>)
                        {
                            auto data = formalism::checkout<formalism::Condition<formalism::ForallTag>>(this->copy_context().builder);
                            for (auto parameter : node.parameters())
                                data->parameters.push_back(parameter.index());
                            for (auto parameter : flat_node.parameters())
                                data->parameters.push_back(parameter.index());
                            urd::assign(data->condition, flat_node.condition());
                            return formalism::ConditionView(
                                this->copy_context().storage->repository.insert(*data, this->copy_context().storage->builder).first);
                        }
                        else
                        {
                            auto data = formalism::checkout<formalism::Condition<formalism::ForallTag>>(this->copy_context().builder);
                            for (auto parameter : node.parameters())
                                data->parameters.push_back(parameter.index());
                            urd::assign(data->condition, flat);
                            return formalism::ConditionView(
                                this->copy_context().storage->repository.insert(*data, this->copy_context().storage->builder).first);
                        }
                    },
                    flat);
            }
            else
            {
                return condition;
            }
        },
        condition);
}

template<typename Derived>
void ConditionBuilderTranslator<Derived>::append_conjunct(urd::builder<formalism::Condition<formalism::AndTag>, formalism::Repository>& data,
                                                          formalism::ConditionView condition)
{
    std::visit(
        [&]<typename Node>(const Node& node)
        {
            if constexpr (std::is_same_v<Node, formalism::EntityView<formalism::Condition<formalism::AndTag>>>)
            {
                for (auto part : node.conditions())
                    this->self().append_conjunct(data, part);
            }
            else
            {
                urd::append(data.conditions, this->self().flatten_condition(condition));
            }
        },
        condition);
}

template<typename Derived>
void ConditionBuilderTranslator<Derived>::append_disjunct(urd::builder<formalism::Condition<formalism::OrTag>, formalism::Repository>& data,
                                                          formalism::ConditionView condition)
{
    std::visit(
        [&]<typename Node>(const Node& node)
        {
            if constexpr (std::is_same_v<Node, formalism::EntityView<formalism::Condition<formalism::OrTag>>>)
            {
                for (auto part : node.conditions())
                    this->self().append_disjunct(data, part);
            }
            else
            {
                urd::append(data.conditions, this->self().flatten_condition(condition));
            }
        },
        condition);
}

template<typename Derived>
formalism::ConditionView
ConditionBuilderTranslator<Derived>::make_conjunction(urd::builder<formalism::Condition<formalism::AndTag>, formalism::Repository>& data)
{ return formalism::ConditionView(this->copy_context().storage->repository.insert(data, this->copy_context().storage->builder).first); }

template<typename Derived>
formalism::ConditionView
ConditionBuilderTranslator<Derived>::make_disjunction(urd::builder<formalism::Condition<formalism::OrTag>, formalism::Repository>& data)
{ return formalism::ConditionView(this->copy_context().storage->repository.insert(data, this->copy_context().storage->builder).first); }

}  // namespace loki::semantic::detail

#endif
