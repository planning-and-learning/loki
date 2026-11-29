// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef LOKI_FORMALISM_FUNCTION_SKELETON_BUILDER_HPP_
#define LOKI_FORMALISM_FUNCTION_SKELETON_BUILDER_HPP_

#include "loki/formalism/function_skeleton_data.hpp"

#include <urd/elements/builder.hpp>
#include <urd/elements/children.hpp>

namespace urd
{

/// The builder of FunctionSkeleton: its record's members, each in its built form (urd::built_t).
template<typename C>
struct builder<::loki::formalism::FunctionSkeleton, C>
{
    urd::key<::loki::formalism::FunctionSkeleton> index;
    urd::built_t<urd::flat_string, C> name;
    urd::built_t<urd::flat_vector<urd::index<::loki::formalism::Parameter>>, C> parameters;
    urd::built_t<urd::index<::loki::formalism::Type>, C> type;

    static constexpr auto fields() noexcept
    { return urd::Fields<urd::field<"name", &builder::name>, urd::field<"parameters", &builder::parameters>, urd::field<"type", &builder::type>> {}; }

    static constexpr auto identifying_members() noexcept { return urd::Members<&builder::name, &builder::parameters, &builder::type> {}; }
};

}

#endif
