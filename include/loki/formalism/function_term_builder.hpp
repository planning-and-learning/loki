// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef LOKI_FORMALISM_FUNCTION_TERM_BUILDER_HPP_
#define LOKI_FORMALISM_FUNCTION_TERM_BUILDER_HPP_

#include "loki/formalism/function_term_data.hpp"

#include <urd/elements/pack.hpp>
#include <urd/elements/children.hpp>
#include <urd/repr/sequences/sequence.hpp>
#include <urd/store.hpp>

namespace urd
{

/// The builder of FunctionTerm: its record's members, each the counterpart of its record's.
template<typename C>
struct builder<::loki::formalism::FunctionTerm, C>
{
    urd::key<::loki::formalism::FunctionTerm> index;
    urd::child<::loki::formalism::FunctionSkeleton, C> function;
    urd::Store<urd::sequence<std::variant<urd::child<::loki::formalism::Variable, C>, urd::child<::loki::formalism::Object, C>>>> terms;

    static constexpr auto fields() noexcept { return urd::Fields<urd::field<"function", &builder::function>, urd::field<"terms", &builder::terms>> {}; }

    static constexpr auto identifying_members() noexcept { return urd::Members<&builder::function, &builder::terms> {}; }
};

}

#endif
