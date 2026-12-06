// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#include "utils.hpp"

#include <string>
#include <urd/repr/sequences/flat_sequence.hpp>
#include <urd/repr/sequences/sequence.hpp>
#include <urd/store.hpp>
#include <utility>
#include <vector>

namespace loki::benchmarks
{
namespace
{
template<typename T, typename Initialize>
formalism::EntityView<T> intern(formalism::Repository& repository, formalism::Builder& builder, Initialize&& initialize)
{
    auto data = formalism::checkout<T>(builder);
    std::forward<Initialize>(initialize)(*data);
    return repository.insert(*data, builder).first;
}
}  // namespace

AtomList create_atoms(size_t num_objects, size_t num_predicates, formalism::Repository& repository, formalism::Builder& builder)
{
    auto objects = urd::Store<urd::sequence<formalism::ObjectView>> {};
    objects.reserve(num_objects);
    for (size_t i = 1; i <= num_objects; ++i)
        objects.push_back(intern<formalism::Object>(repository, builder, [&](auto& data) { data.name = "object_" + std::to_string(i); }));

    const auto parameter = [&](const char* name)
    {
        const auto variable = intern<formalism::Variable>(repository, builder, [&](auto& data) { data.name = name; });
        return intern<formalism::Parameter>(repository, builder, [&](auto& data) { data.variable = variable.index(); }).index();
    };
    const auto parameters = urd::Store<urd::sequence<urd::index<formalism::Parameter>>, urd::flat> { parameter("variable_left"), parameter("variable_right") };

    auto predicates = urd::Store<urd::sequence<formalism::PredicateView>> {};
    predicates.reserve(num_predicates);
    for (size_t i = 1; i <= num_predicates; ++i)
        predicates.push_back(intern<formalism::Predicate>(repository,
                                                          builder,
                                                          [&](auto& data)
                                                          {
                                                              data.name = "predicate_" + std::to_string(i);
                                                              urd::assign(data.parameters, parameters);
                                                          }));

    const auto term = [](formalism::ObjectView object) { return formalism::Term(object.index()); };
    auto atoms = AtomList {};
    atoms.reserve(num_objects * num_objects * num_predicates);
    for (const auto& predicate : predicates)
        for (const auto& object_left : objects)
            for (const auto& object_right : objects)
                atoms.push_back(intern<formalism::Atom>(repository,
                                                        builder,
                                                        [&](auto& data)
                                                        {
                                                            data.predicate = predicate.index();
                                                            urd::assign(data.terms, formalism::TermList { term(object_left), term(object_right) });
                                                        }));
    return atoms;
}

}
