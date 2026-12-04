// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#include "loki/formalism/function_expressions.hpp"
#include "loki/formalism/multi_function_expression_data.hpp"
#include "loki/formalism/multi_function_expression_view.hpp"
#include "loki/formalism/repository.hpp"

#include <concepts>
#include <gtest/gtest.h>
#include <utility>

using Index = urd::index<loki::formalism::FunctionExpression<loki::formalism::MultiTag>>;
using Data = urd::data<loki::formalism::FunctionExpression<loki::formalism::MultiTag>>;
using View = urd::index_view<loki::formalism::FunctionExpression<loki::formalism::MultiTag>, loki::formalism::Repository>;

static_assert(std::constructible_from<Index, ygg::uint_t>);
static_assert(std::totally_ordered<Index>);
static_assert(std::totally_ordered<Data>);
static_assert(std::totally_ordered<View>);
static_assert(std::same_as<View, loki::formalism::EntityView<loki::formalism::FunctionExpression<loki::formalism::MultiTag>>>);
static_assert(std::constructible_from<Data, loki::formalism::MultiArithmeticOperator, loki::formalism::FunctionExpressionList>);
static_assert(requires(Data& data) {
    data.index;
    data.operation;
    data.args;
    { data == data } -> std::same_as<bool>;
});
static_assert(requires(const View& view) {
    view.index();
    view.operation();
    view.args();
    { view == view } -> std::same_as<bool>;
    { view < view } -> std::same_as<bool>;
});

template<typename T, typename Initialize>
static loki::formalism::EntityView<T> intern(loki::formalism::Repository& repository, loki::formalism::Builder& builder, Initialize&& initialize)
{
    auto data = loki::formalism::checkout<T>(builder);
    std::forward<Initialize>(initialize)(*data);
    return repository.insert(*data, builder).first;
}

TEST(LokiTests, FunctionExpressionMultiAllowsAnyArity)
{
    auto repository = loki::formalism::Repository();
    auto data = Data {};
    const auto [expression, created] = repository.insert(data);
    EXPECT_TRUE(created);
    EXPECT_TRUE(expression.args().empty());
}

TEST(LokiTests, FunctionExpressionMultiBreaksEqualRenderTiesByIndex)
{
    auto repository = loki::formalism::Repository();
    auto builder = loki::formalism::Builder {};
    const auto wrap = [](auto node) { return loki::formalism::FunctionExpressionView(node); };
    const auto make_number = [&](double value)
    { return intern<loki::formalism::FunctionExpression<loki::formalism::NumberTag>>(repository, builder, [&](auto& data) { data.value = value; }); };
    const auto one = wrap(make_number(1.0));
    const auto two = wrap(make_number(2.0));
    const auto binary = wrap(intern<loki::formalism::FunctionExpression<loki::formalism::BinaryTag>>(repository,
                                                                                                     builder,
                                                                                                     [&](auto& data)
                                                                                                     {
                                                                                                         data.operation =
                                                                                                             loki::formalism::BinaryArithmeticOperator::Add;
                                                                                                         urd::assign(data.left, one);
                                                                                                         urd::assign(data.right, two);
                                                                                                     }));
    const auto multi = wrap(intern<loki::formalism::FunctionExpression<loki::formalism::MultiTag>>(repository,
                                                                                                   builder,
                                                                                                   [&](auto& data)
                                                                                                   {
                                                                                                       data.operation =
                                                                                                           loki::formalism::MultiArithmeticOperator::Add;
                                                                                                       urd::append(data.args, one);
                                                                                                       urd::append(data.args, two);
                                                                                                   }));
    ASSERT_NE(binary, multi);

    const auto make_product = [&](auto left, auto right)
    {
        return intern<loki::formalism::FunctionExpression<loki::formalism::MultiTag>>(repository,
                                                                                      builder,
                                                                                      [&](auto& data)
                                                                                      {
                                                                                          data.operation = loki::formalism::MultiArithmeticOperator::Mul;
                                                                                          urd::append(data.args, left);
                                                                                          urd::append(data.args, right);
                                                                                      });
    };
    const auto first = make_product(binary, multi);
    const auto second = make_product(multi, binary);

    EXPECT_EQ(first, second);
    EXPECT_EQ(first.args().size(), 2);
    EXPECT_NE(first.args()[0], first.args()[1]);
}
