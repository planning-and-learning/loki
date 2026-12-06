// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef LOKI_FORMALISM_AXIOM_DATA_HPP_
#define LOKI_FORMALISM_AXIOM_DATA_HPP_

#include "loki/formalism/conditions.hpp"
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
#include <yggdrasil/core/config.hpp>

namespace urd
{

template<>
struct data<::loki::formalism::Axiom>
{
    urd::key<::loki::formalism::Axiom> index;
    urd::Store<urd::sequence<urd::index<::loki::formalism::Parameter>>, urd::flat> parameters;
    ygg::uint_t original_arity = 0;
    urd::index<::loki::formalism::Literal> head;
    ::loki::formalism::ConditionVariant condition;

    data() = default;

    data(urd::Store<urd::sequence<urd::index<::loki::formalism::Parameter>>, urd::flat> parameters_,
         ygg::uint_t original_arity_,
         urd::index<::loki::formalism::Literal> head_,
         ::loki::formalism::ConditionVariant condition_) :
        index(),
        parameters(std::move(parameters_)),
        original_arity(original_arity_),
        head(head_),
        condition(std::move(condition_))
    {
    }

    data(const data& other) = delete;
    data& operator=(const data& other) = delete;
    data(data&& other) = default;
    data& operator=(data&& other) = default;
    ~data() = default;

    static constexpr auto fields() noexcept
    {
        return urd::Fields<urd::field<"parameters", &data::parameters>,
                           urd::field<"original_arity", &data::original_arity>,
                           urd::field<"head", &data::head>,
                           urd::field<"condition", &data::condition>> {};
    }

    static constexpr auto identifying_members() noexcept { return urd::Members<&data::parameters, &data::original_arity, &data::head, &data::condition> {}; }

    static constexpr auto cista_members() noexcept
    { return urd::Members<&data::index, &data::parameters, &data::original_arity, &data::head, &data::condition> {}; }

    [[nodiscard]] urd::key<::loki::formalism::Axiom> key() const noexcept { return urd::key<::loki::formalism::Axiom>(index); }
};

}

#endif
