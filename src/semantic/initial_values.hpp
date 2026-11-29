// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef LOKI_SEMANTIC_INITIAL_VALUES_HPP_
#define LOKI_SEMANTIC_INITIAL_VALUES_HPP_

#include "loki/formalism/binary_function_expression_view.hpp"
#include "loki/formalism/declarations.hpp"
#include "loki/formalism/function_expression_number_view.hpp"
#include "loki/formalism/function_expressions.hpp"
#include "loki/formalism/function_term_view.hpp"
#include "loki/formalism/multi_function_expression_view.hpp"
#include "loki/formalism/unary_function_expression_view.hpp"

#include <stdexcept>
#include <type_traits>
#include <variant>

// An initial function value given by an expression (PDDL allows any numeric expression in :init): over numbers and the
// initial values of other function terms, static or fluent. The parser checks the references (each to a term with an
// initial value, no cycle: AstBuilder); a translation pass evaluates each value to a number, in dependency order.

namespace loki::semantic
{

/// Calls f(term) for each function term `expression` reads (each time it reads it).
template<typename F>
void for_each_function_term(formalism::FunctionExpressionView expression, const F& f)
{
    std::visit(
        [&]<typename E>(const E& node)
        {
            if constexpr (std::is_same_v<E, formalism::FunctionTermView>)
                f(node);
            else if constexpr (std::is_same_v<E, formalism::EntityView<formalism::FunctionExpression<formalism::UnaryTag>>>)
                for_each_function_term(node.expression(), f);
            else if constexpr (std::is_same_v<E, formalism::EntityView<formalism::FunctionExpression<formalism::BinaryTag>>>)
            {
                for_each_function_term(node.left(), f);
                for_each_function_term(node.right(), f);
            }
            else if constexpr (std::is_same_v<E, formalism::EntityView<formalism::FunctionExpression<formalism::MultiTag>>>)
            {
                for (const auto arg : node.args())
                    for_each_function_term(arg, f);
            }
        },
        expression);
}

/// The value of an initial value's expression, each function term it reads valued by `value_of(term)`. Only numbers,
/// function terms and arithmetic: ?duration and is-violated have no initial value (std::logic_error: the parser rejects
/// them there).
template<typename ValueOf>
double evaluate_initial_value(formalism::FunctionExpressionView expression, const ValueOf& value_of)
{
    return std::visit(
        [&]<typename E>(const E& node) -> double
        {
            if constexpr (std::is_same_v<E, formalism::EntityView<formalism::FunctionExpression<formalism::NumberTag>>>)
                return node.value();
            else if constexpr (std::is_same_v<E, formalism::FunctionTermView>)
                return value_of(node);
            else if constexpr (std::is_same_v<E, formalism::EntityView<formalism::FunctionExpression<formalism::UnaryTag>>>)
                return -evaluate_initial_value(node.expression(), value_of);
            else if constexpr (std::is_same_v<E, formalism::EntityView<formalism::FunctionExpression<formalism::BinaryTag>>>)
            {
                const auto left = evaluate_initial_value(node.left(), value_of);
                const auto right = evaluate_initial_value(node.right(), value_of);
                switch (node.operation())
                {
                    case formalism::BinaryArithmeticOperator::Add:
                        return left + right;
                    case formalism::BinaryArithmeticOperator::Sub:
                        return left - right;
                    case formalism::BinaryArithmeticOperator::Mul:
                        return left * right;
                    case formalism::BinaryArithmeticOperator::Div:
                        return left / right;
                }
                throw std::logic_error("evaluate_initial_value: an unknown binary operator");
            }
            else if constexpr (std::is_same_v<E, formalism::EntityView<formalism::FunctionExpression<formalism::MultiTag>>>)
            {
                const auto add = node.operation() == formalism::MultiArithmeticOperator::Add;
                auto result = add ? 0.0 : 1.0;
                for (const auto arg : node.args())
                {
                    const auto value = evaluate_initial_value(arg, value_of);
                    result = add ? result + value : result * value;
                }
                return result;
            }
            else
                throw std::logic_error("evaluate_initial_value: an initial value reads ?duration or is-violated");
        },
        expression);
}

}  // namespace loki::semantic

#endif
