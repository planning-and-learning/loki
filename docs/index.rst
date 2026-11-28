loki
====

loki is a C++20 library with Python bindings (``pypddl``) for parsing and translating PDDL files. It separates the
parsing and translation of domain and problem files, so that a collection of problems of one domain is handled
efficiently. The parser follows the canonical parser structure of Boost Spirit X3; the translator follows section four
of Helmert's *Concise finite-domain representations for PDDL planning tasks* (AIJ 2009). The
`README <https://github.com/planning-and-learning/loki#readme>`__ introduces it; these pages document parts of it in
detail.

The rules the planning-and-learning libraries share are documented in
`brokkr <https://planning-and-learning.github.io/brokkr/>`__.

The `language reference <https://github.com/planning-and-learning/loki/blob/main/docs/language.md>`__ describes what
loki reads beyond PDDL's classical core and how it translates it: choices, the competitions' syntax, constraints and
preferences, formulas over the state trajectory, and durative actions. It is Markdown, which these pages do not
include: they are built without a Markdown extension.

.. toctree::
   :maxdepth: 2
   :caption: Source

   layout
