// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef LOKI_FORMALISM_TYPE_DATA_HPP_
#define LOKI_FORMALISM_TYPE_DATA_HPP_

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
struct data<::loki::formalism::Type>
{
    urd::key<::loki::formalism::Type> index;
    urd::flat_string name;
    urd::Store<urd::sequence<urd::index<::loki::formalism::Type>>, urd::flat> bases;

    data() = default;

    data(urd::flat_string name_, urd::Store<urd::sequence<urd::index<::loki::formalism::Type>>, urd::flat> bases_ = {}) : index(), name(std::move(name_)), bases(std::move(bases_))
    {
    }

    data(const data& other) = delete;
    data& operator=(const data& other) = delete;
    data(data&& other) noexcept = default;
    data& operator=(data&& other) noexcept = default;
    ~data() = default;

    static constexpr auto fields() noexcept { return urd::Fields<urd::field<"name", &data::name>, urd::field<"bases", &data::bases>> {}; }

    static constexpr auto identifying_members() noexcept { return urd::Members<&data::name, &data::bases> {}; }

    static constexpr auto cista_members() noexcept { return urd::Members<&data::index, &data::name, &data::bases> {}; }

    [[nodiscard]] urd::key<::loki::formalism::Type> key() const noexcept { return urd::key<::loki::formalism::Type>(index); }
};

}

#endif
