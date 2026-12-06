// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef LOKI_FORMALISM_PARAMETER_DATA_HPP_
#define LOKI_FORMALISM_PARAMETER_DATA_HPP_

#include "loki/formalism/declarations.hpp"

#include <optional>
#include <string>
#include <tuple>
#include <urd/elements/flat_containers.hpp>
#include <urd/repr/sequences/flat_sequence.hpp>
#include <urd/repr/sequences/sequence.hpp>
#include <urd/store.hpp>
#include <utility>
#include <variant>
#include <vector>

namespace urd
{

template<>
struct data<::loki::formalism::Parameter>
{
    urd::key<::loki::formalism::Parameter> index;
    urd::index<::loki::formalism::Variable> variable;
    urd::Store<urd::sequence<urd::index<::loki::formalism::Type>>, urd::flat> types;

    data() = default;

    data(urd::index<::loki::formalism::Variable> variable_, urd::Store<urd::sequence<urd::index<::loki::formalism::Type>>, urd::flat> types_ = {}) :
        index(),
        variable(variable_),
        types(std::move(types_))
    {
    }

    data(const data& other) = delete;
    data& operator=(const data& other) = delete;
    data(data&& other) = default;
    data& operator=(data&& other) = default;
    ~data() = default;

    static constexpr auto fields() noexcept { return urd::Fields<urd::field<"variable", &data::variable>, urd::field<"types", &data::types>> {}; }

    static constexpr auto identifying_members() noexcept { return urd::Members<&data::variable, &data::types> {}; }

    static constexpr auto cista_members() noexcept { return urd::Members<&data::index, &data::variable, &data::types> {}; }

    [[nodiscard]] urd::key<::loki::formalism::Parameter> key() const noexcept { return urd::key<::loki::formalism::Parameter>(index); }
};

}

#endif
