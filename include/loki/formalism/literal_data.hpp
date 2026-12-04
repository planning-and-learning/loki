// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef LOKI_FORMALISM_LITERAL_DATA_HPP_
#define LOKI_FORMALISM_LITERAL_DATA_HPP_

#include "loki/formalism/declarations.hpp"

#include <optional>
#include <string>
#include <tuple>
#include <urd/elements/flat_containers.hpp>
#include <utility>
#include <variant>
#include <vector>

namespace urd
{

template<>
struct data<::loki::formalism::Literal>
{
    urd::key<::loki::formalism::Literal> index;
    urd::index<::loki::formalism::Atom> atom;
    bool polarity = true;

    data() = default;

    data(urd::index<::loki::formalism::Atom> atom_, bool polarity_ = true) : index(), atom(atom_), polarity(polarity_) {}

    data(const data& other) = delete;
    data& operator=(const data& other) = delete;
    data(data&& other) = default;
    data& operator=(data&& other) = default;
    ~data() = default;

    static constexpr auto fields() noexcept { return urd::Fields<urd::field<"atom", &data::atom>, urd::field<"polarity", &data::polarity>> {}; }

    static constexpr auto identifying_members() noexcept { return urd::Members<&data::atom, &data::polarity> {}; }

    static constexpr auto cista_members() noexcept { return urd::Members<&data::index, &data::atom, &data::polarity> {}; }

    [[nodiscard]] urd::key<::loki::formalism::Literal> key() const noexcept { return urd::key<::loki::formalism::Literal>(index); }
};

}

#endif
