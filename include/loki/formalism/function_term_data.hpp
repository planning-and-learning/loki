// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef LOKI_FORMALISM_FUNCTION_TERM_DATA_HPP_
#define LOKI_FORMALISM_FUNCTION_TERM_DATA_HPP_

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
struct data<::loki::formalism::FunctionTerm>
{
    urd::key<::loki::formalism::FunctionTerm> index;
    urd::index<::loki::formalism::FunctionSkeleton> function;
    ::loki::formalism::TermList terms;

    data() = default;

    data(urd::index<::loki::formalism::FunctionSkeleton> function_, ::loki::formalism::TermList terms_ = {}) :
        index(),
        function(function_),
        terms(std::move(terms_))
    {
    }

    data(const data& other) = delete;
    data& operator=(const data& other) = delete;
    data(data&& other) = default;
    data& operator=(data&& other) = default;
    ~data() = default;

    static constexpr auto fields() noexcept { return urd::Fields<urd::field<"function", &data::function>, urd::field<"terms", &data::terms>> {}; }

    static constexpr auto identifying_members() noexcept { return urd::Members<&data::function, &data::terms> {}; }

    static constexpr auto cista_members() noexcept { return urd::Members<&data::index, &data::function, &data::terms> {}; }

    [[nodiscard]] urd::key<::loki::formalism::FunctionTerm> key() const noexcept { return urd::key<::loki::formalism::FunctionTerm>(index); }
};

}

#endif
