// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef LOKI_FORMALISM_CONDITION_TIMED_DATA_HPP_
#define LOKI_FORMALISM_CONDITION_TIMED_DATA_HPP_

#include "loki/formalism/conditions.hpp"
#include "loki/formalism/declarations.hpp"

#include <urd/elements/data.hpp>
#include <urd/elements/flat_containers.hpp>
#include <utility>

namespace urd
{

/// A condition of a durative action that holds at its start, at its end, or over all of it.
template<>
struct data<::loki::formalism::Condition<::loki::formalism::TimedTag>> : urd::move_only
{
    urd::key<::loki::formalism::Condition<::loki::formalism::TimedTag>> index;
    ::loki::formalism::TimeSpecifier time {};
    ::loki::formalism::ConditionVariant condition;

    data() = default;

    data(::loki::formalism::TimeSpecifier time_, ::loki::formalism::ConditionVariant condition_) : index(), time(time_), condition(std::move(condition_)) {}

    using fields = urd::Fields<urd::field<"time", &data::time>, urd::field<"condition", &data::condition>>;

    [[nodiscard]] urd::key<::loki::formalism::Condition<::loki::formalism::TimedTag>> key() const noexcept
    { return urd::key<::loki::formalism::Condition<::loki::formalism::TimedTag>>(index); }
};

}

#endif
