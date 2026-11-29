// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef LOKI_SEMANTIC_TRANSLATOR_EVALUATE_INITIAL_FUNCTION_VALUES_TRANSLATOR_HPP_
#define LOKI_SEMANTIC_TRANSLATOR_EVALUATE_INITIAL_FUNCTION_VALUES_TRANSLATOR_HPP_

#include "../initial_values.hpp"
#include "copy_translator_component.hpp"

#include <cstddef>
#include <cstdint>
#include <optional>
#include <stdexcept>
#include <urd/repr/maps/std_map.hpp>
#include <urd/repr/sequences/sequence.hpp>
#include <urd/store.hpp>

namespace loki::semantic::detail
{

/// Each initial function value given by an expression evaluated to a number (constant folding, and the initial values
/// of the function terms it reads, static or fluent, in dependency order): after it every initial value is a number.
/// The parser checked the references (AstBuilder::check_initial_value_references); a reference left undefined or cyclic
/// here is std::logic_error.
template<typename Derived>
class EvaluateInitialFunctionValuesTranslator : public CopyTranslatorComponent<Derived, EvaluateInitialFunctionValuesTranslator<Derived>>
{
public:
    explicit EvaluateInitialFunctionValuesTranslator(CopyContext& context) :
        CopyTranslatorComponent<Derived, EvaluateInitialFunctionValuesTranslator<Derived>>(context)
    {
    }

    void evaluate_initial_function_values(formalism::EntityListView<formalism::InitialFunctionValue> values,
                                          urd::built_t<urd::flat_vector<urd::index<formalism::InitialFunctionValue>>, formalism::Repository>& result);
};

template<typename Derived>
void EvaluateInitialFunctionValuesTranslator<Derived>::evaluate_initial_function_values(
    formalism::EntityListView<formalism::InitialFunctionValue> values,
    urd::built_t<urd::flat_vector<urd::index<formalism::InitialFunctionValue>>, formalism::Repository>& result)
{
    auto sources = urd::Store<urd::sequence<formalism::InitialFunctionValueView>> {};
    auto position_of = urd::Store<urd::map<formalism::FunctionTermView, std::size_t>> {};
    for (const auto value : values)
    {
        position_of.emplace(value.function(), sources.size());
        sources.push_back(value);
    }
    // Each value once, its references first: none while it is evaluated (a cycle), its number after.
    auto evaluating = urd::Store<urd::sequence<std::uint8_t>> {};
    evaluating.assign(sources.size(), 0);
    auto numbers = urd::Store<urd::sequence<std::optional<double>>> {};
    numbers.assign(sources.size(), std::nullopt);
    const auto number_of = [&](const auto& self, std::size_t i) -> double
    {
        if (numbers[i].has_value())
            return *numbers[i];
        if (evaluating[i] != 0)
            throw std::logic_error("loki: an initial function value reads itself (the parser rejects a cycle)");
        evaluating[i] = 1;
        const auto number =
            evaluate_initial_value(sources[i].value(),
                                   [&](formalism::FunctionTermView term)
                                   {
                                       const auto found = position_of.find(term);
                                       if (found == position_of.end())
                                           throw std::logic_error("loki: an initial function value reads a term without one (the parser rejects it)");
                                       return self(self, found->second);
                                   });
        evaluating[i] = 0;
        numbers[i] = number;
        return number;
    };

    result.clear();
    for (std::size_t i = 0; i < sources.size(); ++i)
    {
        auto number = formalism::checkout<formalism::FunctionExpression<formalism::NumberTag>>(this->copy_context().builder);
        number->value = number_of(number_of, i);
        const auto expression = this->copy_context().storage->repository.insert(*number, this->copy_context().storage->builder).first;
        auto data = formalism::checkout<formalism::InitialFunctionValue>(this->copy_context().builder);
        data->function = sources[i].function().index();
        urd::store(data->value, formalism::FunctionExpressionView(expression));
        result.push_back(this->copy_context().storage->repository.insert(*data, this->copy_context().storage->builder).first.index());
    }
}

}  // namespace loki::semantic::detail

#endif
