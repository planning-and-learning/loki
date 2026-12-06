// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef LOKI_FORMALISM_FUNCTION_SKELETON_DATA_HPP_
#define LOKI_FORMALISM_FUNCTION_SKELETON_DATA_HPP_

#include "loki/formalism/declarations.hpp"

#include <cista/containers/string.h>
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
struct data<::loki::formalism::FunctionSkeleton>
{
    urd::key<::loki::formalism::FunctionSkeleton> index;
    urd::flat_string name;
    urd::Store<urd::sequence<urd::index<::loki::formalism::Parameter>>, urd::flat> parameters;
    urd::index<::loki::formalism::Type> type;

    data() = default;

    data(urd::flat_string name_, urd::Store<urd::sequence<urd::index<::loki::formalism::Parameter>>, urd::flat> parameters_, urd::index<::loki::formalism::Type> type_) :
        index(),
        name(std::move(name_)),
        parameters(std::move(parameters_)),
        type(type_)
    {
    }

    data(const data& other) = delete;
    data& operator=(const data& other) = delete;
    data(data&& other) noexcept = default;
    data& operator=(data&& other) noexcept = default;
    ~data() = default;

    static constexpr auto fields() noexcept
    { return urd::Fields<urd::field<"name", &data::name>, urd::field<"parameters", &data::parameters>, urd::field<"type", &data::type>> {}; }

    static constexpr auto identifying_members() noexcept { return urd::Members<&data::name, &data::parameters, &data::type> {}; }

    static constexpr auto cista_members() noexcept { return urd::Members<&data::index, &data::name, &data::parameters, &data::type> {}; }

    [[nodiscard]] urd::key<::loki::formalism::FunctionSkeleton> key() const noexcept { return urd::key<::loki::formalism::FunctionSkeleton>(index); }
};

}

#endif
