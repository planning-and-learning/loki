// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef LOKI_FORMALISM_AXIOM_BUILDER_HPP_
#define LOKI_FORMALISM_AXIOM_BUILDER_HPP_

#include "loki/formalism/axiom_data.hpp"

#include <urd/elements/builder.hpp>
#include <urd/elements/children.hpp>

namespace urd
{

/// The builder of Axiom: its record's members, each in its built form (urd::built_t).
template<typename C>
struct builder<::loki::formalism::Axiom, C>
{
    urd::key<::loki::formalism::Axiom> index;
    urd::built_t<urd::flat_vector<urd::index<::loki::formalism::Parameter>>, C> parameters;
    urd::built_t<ygg::uint_t, C> original_arity = 0;
    urd::built_t<urd::index<::loki::formalism::Literal>, C> head;
    urd::built_t<::loki::formalism::ConditionVariant, C> condition;

    static constexpr auto fields() noexcept
    {
        return urd::Fields<urd::field<"parameters", &builder::parameters>,
                           urd::field<"original_arity", &builder::original_arity>,
                           urd::field<"head", &builder::head>,
                           urd::field<"condition", &builder::condition>> {};
    }

    static constexpr auto identifying_members() noexcept
    { return urd::Members<&builder::parameters, &builder::original_arity, &builder::head, &builder::condition> {}; }
};

}

#endif
