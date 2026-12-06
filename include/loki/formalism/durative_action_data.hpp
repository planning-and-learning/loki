// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef LOKI_FORMALISM_DURATIVE_ACTION_DATA_HPP_
#define LOKI_FORMALISM_DURATIVE_ACTION_DATA_HPP_

#include "loki/formalism/conditions.hpp"
#include "loki/formalism/declarations.hpp"
#include "loki/formalism/effects.hpp"

#include <urd/elements/flat_containers.hpp>
#include <urd/repr/sequences/flat_sequence.hpp>
#include <urd/repr/sequences/sequence.hpp>
#include <urd/store.hpp>
#include <utility>
#include <yggdrasil/core/config.hpp>

namespace urd
{

/// A durative action: its duration constraint, its timed conditions and its timed effects.
template<>
struct data<::loki::formalism::DurativeAction>
{
    urd::key<::loki::formalism::DurativeAction> index;
    urd::flat_string name;
    urd::flat_string original_name;
    urd::Store<urd::sequence<urd::index<::loki::formalism::Parameter>>, urd::flat> parameters;
    ygg::uint_t original_arity = 0;
    urd::flat_optional<::loki::formalism::ConditionVariant> duration;
    urd::flat_optional<::loki::formalism::ConditionVariant> condition;
    urd::flat_optional<::loki::formalism::EffectVariant> effect;

    data() = default;

    data(urd::flat_string name_,
         urd::flat_string original_name_,
         urd::Store<urd::sequence<urd::index<::loki::formalism::Parameter>>, urd::flat> parameters_,
         ygg::uint_t original_arity_,
         urd::flat_optional<::loki::formalism::ConditionVariant> duration_,
         urd::flat_optional<::loki::formalism::ConditionVariant> condition_,
         urd::flat_optional<::loki::formalism::EffectVariant> effect_) :
        index(),
        name(std::move(name_)),
        original_name(std::move(original_name_)),
        parameters(std::move(parameters_)),
        original_arity(original_arity_),
        duration(std::move(duration_)),
        condition(std::move(condition_)),
        effect(std::move(effect_))
    {
    }

    data(const data& other) = delete;
    data& operator=(const data& other) = delete;
    data(data&& other) noexcept = default;
    data& operator=(data&& other) noexcept = default;
    ~data() = default;

    static constexpr auto fields() noexcept
    {
        return urd::Fields<urd::field<"name", &data::name>,
                           urd::field<"original_name", &data::original_name>,
                           urd::field<"parameters", &data::parameters>,
                           urd::field<"original_arity", &data::original_arity>,
                           urd::field<"duration", &data::duration>,
                           urd::field<"condition", &data::condition>,
                           urd::field<"effect", &data::effect>> {};
    }

    static constexpr auto identifying_members() noexcept
    { return urd::Members<&data::original_name, &data::parameters, &data::original_arity, &data::duration, &data::condition, &data::effect> {}; }

    static constexpr auto cista_members() noexcept
    {
        return urd::Members<&data::index,
                            &data::name,
                            &data::original_name,
                            &data::parameters,
                            &data::original_arity,
                            &data::duration,
                            &data::condition,
                            &data::effect> {};
    }

    [[nodiscard]] urd::key<::loki::formalism::DurativeAction> key() const noexcept { return urd::key<::loki::formalism::DurativeAction>(index); }
};

}

#endif
