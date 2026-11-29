// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef LOKI_FORMALISM_CANONICALIZATION_HPP_
#define LOKI_FORMALISM_CANONICALIZATION_HPP_

#include "loki/formalism/datas.hpp"
#include "loki/formalism/declarations.hpp"

namespace loki::formalism
{

// Defined in src/formalism/canonicalization.cpp, which alone formats the elements to sort them.
void canonicalize(const Repository& repository, urd::data<Type>& data);
void canonicalize(const Repository& repository, urd::data<Object>& data);
void canonicalize(const Repository& repository, urd::data<Parameter>& data);
void canonicalize(const Repository& repository, urd::data<FunctionExpression<MultiTag>>& data);
void canonicalize(const Repository& repository, urd::data<Condition<AndTag>>& data);
void canonicalize(const Repository& repository, urd::data<Condition<OrTag>>& data);
void canonicalize(const Repository& repository, urd::data<Condition<ExistsTag>>& data);
void canonicalize(const Repository& repository, urd::data<Condition<ForallTag>>& data);
void canonicalize(const Repository& repository, urd::data<Effect<AndTag>>& data);
void canonicalize(const Repository& repository, urd::data<Effect<OneOfTag>>& data);
void canonicalize(const Repository& repository, urd::data<Constraint<AndTag>>& data);
void canonicalize(const Repository& repository, urd::data<Constraint<OrTag>>& data);
void canonicalize(const Repository& repository, urd::data<Effect<ProbabilisticTag>>& data);
void canonicalize(const Repository& repository, urd::data<Domain>& data);
void canonicalize(const Repository& repository, urd::data<Task>& data);

}  // namespace loki::formalism

#endif
