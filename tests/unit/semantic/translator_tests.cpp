// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#include "../benchmark_utils.hpp"
#include "../formalism_utils.hpp"
#include "semantic/translator/copy_translator.hpp"

#include <algorithm>
#include <fmt/format.h>
#include <gtest/gtest.h>
#include <initializer_list>
#include <loki/formalism/conditions.hpp>
#include <loki/formalism/constraints.hpp>
#include <loki/formalism/function_expressions.hpp>
#include <loki/formalism/preferences.hpp>
#include <loki/formalism/repository.hpp>
#include <loki/semantic/errors.hpp>
#include <loki/semantic/options.hpp>
#include <loki/semantic/parser.hpp>
#include <loki/semantic/translator.hpp>
#include <memory>
#include <optional>
#include <string>
#include <string_view>
#include <type_traits>
#include <urd/repr/maps/unordered_flat_map.hpp>
#include <urd/repr/sequences/sequence.hpp>
#include <urd/repr/values/std_set.hpp>
#include <urd/repr/values/unordered_flat_set.hpp>
#include <urd/store.hpp>
#include <utility>
#include <yggdrasil/formatting/cista_formatters.hpp>

namespace loki::tests
{
namespace
{

std::optional<std::string> conjunct_variable(formalism::ConditionView condition, std::string_view predicate_name, std::size_t term_index)
{
    if (!std::holds_alternative<formalism::EntityView<formalism::Condition<formalism::AndTag>>>(condition))
        return std::nullopt;

    for (auto child : std::get<formalism::EntityView<formalism::Condition<formalism::AndTag>>>(condition).conditions())
    {
        auto result = std::optional<std::string> {};
        std::visit(
            [&](const auto& node)
            {
                using Node = std::decay_t<decltype(node)>;
                if constexpr (std::is_same_v<Node, formalism::EntityView<formalism::Condition<formalism::LiteralTag>>>)
                {
                    const auto atom = node.literal().atom();
                    if (atom.predicate().name() == predicate_name && atom.terms().size() > term_index)
                        result = variable_term_name(atom.terms()[term_index]);
                }
            },
            child);
        if (result)
            return result;
    }
    return std::nullopt;
}

template<typename T, typename Initialize>
formalism::EntityView<T> intern(formalism::Repository& repository, formalism::Builder& builder, Initialize&& initialize)
{
    auto data = formalism::checkout<T>(builder);
    std::forward<Initialize>(initialize)(*data);
    return repository.insert(*data, builder).first;
}

formalism::FunctionExpressionView number_expression(formalism::Repository& repository, formalism::Builder& builder, double value)
{
    return intern<formalism::FunctionExpression<formalism::NumberTag>>(repository, builder, [&](auto& data) { data.value = value; });
}

formalism::FunctionExpressionView binary_expression(formalism::Repository& repository,
                                                    formalism::Builder& builder,
                                                    formalism::BinaryArithmeticOperator op,
                                                    formalism::FunctionExpressionView left,
                                                    formalism::FunctionExpressionView right)
{
    return intern<formalism::FunctionExpression<formalism::BinaryTag>>(repository,
                                                                       builder,
                                                                       [&](auto& data)
                                                                       {
                                                                           data.operation = op;
                                                                           urd::assign(data.left, left);
                                                                           urd::assign(data.right, right);
                                                                       });
}

formalism::FunctionExpressionView multi_expression(formalism::Repository& repository,
                                                   formalism::Builder& builder,
                                                   formalism::MultiArithmeticOperator op,
                                                   std::initializer_list<formalism::FunctionExpressionView> expressions)
{
    return intern<formalism::FunctionExpression<formalism::MultiTag>>(repository,
                                                                      builder,
                                                                      [&](auto& data)
                                                                      {
                                                                          data.operation = op;
                                                                          for (const auto expression : expressions)
                                                                              urd::append(data.args, expression);
                                                                      });
}

bool contains_binary_add_or_multiply(formalism::FunctionExpressionView expression)
{
    return std::visit(
        [](const auto& node) -> bool
        {
            using Node = std::decay_t<decltype(node)>;
            if constexpr (std::is_same_v<Node, formalism::EntityView<formalism::FunctionExpression<formalism::UnaryTag>>>)
            {
                return contains_binary_add_or_multiply(node.expression());
            }
            else if constexpr (std::is_same_v<Node, formalism::EntityView<formalism::FunctionExpression<formalism::BinaryTag>>>)
            {
                if (node.operation() == formalism::BinaryArithmeticOperator::Add || node.operation() == formalism::BinaryArithmeticOperator::Mul)
                    return true;
                return contains_binary_add_or_multiply(node.left()) || contains_binary_add_or_multiply(node.right());
            }
            else if constexpr (std::is_same_v<Node, formalism::EntityView<formalism::FunctionExpression<formalism::MultiTag>>>)
            {
                for (const auto child : node.args())
                    if (contains_binary_add_or_multiply(child))
                        return true;
            }
            return false;
        },
        expression);
}

/// Appends the variables the binders of a constraint (its universals and existentials) bind, in preorder.
void collect_constraint_binders(formalism::ConstraintView constraint, urd::Store<urd::sequence<std::string>>& out)
{
    std::visit(
        [&](const auto& node)
        {
            using Node = std::decay_t<decltype(node)>;
            if constexpr (std::is_same_v<Node, formalism::EntityView<formalism::Constraint<formalism::ExistsTag>>>
                          || std::is_same_v<Node, formalism::EntityView<formalism::Constraint<formalism::ForallTag>>>)
            {
                for (const auto parameter : node.parameters())
                    out.emplace_back(parameter.variable().name());
                collect_constraint_binders(node.constraint(), out);
            }
            else if constexpr (std::is_same_v<Node, formalism::EntityView<formalism::Constraint<formalism::AndTag>>>
                               || std::is_same_v<Node, formalism::EntityView<formalism::Constraint<formalism::OrTag>>>
                               || std::is_same_v<Node, formalism::EntityView<formalism::Constraint<formalism::ModalTag>>>)
            {
                for (const auto child : node.constraints())
                    collect_constraint_binders(child, out);
            }
            else if constexpr (std::is_same_v<Node, formalism::EntityView<formalism::Constraint<formalism::NotTag>>>
                               || std::is_same_v<Node, formalism::EntityView<formalism::Constraint<formalism::PreferenceTag>>>)
                collect_constraint_binders(node.constraint(), out);
        },
        constraint);
}

/// Appends the variables the universals of a condition that quantify a preference bind, in preorder.
void collect_preference_binders(formalism::ConditionView condition, urd::Store<urd::sequence<std::string>>& out)
{
    std::visit(
        [&](const auto& node)
        {
            using Node = std::decay_t<decltype(node)>;
            if constexpr (std::is_same_v<Node, formalism::EntityView<formalism::Condition<formalism::ForallTag>>>)
            {
                if (formalism::contains_preference(node.condition()))
                    for (const auto parameter : node.parameters())
                        out.emplace_back(parameter.variable().name());
                collect_preference_binders(node.condition(), out);
            }
            else if constexpr (std::is_same_v<Node, formalism::EntityView<formalism::Condition<formalism::AndTag>>>)
            {
                for (const auto child : node.conditions())
                    collect_preference_binders(child, out);
            }
        },
        condition);
}

}  // namespace

TEST(LokiSemanticTranslator, RenamesQuantifiedVariablesDeterministically)
{
    semantic::Parser parser(fixture_path("rename_exists"));

    const auto translation = semantic::translate(parser.domain());
    const auto translated_domain = translation.translated_domain();
    ASSERT_EQ(translated_domain.actions().size(), 1);
    const auto action = translated_domain.actions()[0];
    ASSERT_EQ(action.parameters().size(), 2);
    EXPECT_EQ(std::string(action.parameters()[0].variable().name()), "?x");
    EXPECT_EQ(std::string(action.parameters()[1].variable().name()), "?x_0");
    ASSERT_TRUE(action.precondition().has_value());
    EXPECT_FALSE(contains_exists(action.precondition().value()));
}

TEST(LokiSemanticTranslator, SeparatesSiblingExistentialsOverSameVariable)
{
    semantic::Parser parser(fixture_path("sibling_exists"));
    const auto translation = semantic::translate(parser.domain());
    const auto action = translation.translated_domain().actions()[0];

    // Both existentials are lifted; the sibling scopes must stay independent bindings.
    ASSERT_EQ(action.parameters().size(), 2);
    const auto first = std::string(action.parameters()[0].variable().name());
    const auto second = std::string(action.parameters()[1].variable().name());
    EXPECT_NE(first, second);

    // Each conjunct must reference its own hoisted variable.
    ASSERT_TRUE(action.precondition().has_value());
    const auto first_reference = conjunct_variable(action.precondition().value(), "a", 0);
    const auto second_reference = conjunct_variable(action.precondition().value(), "b", 0);
    ASSERT_TRUE(first_reference.has_value());
    ASSERT_TRUE(second_reference.has_value());
    EXPECT_EQ(first_reference.value(), first);
    EXPECT_EQ(second_reference.value(), second);
}

TEST(LokiSemanticTranslator, LiftedParameterAvoidsFreeVariablesWhenRenaming)
{
    // The second sibling collides on ?p; its fresh name must avoid the action parameter ?p_0,
    // which occurs free in the sibling body.
    semantic::Parser parser(fixture_path("lift_capture"));
    const auto translation = semantic::translate(parser.domain());
    const auto action = translation.translated_domain().actions()[0];

    ASSERT_EQ(action.parameters().size(), 3);
    auto names = urd::Store<urd::sequence<std::string>> {};
    for (auto parameter : action.parameters())
        names.emplace_back(parameter.variable().name());
    // All parameters distinct, and the renamed binder did not capture the free ?p_0.
    EXPECT_EQ(names.size(), std::size_t { 3 });
    std::sort(names.begin(), names.end());
    EXPECT_EQ(std::unique(names.begin(), names.end()), names.end());
    ASSERT_TRUE(action.precondition().has_value());
    const auto free_reference = conjunct_variable(action.precondition().value(), "b", 1);
    ASSERT_TRUE(free_reference.has_value());
    EXPECT_EQ(free_reference.value(), "?p_0");
}

TEST(LokiSemanticTranslator, RenamesBeforeNegationNormalFormOnlyOnce)
{
    semantic::Parser parser(fixture_path("rename_once"));

    const auto translation = semantic::translate(parser.domain());
    const auto translated_domain = translation.translated_domain();
    ASSERT_EQ(translated_domain.axioms().size(), 1);
    const auto axiom = translated_domain.axioms()[0];
    ASSERT_EQ(axiom.parameters().size(), 1);
    EXPECT_EQ(std::string(axiom.parameters()[0].variable().name()), "?x_0");

    ASSERT_EQ(translated_domain.actions().size(), 1);
    const auto action = translated_domain.actions()[0];
    ASSERT_EQ(action.parameters().size(), 1);
    EXPECT_EQ(std::string(action.parameters()[0].variable().name()), "?x");
}

TEST(LokiSemanticTranslator, LowersNegatedExistsWithoutNegatingInnerCondition)
{
    semantic::Parser parser(fixture_path("negated_exists"));

    const auto translation = semantic::translate(parser.domain());
    const auto translated_domain = translation.translated_domain();
    ASSERT_EQ(translated_domain.axioms().size(), 1);
    const auto axiom = translated_domain.axioms()[0];
    EXPECT_TRUE(condition_mentions_predicate(axiom.condition(), "p"));
    EXPECT_TRUE(condition_mentions_predicate(axiom.condition(), "object"));
    ASSERT_EQ(translated_domain.actions().size(), 1);
    const auto action = translated_domain.actions()[0];
    ASSERT_TRUE(action.precondition().has_value());
    EXPECT_FALSE(contains_exists(action.precondition().value()));
}

TEST(LokiSemanticTranslator, GeneratesFreshAxiomsForIdenticalUniversalConditions)
{
    semantic::Parser parser(fixture_path("universal_cache"));

    const auto translation = semantic::translate(parser.domain(), semantic::TranslatorOptions { .compile_typing = false });
    const auto translated_domain = translation.translated_domain();

    auto generated_predicates = std::size_t {};
    auto generated_parameter_types = urd::Store<urd::set<std::string>> {};
    for (auto predicate : translated_domain.predicates())
    {
        if (!std::string(predicate.name()).starts_with("loki-universal-"))
            continue;
        ++generated_predicates;
        ASSERT_EQ(predicate.parameters().size(), std::size_t { 1 });
        const auto parameter = predicate.parameters().front();
        ASSERT_EQ(parameter.types().size(), std::size_t { 1 });
        generated_parameter_types.insert(std::string(parameter.types().front().name()));
    }

    EXPECT_EQ(generated_predicates, 2);
    EXPECT_EQ(generated_parameter_types.size(), std::size_t { 2 });
    EXPECT_TRUE(generated_parameter_types.contains("left"));
    EXPECT_TRUE(generated_parameter_types.contains("right"));
    EXPECT_EQ(translated_domain.axioms().size(), 2);
    ASSERT_EQ(translated_domain.actions().size(), 2);
    for (auto action : translated_domain.actions())
    {
        ASSERT_TRUE(action.precondition().has_value());
        EXPECT_FALSE(contains_forall(action.precondition().value()));
    }
}

TEST(LokiSemanticTranslator, MovesExistentialPreconditionVariablesToActionParameters)
{
    semantic::Parser parser(fixture_path("exists_precondition"));

    const auto translation = semantic::translate(parser.domain());
    const auto translated_domain = translation.translated_domain();
    ASSERT_EQ(translated_domain.actions().size(), 1);
    const auto action = translated_domain.actions()[0];
    EXPECT_EQ(action.arity(), 2);
    EXPECT_EQ(action.original_arity(), 1);
    EXPECT_EQ(action.parameters().size(), 2);
    ASSERT_TRUE(action.precondition().has_value());
    EXPECT_FALSE(contains_exists(action.precondition().value()));
}

TEST(LokiSemanticTranslator, CompilesTypingWhenEnabled)
{
    semantic::Parser parser(fixture_path("compile_typing"));

    const auto options = semantic::TranslatorOptions { .compile_typing = true };
    const auto translation = semantic::translate(parser.domain(), options);
    const auto translated_domain = translation.translated_domain();

    EXPECT_TRUE(has_predicate_named(translated_domain, "thing"));
    EXPECT_TRUE(has_predicate_named(translated_domain, "object"));
    EXPECT_FALSE(has_requirement_kind(translated_domain, formalism::RequirementKind::Typing));
    EXPECT_TRUE(translated_domain.types().empty());
    ASSERT_EQ(translated_domain.actions().size(), 1);
    const auto action = translated_domain.actions().front();
    ASSERT_EQ(action.parameters().size(), 1);
    EXPECT_TRUE(action.parameters().front().types().empty());
    ASSERT_TRUE(action.precondition().has_value());
    EXPECT_TRUE(condition_mentions_predicate(action.precondition().value(), "thing"));

    const auto task = parser.parse_task(fixture_path("compile_typing", "task.pddl"));
    const auto translated_task_result = semantic::translate(task, translation, options);
    const auto translated_task = translated_task_result.translated_task();
    EXPECT_GE(count_initial_literals_for_predicate(translated_task.initial_literals(), "thing"), 2);
    EXPECT_GE(count_initial_literals_for_predicate(translated_task.initial_literals(), "object"), 2);

    const auto thing_predicate = predicate_named(translated_domain, "thing");
    ASSERT_TRUE(thing_predicate.has_value());
    EXPECT_TRUE(initial_literals_use_predicate(translated_task.initial_literals(), "thing", thing_predicate.value()));
}

TEST(LokiSemanticTranslator, CompilesEitherTypesIntoUnionTypes)
{
    semantic::Parser parser(fixture_path("either_typing"));

    const auto options = semantic::TranslatorOptions { .compile_typing = true };
    const auto translation = semantic::translate(parser.domain(), options);
    const auto translated_domain = translation.translated_domain();

    // (either a b) and (either b a) share one union type predicate.
    EXPECT_TRUE(has_predicate_named(translated_domain, "either_a_b"));
    EXPECT_FALSE(has_predicate_named(translated_domain, "either_b_a"));
    ASSERT_EQ(translated_domain.actions().size(), 1);
    const auto precondition = translated_domain.actions().front().precondition();
    ASSERT_TRUE(precondition.has_value());
    EXPECT_TRUE(condition_mentions_predicate(precondition.value(), "either_a_b"));
    EXPECT_FALSE(condition_mentions_predicate(precondition.value(), "a"));
    EXPECT_FALSE(condition_mentions_predicate(precondition.value(), "b"));
    ASSERT_EQ(translated_domain.axioms().size(), 1);
    EXPECT_TRUE(condition_mentions_predicate(translated_domain.axioms().front().condition(), "either_a_b"));

    const auto task = parser.parse_task(fixture_path("either_typing", "task.pddl"));
    const auto translated_task_result = semantic::translate(task, translation, options);
    const auto translated_task = translated_task_result.translated_task();
    // oa - a, ob - b, oc - c and the constant k - c, with c a subtype of a; ou - u is in neither.
    EXPECT_EQ(count_initial_literals_for_predicate(translated_task.initial_literals(), "either_a_b"), 4);
}

TEST(LokiSemanticTranslator, UnionTypeNamesAvoidDeclaredTypes)
{
    const auto domain_source =
        std::string("(define (domain d) (:requirements :strips :typing) (:types a b either_a_b - object)"
                    " (:predicates (p ?x - (either a b))) (:action act :parameters (?x - (either a b)) :precondition (p ?x) :effect (not (p ?x))))");
    semantic::Parser parser(domain_source);
    const auto translation = semantic::translate(parser.domain(), semantic::TranslatorOptions { .compile_typing = true });
    const auto translated_domain = translation.translated_domain();
    EXPECT_TRUE(has_predicate_named(translated_domain, "either_a_b"));
    EXPECT_TRUE(has_predicate_named(translated_domain, "either_a_b_2"));
    const auto precondition = translated_domain.actions().front().precondition();
    ASSERT_TRUE(precondition.has_value());
    EXPECT_TRUE(condition_mentions_predicate(precondition.value(), "either_a_b_2"));
    EXPECT_FALSE(condition_mentions_predicate(precondition.value(), "either_a_b"));

    // The declared type either_a_b is unrelated to the union of a and b.
    const auto task = parser.parse_task(std::string("(define (problem q) (:domain d) (:objects oa - a ox - either_a_b) (:init) (:goal (p oa)))"));
    const auto task_translation = semantic::translate(task, translation, semantic::TranslatorOptions { .compile_typing = true });
    const auto literals = task_translation.translated_task().initial_literals();
    EXPECT_EQ(count_initial_literals_for_predicate(literals, "either_a_b_2"), 1);
    EXPECT_EQ(count_initial_literals_for_predicate(literals, "either_a_b"), 1);
}

TEST(LokiSemanticTranslator, DeclaresTypesInTask)
{
    for (const auto compile_typing : { false, true })
    {
        SCOPED_TRACE("compile_typing=" + std::to_string(compile_typing));
        semantic::Parser parser(fixture_path("either_typing"));
        const auto options = semantic::TranslatorOptions { .compile_typing = compile_typing };
        const auto domain_translation = semantic::translate(parser.domain(), options);

        // The task declares special and vip below the domain type u, and its goal uses (either special vip).
        const auto task = parser.parse_task(fixture_path("either_typing", "task-extension.pddl"));
        ASSERT_EQ(task.predicates().size(), 1);
        EXPECT_EQ(std::string(task.predicates().front().name()), "marked");
        const auto task_translation = semantic::translate(task, domain_translation, options);
        const auto translated_task = task_translation.translated_task();
        const auto literals = translated_task.initial_literals();

        EXPECT_EQ(count_initial_literals_for_predicate(literals, "special"), 1);
        EXPECT_EQ(count_initial_literals_for_predicate(literals, "u"), 3);
        EXPECT_EQ(count_initial_literals_for_predicate(literals, "either_special_vip"), 2);
        // oa - a, ob - b, oc - c and the constant k - c.
        EXPECT_EQ(count_initial_literals_for_predicate(literals, "either_a_b"), 4);

        // The printed translation reparses in strict mode and retranslates to the same text.
        const auto domain_text = fmt::format("{}", domain_translation.translated_domain());
        const auto task_text = fmt::format("{}", translated_task);
        auto reparsed = semantic::Parser(domain_text, semantic::ParserOptions { .strict = true });
        const auto reparsed_task = reparsed.parse_task(task_text);
        const auto retranslation = semantic::translate(reparsed.domain(), options);
        const auto task_retranslation = semantic::translate(reparsed_task, retranslation, options);
        EXPECT_EQ(fmt::format("{}", retranslation.translated_domain()), domain_text);
        EXPECT_EQ(fmt::format("{}", task_retranslation.translated_task()), task_text);
    }
}

TEST(LokiSemanticTranslator, ConstantMetricUsesNumericFluents)
{
    const auto strict = semantic::ParserOptions { .strict = true, .add_action_costs = false };
    auto parser = semantic::Parser(std::string("(define (domain d) (:requirements :strips) (:predicates (p)) (:action a :parameters () :effect (p)))"), strict);
    const auto task =
        parser.parse_task(std::string("(define (problem q) (:domain d) (:requirements :numeric-fluents) (:init) (:goal (p)) (:metric minimize 5))"));

    // The translated task declares :numeric-fluents for its metric, so it reparses in strict mode.
    const auto domain_translation = semantic::translate(parser.domain());
    const auto task_translation = semantic::translate(task, domain_translation);
    const auto task_text = fmt::format("{}", task_translation.translated_task());
    EXPECT_TRUE(has_requirement_kind(task_translation.translated_task().requirements(), formalism::RequirementKind::NumericFluents));
    auto reparsed = semantic::Parser(fmt::format("{}", domain_translation.translated_domain()), strict);
    EXPECT_NO_THROW(static_cast<void>(reparsed.parse_task(task_text)));
}

TEST(LokiSemanticTranslator, TaskRequirementsProvideTheMakespan)
{
    const auto strict = semantic::ParserOptions { .strict = true, .add_action_costs = false };
    const auto domain = std::string("(define (domain d) (:requirements :strips) (:predicates (p)) (:action a :parameters () :effect (p)))");
    const auto check = [&](const std::string& sections, formalism::RequirementKind expected)
    {
        auto parser = semantic::Parser(domain, strict);
        const auto task = parser.parse_task("(define (problem q) (:domain d) " + sections + " (:goal (p)) (:metric minimize (total-time)))");
        const auto domain_translation = semantic::translate(parser.domain());
        const auto task_translation = semantic::translate(task, domain_translation);
        const auto translated = task_translation.translated_task();
        ASSERT_EQ(translated.requirements().size(), 1);
        EXPECT_TRUE(has_requirement_kind(translated.requirements(), expected));
        auto reparsed = semantic::Parser(fmt::format("{}", domain_translation.translated_domain()), strict);
        EXPECT_NO_THROW(static_cast<void>(reparsed.parse_task(fmt::format("{}", translated))));
    };
    check("(:requirements :timed-initial-literals) (:init (at 4 (p)))", formalism::RequirementKind::TimedInitialLiterals);
    check("(:requirements :durative-actions) (:init)", formalism::RequirementKind::DurativeActions);
}

TEST(LokiSemanticTranslator, TaskCannotChangeDomainTypes)
{
    semantic::Parser parser(fixture_path("either_typing"));
    const auto task = [](const std::string& sections)
    { return "(define (problem q) (:domain either-typing) " + sections + " (:objects o - u) (:init) (:goal (r o)))"; };

    // Redeclaring a domain type is a duplicate.
    EXPECT_THROW(parser.parse_task(task("(:types special - object u - special)")), semantic::DuplicateTypeError);
    // A union over domain types would have to become a base of them.
    EXPECT_THROW(parser.parse_task(task("(:predicates (s ?x - (either a u)))")), ygg::diagnostics::SemanticError);
}

TEST(LokiSemanticTranslator, ComposesMappingsAfterRecoveringObjectTypeMetadata)
{
    auto original = formalism::Repository();
    auto previous = semantic::detail::TranslationStorage();
    auto target = semantic::detail::TranslationStorage();
    auto builder = formalism::Builder {};
    const auto original_base = intern<formalism::Type>(original, builder, [](auto& data) { data.name = "parent"; });
    const auto original_type = intern<formalism::Type>(original,
                                                       builder,
                                                       [&](auto& data)
                                                       {
                                                           data.name = "child";
                                                           data.bases.push_back(original_base.index());
                                                       });
    const auto middle_base = intern<formalism::Type>(previous.repository, builder, [](auto& data) { data.name = "parent"; });
    const auto middle_type = intern<formalism::Type>(previous.repository,
                                                     builder,
                                                     [&](auto& data)
                                                     {
                                                         data.name = "child";
                                                         data.bases.push_back(middle_base.index());
                                                     });
    const auto final_base = intern<formalism::Type>(target.repository, builder, [](auto& data) { data.name = "parent"; });
    const auto object = [&](formalism::Repository& repository, const char* name)
    { return intern<formalism::Object>(repository, builder, [&](auto& data) { data.name = name; }); };
    const auto original_object = object(original, "kept");
    const auto middle_object = object(previous.repository, "kept");
    const auto final_object = object(target.repository, "kept");
    const auto original_removed = object(original, "removed");
    const auto middle_removed = object(previous.repository, "removed");

    previous.maps.get<formalism::Type>().emplace(original_base, middle_base);
    previous.maps.get<formalism::Type>().emplace(original_type, middle_type);
    target.maps.get<formalism::Type>().emplace(middle_base, final_base);
    previous.maps.get<formalism::Object>().emplace(original_object, middle_object);
    previous.maps.get<formalism::Object>().emplace(original_removed, middle_removed);
    target.maps.get<formalism::Object>().emplace(middle_object, final_object);
    previous.object_type_views.emplace(middle_object, decltype(previous.object_type_views)::mapped_type { middle_type });
    previous.object_type_views.emplace(middle_removed, decltype(previous.object_type_views)::mapped_type { middle_base });

    // The child type exists only in metadata; its final mapping must be created before composition.
    semantic::detail::compose_storage_maps_from_previous(target, previous);

    ASSERT_EQ(target.maps.get<formalism::Object>().size(), 1);
    EXPECT_EQ(target.maps.get<formalism::Object>().at(original_object), final_object);
    EXPECT_FALSE(target.maps.get<formalism::Object>().contains(original_removed));
    EXPECT_FALSE(target.maps.get<formalism::Object>().contains(middle_object));
    ASSERT_EQ(target.maps.get<formalism::Type>().size(), 2);
    EXPECT_EQ(target.maps.get<formalism::Type>().at(original_base), final_base);
    const auto final_type = target.maps.get<formalism::Type>().at(original_type);
    EXPECT_EQ(final_type.context().layer(), target.repository.layer());
    EXPECT_EQ(std::string(final_type.name()), "child");
    ASSERT_EQ(final_type.bases().size(), 1);
    EXPECT_EQ(final_type.bases().front(), final_base);
    ASSERT_EQ(target.object_type_views.size(), 1);
    EXPECT_EQ(target.object_type_views.at(final_object), decltype(target.object_type_views)::mapped_type { final_type });
    EXPECT_EQ(previous.maps.get<formalism::Object>().at(original_object), middle_object);
    EXPECT_EQ(previous.maps.get<formalism::Type>().at(original_type), middle_type);
}

TEST(LokiSemanticTranslator, TranslationStorageRetainsParent)
{
    auto parent = std::make_shared<semantic::detail::TranslationStorage>();
    const auto lifetime = std::weak_ptr<const semantic::detail::TranslationStorage>(parent);
    auto builder = formalism::Builder {};
    const auto object = intern<formalism::Object>(parent->repository, builder, [](auto& data) { data.name = "inherited"; });
    auto child = std::make_shared<semantic::detail::TranslationStorage>(parent);

    parent.reset();
    ASSERT_FALSE(lifetime.expired());
    EXPECT_EQ(std::string(child->repository.view(object.index()).name()), "inherited");

    child.reset();
    EXPECT_TRUE(lifetime.expired());
}

TEST(LokiSemanticTranslator, ProblemTranslationRetainsDomainStorage)
{
    semantic::Parser parser(fixture_path("task_object_types"));
    const auto task = parser.parse_task(fixture_path("task_object_types", "task.pddl"));
    const auto translated_result = [&]
    {
        const auto domain_translation = semantic::translate(parser.domain());
        return semantic::translate(task, domain_translation);
    }();
    const auto translated = translated_result.translated_task();
    const auto domain = translated.domain();

    EXPECT_EQ(std::string(domain.name()), "task-object-types");
    ASSERT_EQ(domain.actions().size(), 1);
    EXPECT_EQ(std::string(domain.actions().front().name()), "mark-ready");
    EXPECT_TRUE(has_initial_unary_literal(translated.initial_literals(), "bread-portion", "bread1"));
    EXPECT_TRUE(has_initial_unary_literal(translated.initial_literals(), "content-portion", "content1"));
}

TEST(LokiSemanticTranslator, PreservesTaskObjectTypesAfterDomainCanonicalization)
{
    semantic::Parser parser(fixture_path("task_object_types"));
    const auto domain_translation = semantic::translate(parser.domain());
    const auto translated_result = semantic::translate(parser.parse_task(fixture_path("task_object_types", "task.pddl")), domain_translation);
    const auto translated = translated_result.translated_task();

    EXPECT_TRUE(has_initial_unary_literal(translated.initial_literals(), "bread-portion", "bread1"));
    EXPECT_TRUE(has_initial_unary_literal(translated.initial_literals(), "content-portion", "content1"));
    EXPECT_TRUE(has_initial_unary_literal(translated.initial_literals(), "place", "table1"));
    EXPECT_FALSE(has_initial_unary_literal(translated.initial_literals(), "place", "bread1"));
}

TEST(LokiSemanticTranslator, AddsEqualityPredicateWhenAdlDomainUsesEquality)
{
    semantic::Parser parser(fixture_path("adl_equality"));
    const auto options = semantic::TranslatorOptions { .materialize_equality = true };
    const auto translation = semantic::translate(parser.domain(), options);
    EXPECT_TRUE(has_equality_predicate(translation.translated_domain()));

    const auto translated_result = semantic::translate(parser.parse_task(fixture_path("adl_equality", "task.pddl")), translation, options);
    const auto translated = translated_result.translated_task();
    EXPECT_TRUE(has_equality_predicate(translated.domain()));
    EXPECT_EQ(count_equality_literals(translated.initial_literals()), count_unique_object_names(translation.translated_domain(), translated));
}

TEST(LokiSemanticTranslator, InitializesEqualityForConstantsAndTaskObjects)
{
    semantic::Parser parser(fixture_path("equality_constants"));

    const auto options = semantic::TranslatorOptions { .materialize_equality = true };
    const auto translation = semantic::translate(parser.domain(), options);
    EXPECT_TRUE(has_equality_predicate(translation.translated_domain()));

    const auto task = parser.parse_task(fixture_path("equality_constants", "task.pddl"));
    const auto translated_result = semantic::translate(task, translation, options);
    const auto translated = translated_result.translated_task();

    EXPECT_TRUE(has_equality_predicate(translated.domain()));
    EXPECT_EQ(count_equality_literals(translated.initial_literals()), count_unique_object_names(translation.translated_domain(), translated));
    EXPECT_TRUE(translated.domain().context().contains(translation.translated_domain()));
}

TEST(LokiSemanticTranslator, SkipsEqualityInitializationWhenDisabled)
{
    semantic::Parser parser(fixture_path("equality_negated"));

    auto options = semantic::TranslatorOptions {};
    options.materialize_equality = false;
    const auto translation = semantic::translate(parser.domain(), options);
    EXPECT_FALSE(has_equality_predicate(translation.translated_domain()));

    const auto translated_result = semantic::translate(parser.parse_task(fixture_path("equality_negated", "task.pddl")), translation, options);
    const auto translated = translated_result.translated_task();
    EXPECT_FALSE(has_equality_predicate(translated.domain()));
    EXPECT_EQ(count_equality_literals(translated.initial_literals()), 0);
}

TEST(LokiSemanticTranslator, RejectsTaskFromDifferentDomainTranslationRepository)
{
    auto first_parser = semantic::Parser(fixture_path("nnf"));
    auto second_parser = semantic::Parser(fixture_path("repo_mismatch"));

    const auto first_translation = semantic::translate(first_parser.domain());
    const auto second_task = second_parser.parse_task(fixture_path("repo_mismatch", "task.pddl"));

    try
    {
        static_cast<void>(semantic::translate(second_task, first_translation));
        FAIL() << "Expected mismatched domain diagnostic";
    }
    catch (const semantic::MismatchedDomainError& error)
    {
        const auto message = std::string(error.what());
        EXPECT_NE(message.find("nnf"), std::string::npos);
        EXPECT_NE(message.find("second-translation-domain"), std::string::npos);
    }
}

TEST(LokiSemanticTranslator, TaskEqualityRequiresTranslatedDomainEqualityPredicate)
{
    semantic::Parser parser(fixture_path("task_only_equality"));
    const auto options = semantic::TranslatorOptions { .materialize_equality = true };
    const auto translation = semantic::translate(parser.domain(), options);
    ASSERT_FALSE(has_equality_predicate(translation.translated_domain()));

    const auto task = parser.parse_task(fixture_path("task_only_equality", "task.pddl"));
    EXPECT_THROW(static_cast<void>(semantic::translate(task, translation, options)), semantic::InvalidEqualityError);
}

TEST(LokiSemanticTranslator, RenamesTaskGoalVariablesBeforeGoalSimplificationOnlyOnce)
{
    semantic::Parser parser(fixture_path("task_rename_once"));
    const auto domain_translation = semantic::translate(parser.domain());
    const auto translated_result = semantic::translate(parser.parse_task(fixture_path("task_rename_once", "task.pddl")), domain_translation);
    const auto translated = translated_result.translated_task();
    ASSERT_EQ(translated.axioms().size(), 1);
    const auto axiom = translated.axioms().front();
    ASSERT_EQ(axiom.parameters().size(), 1);
    EXPECT_EQ(std::string(axiom.parameters().front().variable().name()), "?x");
}

TEST(LokiSemanticTranslator, UniquifiesConstraintVariablesByDefault)
{
    const auto domain_source = std::string(R"(
(define (domain uniquify)
  (:requirements :strips :typing :preferences :constraints :universal-preconditions)
  (:types block)
  (:predicates (p ?x - block) (q ?x - block))
  (:action a
    :parameters ()
    :precondition (and (forall (?y - block) (preference p1 (p ?y))) (forall (?y - block) (preference p2 (q ?y))))
    :effect (and))
  (:constraints (and (forall (?x - block) (sometime (p ?x))) (forall (?x - block) (always (q ?x))))))
)");
    const auto task_source = std::string(R"(
(define (problem uniquify-task)
  (:domain uniquify)
  (:objects b - block)
  (:init)
  (:goal (and))
  (:constraints (forall (?x - block) (at end (p ?x)))))
)");
    const auto binders = [](const auto& translated_domain, const auto& translated_task)
    {
        auto names = urd::Store<urd::sequence<std::string>>();
        collect_constraint_binders(translated_domain.constraints().value(), names);
        collect_constraint_binders(translated_task.constraints().value(), names);
        collect_preference_binders(translated_domain.actions().front().precondition().value(), names);
        return names;
    };
    auto parser = semantic::Parser(domain_source);

    // Without uniquifying, sibling binders share their variables.
    auto sharing = semantic::TranslatorOptions {};
    sharing.uniquify_constraint_variables = false;
    const auto shared_domain = semantic::translate(parser.domain(), sharing);
    const auto shared_task = semantic::translate(parser.parse_task(task_source), shared_domain, sharing);
    EXPECT_EQ(binders(shared_domain.translated_domain(), shared_task.translated_task()),
              (urd::Store<urd::sequence<std::string>> { "?x", "?x", "?x", "?y", "?y" }));

    // Uniquified (the default): the domain's constraints one naming scope, the task's after them, each action's
    // preferences one.
    const auto options = semantic::TranslatorOptions {};
    ASSERT_TRUE(options.uniquify_constraint_variables);
    const auto unique_domain = semantic::translate(parser.domain(), options);
    const auto unique_task = semantic::translate(parser.parse_task(task_source), unique_domain, options);
    EXPECT_EQ(binders(unique_domain.translated_domain(), unique_task.translated_task()),
              (urd::Store<urd::sequence<std::string>> { "?x", "?x_0", "?x_1", "?y", "?y_0" }));

    // Idempotent: a second translation keeps the names.
    const auto again = semantic::translate(unique_domain.translated_domain(), options);
    auto names = urd::Store<urd::sequence<std::string>>();
    collect_constraint_binders(again.translated_domain().constraints().value(), names);
    collect_preference_binders(again.translated_domain().actions().front().precondition().value(), names);
    EXPECT_EQ(names, (urd::Store<urd::sequence<std::string>> { "?x", "?x_0", "?y", "?y_0" }));
}

TEST(LokiSemanticTranslator, NormalizesArithmeticExpressionsModuloAcu)
{
    auto repository = formalism::Repository();
    auto builder = formalism::Builder {};
    const auto zero = number_expression(repository, builder, 0.0);
    const auto one = number_expression(repository, builder, 1.0);
    const auto two = number_expression(repository, builder, 2.0);
    const auto three = number_expression(repository, builder, 3.0);

    const auto first = multi_expression(repository,
                                        builder,
                                        formalism::MultiArithmeticOperator::Add,
                                        { three, binary_expression(repository, builder, formalism::BinaryArithmeticOperator::Add, two, zero), two });
    const auto second = binary_expression(repository,
                                          builder,
                                          formalism::BinaryArithmeticOperator::Add,
                                          two,
                                          multi_expression(repository, builder, formalism::MultiArithmeticOperator::Add, { two, three, zero }));

    auto storage = std::make_shared<semantic::detail::TranslationStorage>();
    auto translator = semantic::detail::CopyTranslator(storage, true, semantic::TranslationPhase::NormalizeArithmeticExpressions);
    const auto normalized_first = translator.copy(first);
    const auto normalized_second = translator.copy(second);

    const auto empty_sum = translator.copy(multi_expression(repository, builder, formalism::MultiArithmeticOperator::Add, {}));
    const auto unary_product = translator.copy(multi_expression(repository, builder, formalism::MultiArithmeticOperator::Mul, { three }));

    EXPECT_EQ(normalized_first, normalized_second);
    EXPECT_EQ(fmt::format("{}", normalized_first), "(+ 2 2 3)");
    EXPECT_EQ(fmt::format("{}", empty_sum), "0");
    EXPECT_EQ(unary_product, translator.copy(three));
    EXPECT_FALSE(contains_binary_add_or_multiply(normalized_first));

    const auto collapsed_product =
        translator.copy(multi_expression(repository,
                                         builder,
                                         formalism::MultiArithmeticOperator::Mul,
                                         { one, binary_expression(repository, builder, formalism::BinaryArithmeticOperator::Mul, three, one) }));
    EXPECT_EQ(fmt::format("{}", collapsed_product), "3");

    const auto zero_product = translator.copy(binary_expression(repository, builder, formalism::BinaryArithmeticOperator::Mul, zero, three));
    EXPECT_EQ(fmt::format("{}", zero_product), "(* 0 3)");

    const auto product_exposed_by_sum = translator.copy(
        binary_expression(repository,
                          builder,
                          formalism::BinaryArithmeticOperator::Mul,
                          multi_expression(repository,
                                           builder,
                                           formalism::MultiArithmeticOperator::Add,
                                           { zero, binary_expression(repository, builder, formalism::BinaryArithmeticOperator::Mul, two, three) }),
                          two));
    EXPECT_EQ(fmt::format("{}", product_exposed_by_sum), "(* 2 2 3)");

    const auto subtraction = translator.copy(binary_expression(repository,
                                                               builder,
                                                               formalism::BinaryArithmeticOperator::Sub,
                                                               first,
                                                               binary_expression(repository, builder, formalism::BinaryArithmeticOperator::Mul, three, one)));
    EXPECT_EQ(fmt::format("{}", subtraction), "(- (+ 2 2 3) 3)");
    EXPECT_FALSE(contains_binary_add_or_multiply(subtraction));
}

TEST(LokiSemanticTranslator, FlattensDeepArithmeticBeforeMaterializing)
{
    constexpr auto operand_count = std::size_t { 256 };
    auto repository = formalism::Repository();
    auto builder = formalism::Builder {};
    const auto two = number_expression(repository, builder, 2.0);
    auto source = two;
    for (auto i = std::size_t { 1 }; i < operand_count; ++i)
        source = binary_expression(repository, builder, formalism::BinaryArithmeticOperator::Add, source, two);

    auto storage = std::make_shared<semantic::detail::TranslationStorage>();
    auto translator = semantic::detail::CopyTranslator(storage, true, semantic::TranslationPhase::NormalizeArithmeticExpressions);
    const auto normalized = translator.copy(source);

    ASSERT_TRUE(std::holds_alternative<formalism::EntityView<formalism::FunctionExpression<formalism::MultiTag>>>(normalized));
    const auto multi = std::get<formalism::EntityView<formalism::FunctionExpression<formalism::MultiTag>>>(normalized);
    EXPECT_EQ(multi.args().size(), operand_count);
    EXPECT_EQ(storage->repository.size<formalism::FunctionExpression<formalism::MultiTag>>(), 1);
}

TEST(LokiSemanticTranslator, AppliesArithmeticNormalizationAfterEffectNormalFormWhenEnabled)
{
    const auto domain_source = std::string(R"(
(define (domain arithmetic-normalization)
  (:requirements :strips :numeric-fluents)
  (:functions (f) (x) (y))
  (:action step
    :parameters ()
    :precondition (and)
    :effect (and
      (increase (f) (+ 0 (y) (x)))
      (increase (f) (x)))))
)");
    const auto task_source = std::string(R"(
(define (problem arithmetic-normalization-task)
  (:domain arithmetic-normalization)
  (:requirements :strips :numeric-fluents)
  (:init (= (f) 0) (= (x) 1) (= (y) 2))
  (:goal (> (+ (y) (+ 0 (x)) (x)) 0))
  (:metric minimize (+ (y) (+ 0 (x)) (x))))
)");
    auto parser = semantic::Parser(domain_source, semantic::ParserOptions { .add_action_costs = false });

    const auto defaults = semantic::TranslatorOptions {};
    ASSERT_FALSE(defaults.normalize_arithmetic_expressions);
    const auto unnormalized_domain = semantic::translate(parser.domain(), defaults);
    const auto unnormalized_task = semantic::translate(parser.parse_task(task_source), unnormalized_domain, defaults);
    EXPECT_NE(fmt::format("{}", unnormalized_domain.translated_domain()).find("(+ (+ (x) (y) 0) (x))"), std::string::npos);
    ASSERT_TRUE(unnormalized_task.translated_task().metric().has_value());
    EXPECT_EQ(fmt::format("{}", unnormalized_task.translated_task().metric().value().expression()), "(+ (+ (x) 0) (x) (y))");

    auto options = semantic::TranslatorOptions {};
    options.normalize_arithmetic_expressions = true;
    const auto normalized_domain = semantic::translate(parser.domain(), options);
    const auto normalized_task = semantic::translate(parser.parse_task(task_source), normalized_domain, options);
    const auto normalized_domain_text = fmt::format("{}", normalized_domain.translated_domain());
    EXPECT_NE(normalized_domain_text.find("(increase (f) (+ (x) (x) (y)))"), std::string::npos);
    ASSERT_TRUE(normalized_task.translated_task().goal().has_value());
    EXPECT_EQ(fmt::format("{}", normalized_task.translated_task().goal().value()), "(> (+ (x) (x) (y)) 0)");
    ASSERT_TRUE(normalized_task.translated_task().metric().has_value());
    EXPECT_EQ(fmt::format("{}", normalized_task.translated_task().metric().value().expression()), "(+ (x) (x) (y))");

    const auto normalized_again = semantic::translate(normalized_domain.translated_domain(), options);
    EXPECT_EQ(fmt::format("{}", normalized_again.translated_domain()), normalized_domain_text);
}

TEST(LokiCanonicalization, SortsSemanticFreeListsLexicographicallyBeforeInterning)
{
    auto repository = formalism::Repository();
    auto builder = formalism::Builder {};
    const auto make_predicate = [&](const char* name)
    { return intern<formalism::Predicate>(repository, builder, [&](auto& data) { data.name = urd::flat_string(name); }); };
    const auto p_predicate = make_predicate("p");
    const auto q_predicate = make_predicate("q");
    const auto p = p_predicate.index();
    const auto q = q_predicate.index();
    const auto make_atom = [&](auto predicate)
    { return intern<formalism::Atom>(repository, builder, [&](auto& data) { data.predicate = predicate; }).index(); };
    const auto p_atom = make_atom(p);
    const auto q_atom = make_atom(q);
    const auto make_literal = [&](auto atom)
    {
        return intern<formalism::Literal>(repository,
                                          builder,
                                          [&](auto& data)
                                          {
                                              data.atom = atom;
                                              data.polarity = true;
                                          })
            .index();
    };
    const auto p_literal = make_literal(p_atom);
    const auto q_literal = make_literal(q_atom);
    const auto make_condition = [&](auto literal)
    { return formalism::ConditionView(intern<formalism::Condition<formalism::LiteralTag>>(repository, builder, [&](auto& data) { data.literal = literal; })); };
    const auto p_condition_view = make_condition(p_literal);
    const auto q_condition_view = make_condition(q_literal);
    const auto p_condition = urd::detail::as_member<formalism::ConditionVariant>(p_condition_view);
    const auto q_condition = urd::detail::as_member<formalism::ConditionVariant>(q_condition_view);

    const auto first = intern<formalism::Condition<formalism::AndTag>>(repository,
                                                                       builder,
                                                                       [&](auto& data)
                                                                       {
                                                                           urd::append(data.conditions, q_condition_view);
                                                                           urd::append(data.conditions, p_condition_view);
                                                                       });

    const auto second = intern<formalism::Condition<formalism::AndTag>>(repository,
                                                                        builder,
                                                                        [&](auto& data)
                                                                        {
                                                                            urd::append(data.conditions, p_condition_view);
                                                                            urd::append(data.conditions, q_condition_view);
                                                                        });

    EXPECT_EQ(first, second);
    ASSERT_EQ(first.conditions().size(), 2);
    EXPECT_EQ(first.conditions()[0], p_condition_view);
    EXPECT_EQ(first.conditions()[1], q_condition_view);

    const auto first_domain = intern<formalism::Domain>(repository,
                                                        builder,
                                                        [&](auto& data)
                                                        {
                                                            data.name = urd::flat_string("d");
                                                            data.predicates.push_back(q);
                                                            data.predicates.push_back(p);
                                                        });

    const auto second_domain = intern<formalism::Domain>(repository,
                                                         builder,
                                                         [&](auto& data)
                                                         {
                                                             data.name = urd::flat_string("d");
                                                             data.predicates.push_back(p);
                                                             data.predicates.push_back(q);
                                                         });

    EXPECT_EQ(first_domain, second_domain);
    ASSERT_EQ(first_domain.predicates().size(), 2);
    EXPECT_EQ(first_domain.predicates()[0], p_predicate);
    EXPECT_EQ(first_domain.predicates()[1], q_predicate);
}

}  // namespace loki::tests
