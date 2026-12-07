// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef LOKI_FORMALISM_CONDITION_IMPLY_DATA_HPP_
#define LOKI_FORMALISM_CONDITION_IMPLY_DATA_HPP_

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
struct data<::loki::formalism::Condition<::loki::formalism::ImplyTag>>
{
    urd::key<::loki::formalism::Condition<::loki::formalism::ImplyTag>> index;
    ::loki::formalism::ConditionVariant left;
    ::loki::formalism::ConditionVariant right;

    data() = default;

    data(::loki::formalism::ConditionVariant left_, ::loki::formalism::ConditionVariant right_) : index(), left(std::move(left_)), right(std::move(right_)) {}

    data(const data& other) = delete;
    data& operator=(const data& other) = delete;
    data(data&& other) = default;
    data& operator=(data&& other) = default;
    ~data() = default;

    static constexpr auto fields() noexcept { return urd::Fields<urd::field<"left", &data::left>, urd::field<"right", &data::right>> {}; }

    static constexpr auto cista_members() noexcept { return urd::cista_members_of<data>(); }

    [[nodiscard]] urd::key<::loki::formalism::Condition<::loki::formalism::ImplyTag>> key() const noexcept
    { return urd::key<::loki::formalism::Condition<::loki::formalism::ImplyTag>>(index); }
};

}

#endif
