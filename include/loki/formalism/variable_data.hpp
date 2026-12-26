// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef LOKI_FORMALISM_VARIABLE_DATA_HPP_
#define LOKI_FORMALISM_VARIABLE_DATA_HPP_

#include "loki/formalism/declarations.hpp"

#include <cista/containers/string.h>
#include <optional>
#include <string>
#include <tuple>
#include <urd/elements/data.hpp>
#include <urd/elements/flat_containers.hpp>
#include <utility>
#include <variant>
#include <vector>

namespace urd
{

template<>
struct data<::loki::formalism::Variable> : urd::move_only
{
    urd::key<::loki::formalism::Variable> index;
    urd::flat_string name;

    data() = default;

    data(urd::flat_string name_) : index(), name(std::move(name_)) {}

    using fields = urd::Fields<urd::field<"name", &data::name>>;

    [[nodiscard]] urd::key<::loki::formalism::Variable> key() const noexcept { return urd::key<::loki::formalism::Variable>(index); }
};

}

#endif
