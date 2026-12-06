// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef LOKI_FORMALISM_OBJECT_BUILDER_HPP_
#define LOKI_FORMALISM_OBJECT_BUILDER_HPP_

#include "loki/formalism/object_data.hpp"

#include <urd/elements/pack.hpp>
#include <urd/elements/children.hpp>
#include <urd/repr/sequences/sequence.hpp>
#include <urd/store.hpp>

namespace urd
{

/// The builder of Object: its record's members, each the counterpart of its record's.
template<typename C>
struct builder<::loki::formalism::Object, C>
{
    urd::key<::loki::formalism::Object> index;
    urd::flat_string name;
    urd::Store<urd::sequence<urd::child<::loki::formalism::Type, C>>> types;

    static constexpr auto fields() noexcept { return urd::Fields<urd::field<"name", &builder::name>, urd::field<"types", &builder::types>> {}; }

    static constexpr auto identifying_members() noexcept { return urd::Members<&builder::name, &builder::types> {}; }
};

}

#endif
