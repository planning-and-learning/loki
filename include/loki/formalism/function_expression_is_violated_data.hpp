// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef LOKI_FORMALISM_FUNCTION_EXPRESSION_IS_VIOLATED_DATA_HPP_
#define LOKI_FORMALISM_FUNCTION_EXPRESSION_IS_VIOLATED_DATA_HPP_

#include "loki/formalism/declarations.hpp"

#include <urd/elements/flat_containers.hpp>
#include <utility>

namespace urd
{

/// The number of violations of the preferences of the name: (is-violated name).
template<>
struct data<::loki::formalism::FunctionExpression<::loki::formalism::IsViolatedTag>>
{
    urd::key<::loki::formalism::FunctionExpression<::loki::formalism::IsViolatedTag>> index;
    urd::flat_string name;

    data() = default;

    explicit data(urd::flat_string name_) : index(), name(std::move(name_)) {}

    data(const data& other) = delete;
    data& operator=(const data& other) = delete;
    data(data&& other) noexcept = default;
    data& operator=(data&& other) noexcept = default;
    ~data() = default;

    static constexpr auto fields() noexcept { return urd::Fields<urd::field<"name", &data::name>> {}; }

    static constexpr auto identifying_members() noexcept { return urd::Members<&data::name> {}; }

    static constexpr auto cista_members() noexcept { return urd::Members<&data::index, &data::name> {}; }

    [[nodiscard]] urd::key<::loki::formalism::FunctionExpression<::loki::formalism::IsViolatedTag>> key() const noexcept
    { return urd::key<::loki::formalism::FunctionExpression<::loki::formalism::IsViolatedTag>>(index); }
};

}

#endif
