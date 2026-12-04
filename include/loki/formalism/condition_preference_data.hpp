// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef LOKI_FORMALISM_CONDITION_PREFERENCE_DATA_HPP_
#define LOKI_FORMALISM_CONDITION_PREFERENCE_DATA_HPP_

#include "loki/formalism/conditions.hpp"
#include "loki/formalism/declarations.hpp"

#include <urd/elements/flat_containers.hpp>
#include <utility>

namespace urd
{

/// A preference (preference name condition) of PDDL 3: a soft condition, the name empty if anonymous.
template<>
struct data<::loki::formalism::Condition<::loki::formalism::PreferenceTag>>
{
    urd::key<::loki::formalism::Condition<::loki::formalism::PreferenceTag>> index;
    urd::flat_string name;
    ::loki::formalism::ConditionVariant condition;

    data() = default;

    data(urd::flat_string name_, ::loki::formalism::ConditionVariant condition_) : index(), name(std::move(name_)), condition(std::move(condition_)) {}

    data(const data& other) = delete;
    data& operator=(const data& other) = delete;
    data(data&& other) noexcept = default;
    data& operator=(data&& other) noexcept = default;
    ~data() = default;

    static constexpr auto fields() noexcept { return urd::Fields<urd::field<"name", &data::name>, urd::field<"condition", &data::condition>> {}; }

    static constexpr auto identifying_members() noexcept { return urd::Members<&data::name, &data::condition> {}; }

    static constexpr auto cista_members() noexcept { return urd::Members<&data::index, &data::name, &data::condition> {}; }

    [[nodiscard]] urd::key<::loki::formalism::Condition<::loki::formalism::PreferenceTag>> key() const noexcept
    { return urd::key<::loki::formalism::Condition<::loki::formalism::PreferenceTag>>(index); }
};

}

#endif
