// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#include "ast_mappings.hpp"
#include "builder.hpp"
#include "checks.hpp"
#include "context.hpp"
#include "loki/semantic/errors.hpp"

#include <yggdrasil/diagnostics/x3.hpp>
#include "initial_values.hpp"
#include "loki/ast/ast.hpp"
#include "loki/formalism/conditions.hpp"
#include "loki/formalism/effects.hpp"
#include "loki/formalism/repository.hpp"
#include "loki/semantic/errors.hpp"
#include "mappings.hpp"

#include <algorithm>
#include <cmath>
#include <concepts>
#include <cstddef>
#include <cstdint>
#include <fmt/format.h>
#include <optional>
#include <string>
#include <string_view>
#include <urd/elements/children.hpp>
#include <urd/repr/maps/std_map.hpp>
#include <urd/repr/sequences/sequence.hpp>
#include <urd/store.hpp>
#include <utility>
#include <variant>

namespace loki::semantic
{
namespace
{
/// Its value, if the expression is a number.
std::optional<double> number_of(formalism::FunctionExpressionView expression)
{
    if (const auto* number = std::get_if<formalism::EntityView<formalism::FunctionExpression<formalism::NumberTag>>>(&expression))
        return number->value();
    else
        return std::nullopt;
}

/// Whether the expression is a number no less than 0.
bool is_nonnegative_number(formalism::FunctionExpressionView expression)
{
    const auto number = number_of(expression);
    return number && *number >= 0;
}

/// Whether the expression is the 0-ary function term `name`.
bool is_term(formalism::FunctionExpressionView expression, std::string_view name)
{
    const auto* term = std::get_if<formalism::FunctionTermView>(&expression);
    return term && std::string_view(term->function().name()) == name && term->terms().empty();
}

/// Whether the expression reads the 0-ary function term `name`.
bool reads_term(formalism::FunctionExpressionView expression, std::string_view name)
{
    return std::visit(
        [&]<typename Node>(const Node& node) -> bool
        {
            if constexpr (std::same_as<Node, formalism::FunctionTermView>)
                return is_term(expression, name);
            else if constexpr (std::same_as<Node, formalism::EntityView<formalism::FunctionExpression<formalism::UnaryTag>>>)
                return reads_term(node.expression(), name);
            else if constexpr (std::same_as<Node, formalism::EntityView<formalism::FunctionExpression<formalism::BinaryTag>>>)
                return reads_term(node.left(), name) || reads_term(node.right(), name);
            else if constexpr (std::same_as<Node, formalism::EntityView<formalism::FunctionExpression<formalism::MultiTag>>>)
                return std::ranges::any_of(node.args(), [&](const auto argument) { return reads_term(argument, name); });
            else
                return false;
        },
        expression);
}

/// Whether the expression is what :action-costs lets a metric minimize: (total-cost) or, with :durative-actions, a
/// linear combination of (total-cost) and (total-time) with weights no less than 0.
bool is_action_costs_metric(formalism::FunctionExpressionView expression, bool durative)
{
    if (!durative)
        return is_term(expression, "total-cost");
    return std::visit(
        [&]<typename Node>(const Node& node) -> bool
        {
            if constexpr (std::same_as<Node, formalism::FunctionTermView>)
            {
                return is_term(expression, "total-cost") || is_term(expression, "total-time");
            }
            else if constexpr (std::same_as<Node, formalism::EntityView<formalism::FunctionExpression<formalism::BinaryTag>>>)
            {
                if (node.operation() == formalism::BinaryArithmeticOperator::Add)
                    return is_action_costs_metric(node.left(), durative) && is_action_costs_metric(node.right(), durative);
                else if (node.operation() == formalism::BinaryArithmeticOperator::Mul)
                    return (is_nonnegative_number(node.left()) && is_action_costs_metric(node.right(), durative))
                           || (is_nonnegative_number(node.right()) && is_action_costs_metric(node.left(), durative));
                else
                    return false;
            }
            else if constexpr (std::same_as<Node, formalism::EntityView<formalism::FunctionExpression<formalism::MultiTag>>>)
            {
                auto combinations = std::size_t { 0 };
                for (const auto argument : node.args())
                {
                    if (node.operation() == formalism::MultiArithmeticOperator::Mul && is_nonnegative_number(argument))
                        continue;
                    if (!is_action_costs_metric(argument, durative))
                        return false;
                    ++combinations;
                }
                return node.operation() == formalism::MultiArithmeticOperator::Add || combinations == 1;
            }
            else
            {
                return false;
            }
        },
        expression);
}
}

formalism::EffectView AstBuilder::parse_effect(const ast::Effect& effect)
{
    return boost::apply_visitor([&](const auto& node) { return parse_effect_node(node); }, effect);
}

formalism::EffectView AstBuilder::parse_effect_node(const ast::EffectLiteral& node)
{
    const auto literal = parse_literal(node.literal);
    auto data = formalism::checkout<formalism::Effect<formalism::LiteralTag>>(m_builder);
    data->literal = literal.index();
    return repo().insert(*data, m_builder).first;
}

formalism::EffectView AstBuilder::parse_effect_node(const ast::EffectAnd& node)
{
    auto data = formalism::checkout<formalism::Effect<formalism::AndTag>>(m_builder);
    for (const auto& child : node.effects)
        urd::append(data->effects, parse_effect(child.get()));
    return repo().insert(*data, m_builder).first;
}

formalism::EffectView AstBuilder::parse_effect_node(const ast::EffectNumeric& node)
{
    const auto op = numeric_effect_operator(node, m_diagnostics);
    // Bare :action-costs permits only writes of the form (increase (total-cost) ...).
    const auto is_total_cost_increase = op == formalism::NumericEffectOperator::Increase && key(node.function.function.text) == "total-cost";
    // Bare :rewards permits any write to (reward).
    const auto is_reward_write = m_parse_context.active_rewards && key(node.function.function.text) == "reward";
    if (m_parse_context.active_action_costs && is_total_cost_increase)
        checks().mark_requirement_used(formalism::RequirementKind::ActionCosts);
    else if (is_reward_write)
        checks().mark_requirement_used(formalism::RequirementKind::Rewards);
    else
        checks().require_requirement(formalism::RequirementKind::NumericFluents, node);
    if (m_options.strict && !m_parse_context.active_numeric_fluents && !(m_parse_context.active_action_costs && is_total_cost_increase) && !is_reward_write)
        m_diagnostics.throw_at(node, MissingRequirementError("numeric-fluents"));
    auto skeleton = function(node.function.function, node.function.terms.size());
    if (m_domain_context.declared_functions.contains(key(node.function.function.text)))
        checks().check_argument_types(key(node.function.function.text), skeleton.parameters(), node.function.terms, node.function.function);
    auto function_data = formalism::checkout<formalism::FunctionTerm>(m_builder);
    function_data->function = skeleton.index();
    for (const auto& term : node.function.terms)
        urd::append(function_data->terms, parse_term(term));
    const auto function_term = repo().insert(*function_data, m_builder).first;
    const auto expression = parse_function_expression(node.expression.get());
    // Bare :action-costs: an action's cost is a number no less than 0 or a function term (other than total-cost).
    if (m_parse_context.active_action_costs && !m_parse_context.active_numeric_fluents && is_total_cost_increase && !is_nonnegative_number(expression)
        && (!std::holds_alternative<formalism::FunctionTermView>(expression) || is_term(expression, "total-cost")))
        m_diagnostics.throw_at(node.expression,
                               ygg::diagnostics::SemanticError("A cost under :action-costs is not a number no less than 0 or a function term"));
    auto data = formalism::checkout<formalism::Effect<formalism::NumericTag>>(m_builder);
    data->operation = op;
    data->function = function_term.index();
    urd::assign(data->expression, expression);
    return repo().insert(*data, m_builder).first;
}

formalism::EffectView AstBuilder::parse_effect_node(const ast::EffectForall& node)
{
    checks().require_requirement(formalism::RequirementKind::UniversalPreconditions, node);
    auto scope = VariableScope(m_parse_context);
    auto parameters = parse_parameters(node.parameters);
    auto child = parse_effect(node.effect.get());
    auto data = formalism::checkout<formalism::Effect<formalism::ForallTag>>(m_builder);
    urd::assign(data->parameters, parameters);
    urd::assign(data->effect, child);
    return repo().insert(*data, m_builder).first;
}

formalism::EffectView AstBuilder::parse_effect_node(const ast::EffectWhen& node)
{
    checks().require_requirement(formalism::RequirementKind::ConditionalEffects, node);
    const auto condition = parse_condition(node.condition.get());
    const auto effect = parse_effect(node.effect.get());
    auto data = formalism::checkout<formalism::Effect<formalism::WhenTag>>(m_builder);
    urd::assign(data->condition, condition);
    urd::assign(data->effect, effect);
    return repo().insert(*data, m_builder).first;
}

formalism::EffectView AstBuilder::parse_effect_node(const ast::EffectOneOf& node)
{
    checks().require_requirement(formalism::RequirementKind::NonDeterministic, node);
    auto data = formalism::checkout<formalism::Effect<formalism::OneOfTag>>(m_builder);
    for (const auto& child : node.effects)
        urd::append(data->effects, parse_effect(child.get()));
    return repo().insert(*data, m_builder).first;
}

formalism::EffectView AstBuilder::parse_effect_node(const ast::EffectProbabilistic& node)
{
    checks().require_requirement(formalism::RequirementKind::ProbabilisticEffects, node);
    auto total = 0.0;
    auto data = formalism::checkout<formalism::Effect<formalism::ProbabilisticTag>>(m_builder);
    auto alternative_data = formalism::checkout<formalism::EffectProbabilisticAlternative>(m_builder);
    for (const auto& alternative : node.alternatives)
    {
        // A fraction n/d, as PPDDL allows, is its quotient.
        if (alternative.denominator && *alternative.denominator == 0.0)
            m_diagnostics.throw_at(alternative, InvalidProbabilisticEffectError("the denominator of a probability is not 0"));
        const auto probability = alternative.denominator ? alternative.probability / *alternative.denominator : alternative.probability;
        if (!std::isfinite(probability) || probability < 0.0 || probability > 1.0)
            m_diagnostics.throw_at(alternative, InvalidProbabilisticEffectError("probability must be in [0, 1]"));
        total += probability;
        const auto effect = parse_effect(alternative.effect.get());
        urd::clear_fields(*alternative_data);
        alternative_data->probability = probability;
        urd::assign(alternative_data->effect, effect);
        data->alternatives.emplace_back(repo().insert(*alternative_data, m_builder).first.index());
    }
    constexpr auto rounding_tolerance = 1e-9;
    if (total > 1.0 + rounding_tolerance)
        m_diagnostics.throw_at(node, InvalidProbabilisticEffectError("probabilities sum to more than 1"));
    return repo().insert(*data, m_builder).first;
}

formalism::ActionView AstBuilder::parse_action(const ast::Action& node)
{
    checks().mark_requirement_used(formalism::RequirementKind::Strips);
    const auto name = key(node.name.text);
    auto scope = VariableScope(m_parse_context);
    auto parameters = parse_parameters(node.parameters);
    auto precondition = std::optional<formalism::ConditionView> {};
    if (node.precondition)
    {
        const auto preferences = FlagScope(m_parse_context.preferences_allowed, true);
        precondition = parse_condition(*node.precondition);
    }
    auto effect = std::optional<formalism::EffectView> {};
    if (node.effect)
        effect = parse_effect(*node.effect);
    auto data = formalism::checkout<formalism::Action>(m_builder);
    data->name = urd::flat_string(name);
    data->original_name = data->name;
    urd::assign(data->parameters, parameters);
    data->original_arity = data->parameters.size();
    if (precondition)
        urd::assign(data->precondition, *precondition);
    if (effect)
        urd::assign(data->effect, *effect);
    return repo().insert(*data, m_builder).first;
}

formalism::AxiomView AstBuilder::parse_axiom(const ast::Axiom& node)
{
    auto scope = VariableScope(m_parse_context);
    auto parameters = parse_parameters(node.head.parameters);
    auto pred = predicate(node.head.name, parameters.size());
    auto atom_data = formalism::checkout<formalism::Atom>(m_builder);
    atom_data->predicate = pred.index();
    for (const auto& group : node.head.parameters)
        for (const auto& identifier : group.names)
        {
            auto term = ast::Term {};
            term.name = identifier;
            term.variable = true;
            urd::append(atom_data->terms, parse_term(term));
        }
    auto atom = repo().insert(*atom_data, m_builder).first;
    auto literal_data = formalism::checkout<formalism::Literal>(m_builder);
    literal_data->atom = atom.index();
    literal_data->polarity = true;
    auto head = repo().insert(*literal_data, m_builder).first;
    auto condition = parse_condition(node.condition);
    auto data = formalism::checkout<formalism::Axiom>(m_builder);
    urd::assign(data->parameters, parameters);
    data->original_arity = data->parameters.size();
    data->head = head.index();
    urd::assign(data->condition, condition);
    return repo().insert(*data, m_builder).first;
}

void AstBuilder::parse_initial_element(const ast::Literal& literal, InitialElements& elements) { elements.literals.push_back(parse_literal(literal)); }

void AstBuilder::parse_initial_element(const ast::InitialFunctionValue& value, InitialElements& elements)
{
    const auto function = parse_function_term(value.function);
    const auto expression = parse_function_expression(value.value);
    // Bare :action-costs: no function is initialized to a value below 0 (an action's cost is never negative).
    if (const auto number = number_of(expression); m_parse_context.active_action_costs && !m_parse_context.active_numeric_fluents && number && *number < 0)
        m_diagnostics.throw_at(value, ygg::diagnostics::SemanticError("A function under :action-costs is initialized to a value below 0"));
    auto data = formalism::checkout<formalism::InitialFunctionValue>(m_builder);
    data->function = function.index();
    urd::assign(data->value, expression);
    elements.values.push_back(repo().insert(*data, m_builder).first);
    elements.value_nodes.push_back(&value);
}

void AstBuilder::check_initial_value_references(const InitialElements& elements) const
{
    // The position of each term's initial value, then a depth-first walk over the terms each value reads.
    auto position_of = urd::Store<urd::map<formalism::FunctionTermView, std::size_t>> {};
    for (std::size_t i = 0; i < elements.values.size(); ++i)
        position_of.emplace(elements.values[i].function(), i);
    enum class Visit : std::uint8_t
    {
        Unvisited,
        Visiting,
        Done
    };
    auto visits = urd::Store<urd::sequence<Visit>> {};
    visits.assign(elements.values.size(), Visit::Unvisited);
    const auto visit = [&](const auto& self, std::size_t i) -> void
    {
        visits[i] = Visit::Visiting;
        for_each_function_term(
            elements.values[i].value(),
            [&](formalism::FunctionTermView term)
            {
                const auto found = position_of.find(term);
                if (found == position_of.end())
                    m_diagnostics.throw_at(*elements.value_nodes[i],
                                           ygg::diagnostics::SemanticError(fmt::format("The initial value reads a term of {}, which has no initial value",
                                                                                       std::string(term.function().name()))));
                const auto j = found->second;
                if (visits[j] == Visit::Visiting)
                    m_diagnostics.throw_at(
                        *elements.value_nodes[i],
                        ygg::diagnostics::SemanticError(fmt::format("The initial value reads a term of {}, whose initial value reads it back (a cycle)",
                                                                    std::string(term.function().name()))));
                if (visits[j] == Visit::Unvisited)
                    self(self, j);
            });
        visits[i] = Visit::Done;
    };
    for (std::size_t i = 0; i < elements.values.size(); ++i)
        if (visits[i] == Visit::Unvisited)
            visit(visit, i);
}

void AstBuilder::parse_initial_element(const ast::InitialProbabilistic& value, InitialElements& elements)
{
    // A probabilistic effect on the initial state: each alternative's literals and function values (as assignments).
    checks().require_requirement(formalism::RequirementKind::ProbabilisticEffects, value);
    auto total = 0.0;
    auto data = formalism::checkout<formalism::Effect<formalism::ProbabilisticTag>>(m_builder);
    auto alternative_data = formalism::checkout<formalism::EffectProbabilisticAlternative>(m_builder);
    for (const auto& alternative : value.alternatives)
    {
        if (alternative.denominator && *alternative.denominator == 0.0)
            m_diagnostics.throw_at(alternative, InvalidProbabilisticEffectError("the denominator of a probability is not 0"));
        const auto probability = alternative.denominator ? alternative.probability / *alternative.denominator : alternative.probability;
        if (!std::isfinite(probability) || probability < 0.0 || probability > 1.0)
            m_diagnostics.throw_at(alternative, InvalidProbabilisticEffectError("probability must be in [0, 1]"));
        total += probability;
        auto conjunction = formalism::checkout<formalism::Effect<formalism::AndTag>>(m_builder);
        for (const auto& atom : alternative.atoms)
        {
            boost::apply_visitor(
                [&]<typename Node>(const Node& node)
                {
                    if constexpr (std::is_same_v<Node, ast::Literal>)
                    {
                        auto literal_data = formalism::checkout<formalism::Effect<formalism::LiteralTag>>(m_builder);
                        literal_data->literal = parse_literal(node).index();
                        urd::append(conjunction->effects, formalism::EffectView(repo().insert(*literal_data, m_builder).first));
                    }
                    else
                    {
                        auto numeric_data = formalism::checkout<formalism::Effect<formalism::NumericTag>>(m_builder);
                        numeric_data->operation = formalism::NumericEffectOperator::Assign;
                        numeric_data->function = parse_function_term(node.function).index();
                        urd::assign(numeric_data->expression, parse_function_expression(node.value));
                        urd::append(conjunction->effects, formalism::EffectView(repo().insert(*numeric_data, m_builder).first));
                    }
                },
                atom);
        }
        urd::clear_fields(*alternative_data);
        alternative_data->probability = probability;
        urd::assign(alternative_data->effect, formalism::EffectView(repo().insert(*conjunction, m_builder).first));
        data->alternatives.emplace_back(repo().insert(*alternative_data, m_builder).first.index());
    }
    constexpr auto rounding_tolerance = 1e-9;
    if (total > 1.0 + rounding_tolerance)
        m_diagnostics.throw_at(value, InvalidProbabilisticEffectError("probabilities sum to more than 1"));
    elements.effects.push_back(repo().insert(*data, m_builder).first);
}

std::optional<formalism::RequirementKind> AstBuilder::implicit_metric_requirement(const ast::FunctionExpression& expression) const
{
    auto has_violations = false;
    auto has_total_time = false;
    auto has_functions = false;
    const auto durative = m_parse_context.active_requirements.contains(formalism::RequirementKind::DurativeActions);
    const auto visit = [&](const auto& self, const ast::FunctionExpression& node) -> void
    {
        boost::apply_visitor(
            [&]<typename Node>(const Node& part)
            {
                if constexpr (std::is_same_v<Node, ast::FunctionExpressionIsViolated>)
                    has_violations = true;
                else if constexpr (std::is_same_v<Node, ast::FunctionExpressionFunction>)
                {
                    if (durative && key(part.term.function.text) == "total-time" && part.term.terms.empty())
                        has_total_time = true;
                    else
                        has_functions = true;
                }
                else if constexpr (std::is_same_v<Node, ast::FunctionExpressionDuration>)
                    has_functions = true;
                else if constexpr (std::is_same_v<Node, ast::FunctionExpressionUnary>)
                    self(self, part.expression.get());
                else if constexpr (std::is_same_v<Node, ast::FunctionExpressionBinary>)
                {
                    self(self, part.left.get());
                    self(self, part.right.get());
                }
                else if constexpr (std::is_same_v<Node, ast::FunctionExpressionMulti>)
                {
                    for (const auto& operand : part.expressions)
                        self(self, operand.get());
                }
            },
            node);
    };
    visit(visit, expression);
    if (has_functions || !(has_violations || has_total_time))
        return std::nullopt;
    // A metric over the makespan and violated preferences needs no numeric fluents (PDDL 2.1, PDDL 3).
    return has_total_time ? formalism::RequirementKind::DurativeActions : formalism::RequirementKind::Preferences;
}

formalism::MetricView AstBuilder::parse_metric(const ast::Metric& node)
{
    // A metric uses numeric fluents even if it is a constant, such as (:metric minimize 5); (reward) is :rewards', and a
    // metric over violated preferences alone (PDDL 3) is :preferences'.
    const auto* function = boost::get<ast::FunctionExpressionFunction>(&node.expression);
    if (m_parse_context.active_rewards && function && key(function->term.function.text) == "reward")
        checks().mark_requirement_used(formalism::RequirementKind::Rewards);
    else if (const auto implicit = implicit_metric_requirement(node.expression))
        checks().mark_requirement_used(*implicit);
    else
        checks().require_requirement(formalism::RequirementKind::NumericFluents, node);
    const auto optimization = key(node.optimization.text);
    if (optimization != "minimize" && optimization != "maximize")
        m_diagnostics.throw_at(node.optimization, InvalidMetricError(optimization));
    const auto optimization_direction = optimization == "minimize" ? formalism::OptimizationDirection::Minimize : formalism::OptimizationDirection::Maximize;
    const auto expression = parse_function_expression(node.expression);
    // A metric that reads the action costs: a metric of its own (PPDDL's reward, violated preferences, the makespan),
    // as a task of a domain the parser gave unit costs has, is not bound by :action-costs.
    if (m_parse_context.active_action_costs && reads_term(expression, "total-cost")
        && (optimization_direction != formalism::OptimizationDirection::Minimize
            || !is_action_costs_metric(expression, m_parse_context.active_requirements.contains(formalism::RequirementKind::DurativeActions))))
        m_diagnostics.throw_at(
            node,
            ygg::diagnostics::SemanticError("A metric reading (total-cost) under :action-costs does not minimize it or, with :durative-actions, a "
                                            "linear combination of (total-cost) and (total-time) with weights no less than 0"));
    auto data = formalism::checkout<formalism::Metric>(m_builder);
    data->optimization_direction = optimization_direction;
    urd::assign(data->expression, expression);
    return repo().insert(*data, m_builder).first;
}

formalism::FunctionSkeletonView AstBuilder::total_cost_function() { return number_function("total-cost"); }

formalism::FunctionSkeletonView AstBuilder::number_function(const std::string& name)
{
    if (auto it = m_domain_context.functions.find(name); it != m_domain_context.functions.end())
        return it->second;
    auto data = formalism::checkout<formalism::FunctionSkeleton>(m_builder);
    data->name = urd::flat_string(name);
    data->type = m_domain_context.number_type.index();
    auto view = repo().insert(*data, m_builder).first;
    m_domain_context.functions.emplace(name, view);
    return view;
}

formalism::FunctionTermView AstBuilder::total_cost_term()
{
    const auto function = total_cost_function();
    auto data = formalism::checkout<formalism::FunctionTerm>(m_builder);
    data->function = function.index();
    return repo().insert(*data, m_builder).first;
}

namespace
{
bool writes_total_cost(formalism::EntityView<formalism::Effect<formalism::NumericTag>> effect) { return effect.function().function().name() == "total-cost"; }

/// Whether a numeric effect on total-cost occurs in node.
template<typename T>
bool writes_total_cost(formalism::EntityView<T> node)
{
    auto found = false;
    urd::for_each_child<T>(node, [&](auto child) { found = found || writes_total_cost(child); });
    return found;
}
}  // namespace

formalism::ActionView AstBuilder::add_unit_cost(formalism::ActionView view)
{
    if (writes_total_cost(view))
        return view;

    auto number_data = formalism::checkout<formalism::FunctionExpression<formalism::NumberTag>>(m_builder);
    number_data->value = 1.0;
    const auto one = repo().insert(*number_data, m_builder).first;
    const auto total_cost = total_cost_term();
    auto numeric_data = formalism::checkout<formalism::Effect<formalism::NumericTag>>(m_builder);
    numeric_data->operation = formalism::NumericEffectOperator::Increase;
    numeric_data->function = total_cost.index();
    numeric_data->expression = one.index();
    const auto increase = repo().insert(*numeric_data, m_builder).first;
    auto combined = formalism::EffectView(increase);
    if (const auto effect = view.effect())
    {
        auto and_data = formalism::checkout<formalism::Effect<formalism::AndTag>>(m_builder);
        urd::append(and_data->effects, effect.value());
        and_data->effects.emplace_back(increase.index());
        combined = repo().insert(*and_data, m_builder).first;
    }

    auto data = formalism::checkout<formalism::Action>(m_builder);
    data->name = view.name();
    data->original_name = data->name;
    data->parameters.reserve(view.parameters().size());
    for (auto parameter : view.parameters())
        data->parameters.emplace_back(parameter.index());
    data->original_arity = data->parameters.size();
    urd::assign(data->precondition, view.precondition());
    urd::assign(data->effect, combined);
    return repo().insert(*data, m_builder).first;
}

bool AstBuilder::has_total_cost_initial_value(const urd::Store<urd::sequence<formalism::InitialFunctionValueView>>& values)
{
    for (auto value : values)
    {
        const auto function = value.function();
        if (function.function().name() == "total-cost" && function.terms().empty())
            return true;
    }
    return false;
}

void AstBuilder::complete_action_costs(const ast::Task& task,
                                       urd::Store<urd::sequence<formalism::InitialFunctionValueView>>& initial_function_values,
                                       std::optional<formalism::MetricView>& metric)
{
    if (!m_parse_context.active_action_costs)
        return;

    const auto missing_metric = !metric;
    const auto missing_initial_value = !has_total_cost_initial_value(initial_function_values);
    if (m_options.strict && !m_options.add_action_costs)
    {
        if (missing_metric)
            m_diagnostics.throw_at(task, ygg::diagnostics::SemanticError("Missing total-cost metric for :action-costs"));
        if (missing_initial_value)
            m_diagnostics.throw_at(task, ygg::diagnostics::SemanticError("Missing initial value for total-cost for :action-costs"));
        return;
    }

    if (missing_metric || missing_initial_value)
        checks().mark_requirement_used(formalism::RequirementKind::ActionCosts);
    if (missing_metric)
    {
        const auto total_cost = total_cost_term();
        auto data = formalism::checkout<formalism::Metric>(m_builder);
        data->optimization_direction = formalism::OptimizationDirection::Minimize;
        data->expression = total_cost.index();
        metric = repo().insert(*data, m_builder).first;
    }
    if (missing_initial_value)
    {
        auto number_data = formalism::checkout<formalism::FunctionExpression<formalism::NumberTag>>(m_builder);
        number_data->value = 0.0;
        const auto zero = repo().insert(*number_data, m_builder).first.index();
        const auto function = total_cost_term();
        auto data = formalism::checkout<formalism::InitialFunctionValue>(m_builder);
        data->function = function.index();
        data->value = zero;
        initial_function_values.push_back(repo().insert(*data, m_builder).first);
    }
}

}  // namespace loki::semantic
