/*
 * Copyright (C) 2024-2026 Dominik Drexler
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program. If not, see <https://www.gnu.org/licenses/>.
 */

#include "bindings.hpp"

#include "pypddl/formalism/module.hpp"

#include <boost/mp11/algorithm.hpp>
#include <loki/formalism/repository.hpp>
#include <loki/formalism/views.hpp>
#include <nanobind/stl/shared_ptr.h>
#include <string>
#include <urd/python/bindings.hpp>
#include <urd/python/sequences/sequence.hpp>
#include <urd/repr/sequences/sequence.hpp>
#include <urd/store.hpp>

namespace nb = nanobind;
using namespace nb::literals;

namespace loki::formalism
{
namespace
{

void bind_formalism_enums(nb::module_& m)
{
    nb::enum_<formalism::BinaryComparator>(m, "BinaryComparator")
        .value("Eq", formalism::BinaryComparator::Eq)
        .value("Ne", formalism::BinaryComparator::Ne)
        .value("Lt", formalism::BinaryComparator::Lt)
        .value("Le", formalism::BinaryComparator::Le)
        .value("Gt", formalism::BinaryComparator::Gt)
        .value("Ge", formalism::BinaryComparator::Ge);

    nb::enum_<formalism::UnaryArithmeticOperator>(m, "UnaryArithmeticOperator").value("Sub", formalism::UnaryArithmeticOperator::Sub);

    nb::enum_<formalism::BinaryArithmeticOperator>(m, "BinaryArithmeticOperator")
        .value("Add", formalism::BinaryArithmeticOperator::Add)
        .value("Sub", formalism::BinaryArithmeticOperator::Sub)
        .value("Mul", formalism::BinaryArithmeticOperator::Mul)
        .value("Div", formalism::BinaryArithmeticOperator::Div);

    nb::enum_<formalism::MultiArithmeticOperator>(m, "MultiArithmeticOperator")
        .value("Add", formalism::MultiArithmeticOperator::Add)
        .value("Mul", formalism::MultiArithmeticOperator::Mul);

    nb::enum_<formalism::NumericEffectOperator>(m, "NumericEffectOperator")
        .value("Assign", formalism::NumericEffectOperator::Assign)
        .value("Increase", formalism::NumericEffectOperator::Increase)
        .value("Decrease", formalism::NumericEffectOperator::Decrease)
        .value("ScaleUp", formalism::NumericEffectOperator::ScaleUp)
        .value("ScaleDown", formalism::NumericEffectOperator::ScaleDown);

    nb::enum_<formalism::OptimizationDirection>(m, "OptimizationDirection")
        .value("Minimize", formalism::OptimizationDirection::Minimize)
        .value("Maximize", formalism::OptimizationDirection::Maximize);

    nb::enum_<formalism::RequirementKind>(m, "RequirementKind")
        .value("Strips", formalism::RequirementKind::Strips)
        .value("Typing", formalism::RequirementKind::Typing)
        .value("NegativePreconditions", formalism::RequirementKind::NegativePreconditions)
        .value("DisjunctivePreconditions", formalism::RequirementKind::DisjunctivePreconditions)
        .value("Equality", formalism::RequirementKind::Equality)
        .value("ExistentialPreconditions", formalism::RequirementKind::ExistentialPreconditions)
        .value("UniversalPreconditions", formalism::RequirementKind::UniversalPreconditions)
        .value("QuantifiedPreconditions", formalism::RequirementKind::QuantifiedPreconditions)
        .value("Adl", formalism::RequirementKind::Adl)
        .value("ConditionalEffects", formalism::RequirementKind::ConditionalEffects)
        .value("Fluents", formalism::RequirementKind::Fluents)
        .value("NumericFluents", formalism::RequirementKind::NumericFluents)
        .value("ActionCosts", formalism::RequirementKind::ActionCosts)
        .value("DurativeActions", formalism::RequirementKind::DurativeActions)
        .value("DerivedPredicates", formalism::RequirementKind::DerivedPredicates)
        .value("NonDeterministic", formalism::RequirementKind::NonDeterministic)
        .value("ProbabilisticEffects", formalism::RequirementKind::ProbabilisticEffects)
        .value("DurationInequalities", formalism::RequirementKind::DurationInequalities)
        .value("TimedInitialLiterals", formalism::RequirementKind::TimedInitialLiterals)
        .value("Rewards", formalism::RequirementKind::Rewards)
        .value("Preferences", formalism::RequirementKind::Preferences)
        .value("Constraints", formalism::RequirementKind::Constraints)
        .value("Mdp", formalism::RequirementKind::Mdp)
        .value("TrajectoryFormulas", formalism::RequirementKind::TrajectoryFormulas);

    nb::enum_<formalism::ConstraintOperator>(m, "ConstraintOperator")
        .value("AtEnd", formalism::ConstraintOperator::AtEnd)
        .value("Always", formalism::ConstraintOperator::Always)
        .value("Sometime", formalism::ConstraintOperator::Sometime)
        .value("Within", formalism::ConstraintOperator::Within)
        .value("AtMostOnce", formalism::ConstraintOperator::AtMostOnce)
        .value("SometimeAfter", formalism::ConstraintOperator::SometimeAfter)
        .value("SometimeBefore", formalism::ConstraintOperator::SometimeBefore)
        .value("AlwaysWithin", formalism::ConstraintOperator::AlwaysWithin)
        .value("HoldDuring", formalism::ConstraintOperator::HoldDuring)
        .value("HoldAfter", formalism::ConstraintOperator::HoldAfter)
        .value("Next", formalism::ConstraintOperator::Next)
        .value("WeakNext", formalism::ConstraintOperator::WeakNext)
        .value("Until", formalism::ConstraintOperator::Until)
        .value("Release", formalism::ConstraintOperator::Release)
        .value("Yesterday", formalism::ConstraintOperator::Yesterday)
        .value("WeakYesterday", formalism::ConstraintOperator::WeakYesterday)
        .value("Since", formalism::ConstraintOperator::Since)
        .value("Triggers", formalism::ConstraintOperator::Triggers)
        .value("Once", formalism::ConstraintOperator::Once)
        .value("Historically", formalism::ConstraintOperator::Historically);

    nb::enum_<formalism::TimeSpecifier>(m, "TimeSpecifier")
        .value("Start", formalism::TimeSpecifier::Start)
        .value("End", formalism::TimeSpecifier::End)
        .value("OverAll", formalism::TimeSpecifier::OverAll);
}

template<typename T>
void bind_insert(RepositoryBinding& repository)
{
    // The record is canonicalized where it is (its lists sorted) and interned: records are not copied.
    repository.def("insert", [](Repository& self, urd::data<T>& data) { return self.insert(data); }, nb::arg("data"));
    // A builder is interned with its children, built ones first, through scratch records of a builder storage of its own.
    repository.def(
        "insert",
        [](Repository& self, const urd::builder<T, Repository>& built)
        {
            auto storage = Builder {};
            return self.insert(built, storage);
        },
        nb::arg("builder"));
}

/// Every record of SymbolRepositoryTypes, in its order: bind_record (<Name>Index, <Name>Data, <Name>Builder and the view
/// <Name>), and Repository.insert of its data and of its builder.
void bind_records(nb::module_& m, RepositoryBinding& repository)
{
    boost::mp11::mp_for_each<boost::mp11::mp_transform<boost::mp11::mp_identity, SymbolRepositoryTypes>>(
        [&]<typename T>(boost::mp11::mp_identity<T> /*kind*/)
        {
            urd::python::bind_record<T, Repository>(m);
            bind_insert<T>(repository);
        });
}

}  // namespace

void bind_formalism(nb::module_& m)
{
    bind_formalism_enums(m);

    auto repository = RepositoryBinding(m, "Repository", "Owns interned formalism objects created from builder data.");
    repository.def(nb::init<>(), "Create a repository that owns interned formalism objects.");
    bind_records(m, repository);
}

}  // namespace loki::formalism
