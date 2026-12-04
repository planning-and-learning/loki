// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef LOKI_FORMALISM_ATOM_DATA_HPP_
#define LOKI_FORMALISM_ATOM_DATA_HPP_

#include "loki/formalism/declarations.hpp"
#include "loki/formalism/term.hpp"

#include <optional>
#include <string>
#include <tuple>
#include <urd/elements/flat_containers.hpp>
#include <urd/repr/sequences/sequence.hpp>
#include <urd/store.hpp>
#include <utility>
#include <variant>
#include <vector>

namespace urd
{

template<>
struct data<::loki::formalism::Atom>
{
    urd::key<::loki::formalism::Atom> index;
    urd::index<::loki::formalism::Predicate> predicate;
    ::loki::formalism::TermList terms;

    data() = default;

    data(urd::index<::loki::formalism::Predicate> predicate_, ::loki::formalism::TermList terms_ = {}) :
        index(),
        predicate(predicate_),
        terms(std::move(terms_))
    {
    }

    data(const data& other) = delete;
    data& operator=(const data& other) = delete;
    data(data&& other) = default;
    data& operator=(data&& other) = default;
    ~data() = default;

    static constexpr auto fields() noexcept { return urd::Fields<urd::field<"predicate", &data::predicate>, urd::field<"terms", &data::terms>> {}; }

    static constexpr auto identifying_members() noexcept { return urd::Members<&data::predicate, &data::terms> {}; }

    static constexpr auto cista_members() noexcept { return urd::Members<&data::index, &data::predicate, &data::terms> {}; }

    [[nodiscard]] urd::key<::loki::formalism::Atom> key() const noexcept { return urd::key<::loki::formalism::Atom>(index); }
};

}

#endif
