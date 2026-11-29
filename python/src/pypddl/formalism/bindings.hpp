// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef PYPDDL_FORMALISM_BINDINGS_HPP_
#define PYPDDL_FORMALISM_BINDINGS_HPP_

#include "pypddl/formalism/module.hpp"

#include <loki/formalism/repository.hpp>
#include <nanobind/nanobind.h>
#include <nanobind/stl/optional.h>
#include <nanobind/stl/pair.h>
#include <nanobind/stl/string.h>
#include <nanobind/stl/vector.h>
#include <urd/python/owner.hpp>
#include <yggdrasil/python/bindings.hpp>

namespace loki::formalism
{

using RepositoryBinding = nanobind::class_<Repository>;

}  // namespace loki::formalism

#endif
