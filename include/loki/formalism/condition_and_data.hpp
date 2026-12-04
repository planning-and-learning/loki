// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef LOKI_FORMALISM_CONDITION_AND_DATA_HPP_
#define LOKI_FORMALISM_CONDITION_AND_DATA_HPP_

#include "loki/formalism/conditions.hpp"
#include "loki/formalism/declarations.hpp"

#include <optional>
#include <string>
#include <tuple>
#include <urd/elements/flat_containers.hpp>
#include <urd/repr/sequences/sequence.hpp>
#include <urd/store.hpp>
#include <utility>
#include <variant>
#include <vector>

namespace urd
{

template<>
struct data<::loki::formalism::Condition<::loki::formalism::AndTag>>
{
    urd::key<::loki::formalism::Condition<::loki::formalism::AndTag>> index;
    ::loki::formalism::ConditionList conditions;

    data() = default;

    data(::loki::formalism::ConditionList conditions_) : index(), conditions(std::move(conditions_)) {}

    data(const data& other) = delete;
    data& operator=(const data& other) = delete;
    data(data&& other) = default;
    data& operator=(data&& other) = default;
    ~data() = default;

    static constexpr auto fields() noexcept { return urd::Fields<urd::field<"conditions", &data::conditions>> {}; }

    static constexpr auto identifying_members() noexcept { return urd::Members<&data::conditions> {}; }

    static constexpr auto cista_members() noexcept { return urd::Members<&data::index, &data::conditions> {}; }

    [[nodiscard]] urd::key<::loki::formalism::Condition<::loki::formalism::AndTag>> key() const noexcept
    { return urd::key<::loki::formalism::Condition<::loki::formalism::AndTag>>(index); }
};

}

#endif
