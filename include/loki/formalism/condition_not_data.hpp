// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef LOKI_FORMALISM_CONDITION_NOT_DATA_HPP_
#define LOKI_FORMALISM_CONDITION_NOT_DATA_HPP_

#include "loki/formalism/conditions.hpp"
#include "loki/formalism/declarations.hpp"

#include <optional>
#include <string>
#include <tuple>
#include <urd/elements/flat_containers.hpp>
#include <utility>
#include <variant>
#include <vector>

namespace urd
{

template<>
struct data<::loki::formalism::Condition<::loki::formalism::NotTag>>
{
    urd::key<::loki::formalism::Condition<::loki::formalism::NotTag>> index;
    ::loki::formalism::ConditionVariant condition;

    data() = default;

    data(::loki::formalism::ConditionVariant condition_) : index(), condition(std::move(condition_)) {}

    data(const data& other) = delete;
    data& operator=(const data& other) = delete;
    data(data&& other) = default;
    data& operator=(data&& other) = default;
    ~data() = default;

    static constexpr auto fields() noexcept { return urd::Fields<urd::field<"condition", &data::condition>> {}; }

    static constexpr auto identifying_members() noexcept { return urd::Members<&data::condition> {}; }

    static constexpr auto cista_members() noexcept { return urd::Members<&data::index, &data::condition> {}; }

    [[nodiscard]] urd::key<::loki::formalism::Condition<::loki::formalism::NotTag>> key() const noexcept
    { return urd::key<::loki::formalism::Condition<::loki::formalism::NotTag>>(index); }
};

}

#endif
