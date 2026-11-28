Layout
======

loki has the layout every library of the chain has
(`brokkr: Layout <https://planning-and-learning.github.io/brokkr/directory_layout.html>`__): its public headers are
under ``include/loki/``, one directory per component, and ``src/``, ``tests/unit/`` and ``benchmarks/`` mirror them.
Its Python package is ``pypddl``, under ``python/src/pypddl/``. This page names loki's components and shows the
directories of its headers and of its Python bindings.

Components
----------

A component is a directory of ``include/loki/`` and, where it is bound, the directory of the same name in
``python/src/pypddl/``, which is its Python module.

.. list-table::
   :header-rows: 1
   :widths: 14 22 20 44

   * - Component
     - Headers
     - Python module
     - What it holds
   * - ast
     - ``include/loki/ast/``
     - not bound
     - The syntax tree of a domain and a task file, as the parser reads it.
   * - parser
     - ``include/loki/parser/``
     - not bound
     - The Boost Spirit X3 grammar that reads a file into the syntax tree, its context and error handler (yggdrasil's
       diagnostics), and the syntax tree adapted to Boost Fusion.
   * - formalism
     - ``include/loki/formalism/``
     - ``pypddl.formalism``
     - The records a domain and a task are made of (actions, axioms, conditions, effects, constraints, function
       expressions, ...), their repository and builder storage, their canonical form, and what is read off them
       (choices, preferences).
   * - semantic
     - ``include/loki/semantic/``
     - in ``pypddl.formalism``
     - The semantic parser, which builds the records of a domain and its tasks from the syntax tree, the translator,
       which brings them into normal forms, their options, and the errors they raise.

Beside the components, ``include/loki/`` has ``loki.hpp``, which includes everything; ``formalism/formalism.hpp``
includes the formalism, and ``formalism/datas.hpp``, ``builders.hpp`` and ``views.hpp`` include the records' data,
builder and view headers.

Two rules hold in every component.

**A record is three files side by side.** A record ``<name>`` is ``<name>_data.hpp``, ``<name>_builder.hpp`` and
``<name>_view.hpp`` (``formalism/action_*.hpp``). The record's name says which family it belongs to:
``condition_<kind>``, ``effect_<kind>``, ``constraint_<kind>`` and ``function_expression_<kind>`` are the
alternatives of ``conditions.hpp``, ``effects.hpp``, ``constraints.hpp`` and ``function_expressions.hpp``, which say
what a member of the family is and how it is read through the repository; ``term.hpp`` does so for a term.

**What only the sources use is in** ``src/``: the semantic parser's builder and context and the translator's passes
are not under ``include/loki/``.

Headers
-------

.. code-block:: text

   include/loki/
   ├── ast/                    the syntax tree
   ├── parser/                 the X3 grammar, its context and error handler
   ├── formalism/              the records of a domain and a task, their repository, their families
   └── semantic/               the semantic parser, the translator, their options and errors

The components do not nest: ``formalism/`` has every record in one directory.

Python
------

A directory with an ``__init__.py`` is the module of its path: ``python/src/pypddl/formalism/`` is
``pypddl.formalism``. ``python/src/module.cpp`` defines the extension module and its one submodule; the package's
root is imported only, its ``__init__.py`` giving the paths of the native build. ``pypddl.formalism`` binds and is
imported: ``bindings.hpp`` and ``bindings.cpp`` bind the records and their repository, ``semantic_errors.cpp``,
``semantic_parser.cpp`` and ``semantic_translator.cpp`` bind the semantic component into the same module, and
``module.cpp`` calls each. A module's stubs are generated at install; only ``pypddl/__init__.pyi`` is written by hand.

.. code-block:: text

   python/src/pypddl/          pypddl: the native build's paths
   └── formalism/              pypddl.formalism: the records, their repository, the semantic parser and translator

Sources, tests and benchmarks
-----------------------------

``src/``, ``tests/unit/`` and ``benchmarks/`` have the directories of ``include/loki/``: a source, a test and a
benchmark are in the directory of the header they belong to.

- A header that only the sources use is in ``src/``, in the directory of the sources that include it:
  ``src/semantic/`` has the semantic parser's builder, context and mappings, and ``src/semantic/translator/`` the
  translator's passes, one header each (``to_negation_normal_form_translator.hpp``), with ``translator.cpp`` beside
  the directory.
- ``tests/unit/`` has the directories of ``formalism/`` (a test per record), ``parser/`` and ``semantic/``;
  ``public_facade.cpp`` and the helpers ``formalism_utils.hpp`` and ``benchmark_utils.hpp`` are beside them.
- ``tests/support/data/`` has the PDDL inputs of the tests, one directory per case, and the suites that name them
  (``suite.json``, ``parser_counts_suite.json``); ``tests/support/generators/`` has the scripts that write the
  counts suites.
- ``benchmarks/formalism/`` has the programs, ``benchmarks/support/`` what they share, ``benchmarks/tools/`` the
  script that combines their results.
- ``exe/`` has the ``loki`` executable; ``python/examples/`` a Python example; ``python/tests/`` the Python tests,
  not in directories, and under ``downstream/`` a package built against the installed one.

Checks
------

brokkr's layout rules decide part of this page (``python -m pybrokkr.rules L1``): a directory under ``tests/unit/``
and ``benchmarks/`` names a component that exists under ``include/loki/`` or ``src/``, and so does a directory of
``python/src/pypddl/`` that binds; a module directory, with an ``__init__.py`` and no binding source but
``module.cpp`` and ``module.hpp``, is exempt (L1.3). A unit test includes a header of its component (L1.5), and no
header includes itself through others (I4). No check decides which directory a header belongs to.
