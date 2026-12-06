// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef LOKI_FORMALISM_AXIOM_BUILDER_HPP_
#define LOKI_FORMALISM_AXIOM_BUILDER_HPP_

#include "loki/formalism/axiom_data.hpp"

#include <urd/elements/pack.hpp>
#include <urd/elements/children.hpp>
#include <urd/repr/sequences/sequence.hpp>
#include <urd/store.hpp>

namespace urd
{

/// The builder of Axiom: its record's members, each the counterpart of its record's.
template<typename C>
struct builder<::loki::formalism::Axiom, C>
{
    urd::key<::loki::formalism::Axiom> index;
    urd::Store<urd::sequence<urd::child<::loki::formalism::Parameter, C>>> parameters;
    ygg::uint_t original_arity = 0;
    urd::child<::loki::formalism::Literal, C> head;
    urd::child_variant<boost::mp11::mp_transform<::loki::formalism::Condition, ::loki::formalism::ConditionTags>, C> condition;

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
