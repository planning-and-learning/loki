// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef LOKI_FORMALISM_REPOSITORY_HPP_
#define LOKI_FORMALISM_REPOSITORY_HPP_

#include "loki/formalism/builders.hpp"
#include "loki/formalism/canonicalization.hpp"
#include "loki/formalism/datas.hpp"
#include "loki/formalism/declarations.hpp"
#include "loki/formalism/views.hpp"

#include <boost/mp11.hpp>
#include <yggdrasil/formalism/builder.hpp>
#include <yggdrasil/formalism/interning.hpp>
#include <yggdrasil/formalism/relation_repository.hpp>
#include <yggdrasil/formalism/repository.hpp>
#include <yggdrasil/formalism/symbol_repository.hpp>

namespace loki::formalism
{

/// The builder storage of the records: what checkout<T> draws a builder from and repository.insert(builder, storage)
/// interns it through.
struct Builders : boost::mp11::mp_apply<ygg::formalism::Builders, SymbolRepositoryTypes>
{
};

using Builder = ygg::formalism::BasicBuilderStorage<Repository, Builders>;

using ygg::formalism::checkout;

/// A record's canonical form, which loki's domain reads its repository for (canonicalization.hpp): as built, unless its
/// kind has an overload of its own.
template<typename T>
void canonicalize(const Repository& /*repository*/, urd::data<T>& /*data*/) noexcept
{
}

template<typename T>
void prepare_for_insert(const Repository& repository, urd::data<T>& data)
{ canonicalize(repository, data); }

}

#endif
