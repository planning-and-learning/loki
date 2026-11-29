// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef LOKI_FORMALISM_ACTION_BUILDER_HPP_
#define LOKI_FORMALISM_ACTION_BUILDER_HPP_

#include "loki/formalism/action_data.hpp"

#include <urd/elements/builder.hpp>
#include <urd/elements/children.hpp>

namespace urd
{

/// The builder of Action: its record's members, each in its built form (urd::built_t).
template<typename C>
struct builder<::loki::formalism::Action, C>
{
    urd::key<::loki::formalism::Action> index;
    urd::built_t<urd::flat_string, C> name;
    urd::built_t<urd::flat_string, C> original_name;
    urd::built_t<urd::flat_vector<urd::index<::loki::formalism::Parameter>>, C> parameters;
    urd::built_t<ygg::uint_t, C> original_arity = 0;
    urd::built_t<urd::flat_optional<::loki::formalism::ConditionVariant>, C> precondition;
    urd::built_t<urd::flat_optional<::loki::formalism::EffectVariant>, C> effect;

    static constexpr auto fields() noexcept
    {
        return urd::Fields<urd::field<"name", &builder::name>,
                           urd::field<"original_name", &builder::original_name>,
                           urd::field<"parameters", &builder::parameters>,
                           urd::field<"original_arity", &builder::original_arity>,
                           urd::field<"precondition", &builder::precondition>,
                           urd::field<"effect", &builder::effect>> {};
    }

    static constexpr auto identifying_members() noexcept
    { return urd::Members<&builder::original_name, &builder::parameters, &builder::original_arity, &builder::precondition, &builder::effect> {}; }
};

}

#endif
