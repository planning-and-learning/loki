// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef LOKI_FORMALISM_PARAMETER_BUILDER_HPP_
#define LOKI_FORMALISM_PARAMETER_BUILDER_HPP_

#include "loki/formalism/parameter_data.hpp"

#include <urd/elements/pack.hpp>
#include <urd/elements/children.hpp>
#include <urd/repr/sequences/sequence.hpp>
#include <urd/store.hpp>

namespace urd
{

/// The builder of Parameter: its record's members, each the counterpart of its record's.
template<typename C>
struct builder<::loki::formalism::Parameter, C>
{
    urd::key<::loki::formalism::Parameter> index;
    urd::child<::loki::formalism::Variable, C> variable;
    urd::Store<urd::sequence<urd::child<::loki::formalism::Type, C>>> types;

    static constexpr auto fields() noexcept { return urd::Fields<urd::field<"variable", &builder::variable>, urd::field<"types", &builder::types>> {}; }

    static constexpr auto identifying_members() noexcept { return urd::Members<&builder::variable, &builder::types> {}; }
};

}

#endif
