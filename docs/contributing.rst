############
Contributing
############

Help is always welcome and there are plenty of options to contribute to Hyperion.

In particular, we appreciate support in the following areas:

* Reporting issues.
* Fixing and responding to `Hyperion's GitHub issues
  <https://github.com/theQRL/hyperion/issues>`_, especially those tagged as
  `"good first issue" <https://github.com/theQRL/hyperion/labels/good%20first%20issue>`_ which are
  meant as introductory issues for external contributors.
* Improving the documentation.
* `Translating <https://github.com/hyperion-docs>`_ the documentation into more languages.
* Responding to questions from other users on `StackExchange
  <https://theqrl.stackexchange.com>`_ and the `Hyperion Gitter Chat
  <https://gitter.im/theQRL/hyperion>`_.
* Getting involved in the language design process by proposing language changes or new features in the `Hyperion issue tracker <https://github.com/theQRL/hyperion/issues>`_ and providing feedback.

To get started, you can try :ref:`building-from-source` in order to familiarize
yourself with the components of Hyperion and the build process. Also, it may be
useful to become well-versed at writing smart-contracts in Hyperion.

Please note that this project is released with a `Contributor Code of Conduct <https://raw.githubusercontent.com/theQRL/hyperion/develop/CODE_OF_CONDUCT.md>`_. By participating in this project — in the issues, pull requests, or Gitter channels — you agree to abide by its terms.

Team Calls
==========

If you have issues or pull requests to discuss, or are interested in hearing what
the team and contributors are working on, you can join our public team call:

- Wednesdays at 3PM CET/CEST. Meeting details are announced through the project channels.

How to Report Issues
====================

To report an issue, please use the
`GitHub issues tracker <https://github.com/theQRL/hyperion/issues>`_. When
reporting issues, please mention the following details:

* Hyperion version.
* Source code (if applicable).
* Operating system.
* Steps to reproduce the issue.
* Actual vs. expected behavior.

Reducing the source code that caused the issue to a bare minimum is always
very helpful, and sometimes even clarifies a misunderstanding.

For technical discussions about language design, a post in the
`Hyperion issue tracker <https://github.com/theQRL/hyperion/issues>`_ is the correct place (see :ref:`hyperion_language_design`).

Workflow for Pull Requests
==========================

In order to contribute, please fork off of the ``develop`` branch and make your
changes there. Your commit messages should detail *why* you made your change
in addition to *what* you did (unless it is a tiny change).

If you need to pull in any changes from ``develop`` after making your fork (for
example, to resolve potential merge conflicts), please avoid using ``git merge``
and instead, ``git rebase`` your branch. This will help us review your change
more easily.

Additionally, if you are writing a new feature, please ensure you add appropriate
test cases under ``test/`` (see below).

However, if you are making a larger change, please consult with the `Hyperion Development Gitter channel
<https://gitter.im/theqrl/hyperion-dev>`_ (different from the one mentioned above — this one is
focused on compiler and language development instead of language usage) first.

New features and bugfixes should be added to the ``Changelog.md`` file: please
follow the style of previous entries, when applicable.

Finally, please make sure you respect the `coding style
<https://github.com/theQRL/hyperion/blob/develop/CODING_STYLE.md>`_
for this project. Also, even though we do CI testing, please test your code and
ensure that it builds locally before submitting a pull request.

We highly recommend going through our `review checklist <https://github.com/theQRL/hyperion/blob/develop/ReviewChecklist.md>`_ before submitting the pull request.
We thoroughly review every PR and will help you get it right, but there are many common problems that can be easily avoided, making the review much smoother.

Thank you for your help!

Running the Compiler Tests
==========================

Prerequisites
-------------

For running all compiler tests you may want to optionally install a few
dependencies (`qrvmone <https://github.com/theQRL/qrvmone/releases>`_,
`libz3 <https://github.com/Z3Prover/z3>`_).

Native test builds also download a pinned, hash-checked version of
`mldsa-native <https://github.com/pq-code-package/mldsa-native>`_ through CMake.
The test host uses its portable C verifier for real ML-DSA-87 signatures and
applies go-qrl's public-key validation rule. The semantic-test signatures can be
regenerated with ``scripts/generate_mldsa87_fixtures.go`` using go-qrllib v0.10.0;
Go is only needed to regenerate these fixtures.

On macOS systems, some of the testing scripts expect GNU coreutils to be installed.
This can be easiest accomplished using Homebrew: ``brew install coreutils``.

On Windows systems, make sure that you have a privilege to create symlinks,
otherwise several tests may fail.
Administrators should have that privilege, but you may also
`grant it to other users <https://learn.microsoft.com/en-us/windows/security/threat-protection/security-policy-settings/create-symbolic-links#policy-management>`_
or
`enable Developer Mode <https://learn.microsoft.com/en-us/windows/apps/get-started/enable-your-device-for-development>`_.

Running the Tests
-----------------

Hyperion includes different types of tests, most of them bundled into the
`Boost C++ Test Framework <https://www.boost.org/doc/libs/release/libs/test/doc/html/index.html>`_ application ``hyptest``.
Running ``build/test/hyptest`` or its wrapper ``scripts/hyptest.sh`` is sufficient for most changes.

The ``./scripts/tests.sh`` script executes most Hyperion tests automatically,
including those bundled into the `Boost C++ Test Framework <https://www.boost.org/doc/libs/release/libs/test/doc/html/index.html>`_
application ``hyptest`` (or its wrapper ``scripts/hyptest.sh``), as well as command-line tests and
compilation tests.

The test system automatically tries to discover the location of
the `qrvmone <https://github.com/theQRL/qrvmone/releases>`_ for running the semantic tests.

The ``qrvmone`` library must be located in the ``deps`` or ``deps/lib`` directory relative to the
current working directory, to its parent or its parent's parent. Alternatively, an explicit location
for the ``qrvmone`` shared object can be specified via the ``QRL_QRVMONE`` environment variable.

``qrvmone`` is needed mainly for running semantic and gas tests.
If you do not have it installed, you can skip these tests by passing the ``--no-semantic-tests``
flag to ``scripts/hyptest.sh``.

The ``qrvmone`` library should both end with the file name
extension ``.so`` on Linux, ``.dll`` on Windows systems and ``.dylib`` on macOS.

For running SMT tests, the ``libz3`` library must be installed and locatable
by ``cmake`` during compiler configure stage.

If the ``libz3`` library is not installed on your system, you should disable the
SMT tests by exporting ``SMT_FLAGS=--no-smt`` before running ``./scripts/tests.sh`` or
running ``./scripts/hyptest.sh --no-smt``.
These tests are ``libhyperion/smtCheckerTests`` and ``libhyperion/smtCheckerTestsJSON``.

.. note::

    To get a list of all unit tests run by Hyptest, run ``./build/test/hyptest --list_content=HRF``.

For quicker results you can run a subset of, or specific tests.

To run a subset of tests, you can use filters:
``./scripts/hyptest.sh -t TestSuite/TestName``,
where ``TestName`` can be a wildcard ``*``.

Or, for example, to run all the tests for the yul disambiguator:
``./scripts/hyptest.sh -t "yulOptimizerTests/disambiguator/*" --no-smt``.

``./build/test/hyptest --help`` has extensive help on all of the options available.

See especially:

- `show_progress (-p) <https://www.boost.org/doc/libs/release/libs/test/doc/html/boost_test/utf_reference/rt_param_reference/show_progress.html>`_ to show test completion,
- `run_test (-t) <https://www.boost.org/doc/libs/release/libs/test/doc/html/boost_test/utf_reference/rt_param_reference/run_test.html>`_ to run specific tests cases, and
- `report-level (-r) <https://www.boost.org/doc/libs/release/libs/test/doc/html/boost_test/utf_reference/rt_param_reference/report_level.html>`_ give a more detailed report.

.. note::

    Those working in a Windows environment wanting to run the above basic sets
    without libz3. Using Git Bash, you use: ``./build/test/Release/hyptest.exe -- --no-smt``.
    If you are running this in plain Command Prompt, use ``.\build\test\Release\hyptest.exe -- --no-smt``.

If you want to debug using GDB, make sure you build differently than the "usual".
For example, you could run the following command in your ``build`` folder:

.. code-block:: bash

   cmake -DCMAKE_BUILD_TYPE=Debug ..
   make

This creates symbols so that when you debug a test using the ``--debug`` flag,
you have access to functions and variables in which you can break or print with.

The CI builds the Emscripten target and tests it with the ``hypc-js`` bindings at the commit the
``deps/hypc-js`` submodule records. Dependabot proposes each new ``hypc-js`` commit on ``main``.
To run the same tests locally, you need Node.js 22.12 or later. Run
``git submodule update --init deps/hypc-js``, copy your ``hypjson.js`` into ``deps/hypc-js``, and
run ``npm ci --ignore-scripts && npm test`` there.

Continuous Integration and Releases
-----------------------------------

GitHub Actions workflows live in ``.github/workflows/``:

* ``ci.yml`` runs on pull requests, pushes to ``main``, ``develop`` and ``release``,
  version tags, and manual dispatches. It checks source and scripts, builds and
  tests Linux AMD64 (GCC and Clang), Linux ARM64 (GCC), macOS (a universal
  arm64 and x86_64 build), Windows x64 and WebAssembly targets, and retains
  compiler artifacts and JUnit reports.
* ``linux.yml`` is the reusable Linux build/test workflow. The pinned dependency
  AMD64 images provide Boost and Z3 4.12.1. ARM64 builds run natively on
  ``ubuntu-22.04-arm`` using a pinned Ubuntu 22.04 container, distro Boost and a
  cached static Z3 4.12.1 build from checksum-verified source. Dependency caches
  and artifacts are separate for each architecture. QRVM execution tests use a
  separately built, pinned ``theQRL/qrvmone`` revision on each native platform.
* ``sanitizers.yml`` runs Clang address and undefined-behavior sanitizers weekly
  and on manual dispatch on AMD64. SMT snapshots run on the Linux AMD64 GCC
  reference build; the other builds omit them.

The bytecode gate compares a shared fixture across all six builds, using the
legacy and IR code generators with optimization both enabled and disabled.
It checks bytecode, metadata and library link references. This is a focused
portability check, not the old full-corpus bytecode-report matrix. Native compiler
tests run in default and optimized configurations, both using ABI coder v2.

Legacy and IR regression coverage
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Legacy remains a supported default for the 512-bit target. Changes to integer
narrowing, sign conversion, unchecked arithmetic, or a consumer of a narrow
value must include a regression that runs through both code generators.
Semantic tests default to ``compileViaYul: also`` and compare return data,
reverts and expected side effects against the same expectations. CI runs the
corpus with optimization disabled and enabled; bytecode and gas costs need
not match between pipelines.

Preserve the legacy :ref:`cleanup-at-use policy <variable-cleanup>` for all
integer widths. Fix a missing cleanup at the consumer that needs it, with a
regression that supplies a narrowed or wrapped value to that consumer.
Do not add blanket cleanup after every narrowing conversion or unchecked
``+``, ``-`` or ``*``. Compare defined typed results across pipelines; an
inline-assembly test must clean narrow values explicitly unless it is
intentionally testing a documented representation difference.

``HyperionEndToEndTest/integer_cleanup_differential`` additionally checks every
integer width from 8 to 512 bits against masked arithmetic expectations in
both pipelines. It covers conversions, internal returns, user-defined value
types, ABI encoding, memory, storage, unchecked arithmetic and explicitly
cleaned assembly reads. The semantic fixtures ``cleanup/narrow_uint256_consumers``
and ``cleanup/unchecked_uint256_consumers`` cover the audit's dirty-upper-bits
reproducers, adapted to word-sized builtins and documented assembly cleanup.

A fixture restricted to one pipeline must supply ``compileViaYulReason`` in
its settings, explaining the documented semantic difference, representation
dependency or unsupported feature. Do not exclude a pipeline to hide a typed
arithmetic mismatch. Raw assembly reads of narrow values are not required to
have identical dirty upper bits. ``scripts/ci/check_semantic_test_settings.py``
checks these annotations and rejects gates that exclude Zond. The native test
runner reports environment exclusions as skipped, rather than passed.

Local builds and releases
~~~~~~~~~~~~~~~~~~~~~~~~~

For local CI-style native builds, use ``bash scripts/ci/build.sh`` followed by
``bash scripts/ci/hyptest_all.sh`` after installing dependencies and a compatible
QRVM engine. ``BUILD_JOBS`` and ``TEST_JOBS`` default to two workers. Test sharding
uses ``CI_NODE_TOTAL`` and the zero-based ``CI_NODE_INDEX``. Emscripten can also be
built with ``scripts/build_emscripten.sh`` using the same pinned image as Actions.

To release, update ``PROJECT_VERSION`` in ``CMakeLists.txt`` and push a matching
tag such as ``v0.2.0`` or ``v0.2.0-rc.1``. A mismatched tag fails metadata validation.
Every build derives its commit hash and development date from the checked-out
commit, so native and WebAssembly metadata agree. After all regular checks and
the bytecode comparison succeed, Actions publishes a GitHub Release containing:

* ``hypc-static-linux`` (Linux AMD64/x86-64)
* ``hypc-static-linux-arm`` (Linux ARM64/AArch64)
* ``hypc-macos`` (macOS 11 or later, universal for Apple silicon and Intel)
* ``hypc-windows.exe``
* ``hypjson.js`` (packed WebAssembly compiler)
* ``SHA256SUMS``

Both Linux binaries target 64-bit systems and statically link their C++ and
solver dependencies. They require a glibc compatible with Ubuntu 22.04 or newer.
CI verifies each binary's ELF architecture and includes both in ``SHA256SUMS``.

``hypc-macos`` is a universal binary that runs natively on Apple silicon and Intel
Macs. CI builds it, with Boost and jsoncpp, for arm64 and x86_64 on an arm64
runner and fails unless ``lipo -archs`` reports both slices. It runs the compiler
tests and the bytecode comparison on each slice, the x86_64 slice under Rosetta 2.

Tags with a suffix create prereleases. The release job alone receives
``contents: write`` through ``GITHUB_TOKEN``; PR builds need no publishing secrets.
If a release for the tag already exists, Actions uploads missing assets while
preserving its title, notes and draft/prerelease status. Reruns keep identical
assets; differing assets cause an error before any uploads, so published files
are never silently replaced. Publishing ``@theqrl/hypc`` to npm and updating
``hypc-bin`` remain separate release steps.

Rerunning an old workflow uses the code at its original tag. If that tag predates
the existing-release handling, use ``scripts/ci/publish_release.sh`` from an updated
checkout with ``GH_REPO`` and ``RELEASE_TAG`` set and a directory containing the
original tag run's five release assets and ``SHA256SUMS``. For older tags with
only four release assets, use the helper from commit ``ef6e6b34``, before ARM64
became required. Do not use binaries from a different commit or move the tag to
pick up a workflow fix.

When enabling Actions, replace any required CircleCI status checks in repository
branch protection with the new Actions checks and disconnect the old CircleCI
project. These are repository/service settings, not workflow-file changes.
The existing source-style and diagnostic-coverage checks remain blocking; the
migration does not waive failures already present in the source tree.

Disabled external framework integrations and obsolete Arch Linux, coverage-upload,
historical-binary and OSS-Fuzz jobs are not scheduled by the new workflows.
Their standalone tools remain available where applicable. The benchmark downloader
still reads historical CircleCI artifacts; it is not used by the Actions pipeline.

Writing and Running Syntax Tests
--------------------------------

Syntax tests check that the compiler generates the correct error messages for invalid code
and properly accepts valid code.
They are stored in individual files inside the ``tests/libhyperion/syntaxTests`` folder.
These files must contain annotations, stating the expected result(s) of the respective test.
The test suite compiles and checks them against the given expectations.

For example: ``./test/libhyperion/syntaxTests/double_stateVariable_declaration.hyp``

.. code-block:: hyperion

    contract test {
        uint256 variable;
        uint128 variable;
    }
    // ----
    // DeclarationError: (36-52): Identifier already declared.

A syntax test must contain at least the contract under test itself, followed by the separator ``// ----``. The comments that follow the separator are used to describe the
expected compiler errors or warnings. The number range denotes the location in the source where the error occurred.
If you want the contract to compile without any errors or warning you can leave
out the separator and the comments that follow it.

In the above example, the state variable ``variable`` was declared twice, which is not allowed. This results in a ``DeclarationError`` stating that the identifier was already declared.

The ``ihyptest`` tool is used for these tests and you can find it under ``./build/test/tools/``. It is an interactive tool which allows
editing of failing contracts using your preferred text editor. Let's try to break this test by removing the second declaration of ``variable``:

.. code-block:: hyperion

    contract test {
        uint256 variable;
    }
    // ----
    // DeclarationError: (36-52): Identifier already declared.

Running ``./build/test/tools/ihyptest`` again results in a test failure:

.. code-block:: text

    syntaxTests/double_stateVariable_declaration.hyp: FAIL
        Contract:
            contract test {
                uint256 variable;
            }

        Expected result:
            DeclarationError: (36-52): Identifier already declared.
        Obtained result:
            Success


``ihyptest`` prints the expected result next to the obtained result, and also
provides a way to edit, update or skip the current contract file, or quit the application.

It offers several options for failing tests:

- ``edit``: ``ihyptest`` tries to open the contract in an editor so you can adjust it. It either uses the editor given on the command-line (as ``ihyptest --editor /path/to/editor``), in the environment variable ``EDITOR`` or just ``/usr/bin/editor`` (in that order).
- ``update``: Updates the expectations for contract under test. This updates the annotations by removing unmet expectations and adding missing expectations. The test is then run again.
- ``skip``: Skips the execution of this particular test.
- ``quit``: Quits ``ihyptest``.

All of these options apply to the current contract, except ``quit`` which stops the entire testing process.

Automatically updating the test above changes it to

.. code-block:: hyperion

    contract test {
        uint256 variable;
    }
    // ----

and re-run the test. It now passes again:

.. code-block:: text

    Re-running test case...
    syntaxTests/double_stateVariable_declaration.hyp: OK


.. note::

    Choose a name for the contract file that explains what it tests, e.g. ``double_variable_declaration.hyp``.
    Do not put more than one contract into a single file, unless you are testing inheritance or cross-contract calls.
    Each file should test one aspect of your new feature.

Command-line Tests
------------------

Our suite of end-to-end command-line tests checks the behaviour of the compiler binary as a whole
in various scenarios.
These tests are located in `test/cmdlineTests/ <https://github.com/theQRL/hyperion/tree/develop/test/cmdlineTests>`_,
one per subdirectory, and can be executed using the ``cmdlineTests.sh`` script.

By default the script runs all available tests.
You can also provide one or more `file name patterns <https://www.gnu.org/software/bash/manual/bash.html#Filename-Expansion>`_,
in which case only the tests matching at least one pattern will be executed.
It is also possible to exclude files matching a specific pattern by prefixing it with ``--exclude``.

By default the script assumes that a ``hypc`` binary is available inside the ``build/`` subdirectory
inside the working copy.
If you build the compiler outside of the source tree, you can use the ``HYPERION_BUILD_DIR`` environment
variable to specify a different location for the build directory.

Example:

.. code-block:: bash

    export HYPERION_BUILD_DIR=~/hyperion/build/
    test/cmdlineTests.sh "standard_*" "*_yul_*" --exclude "standard_yul_*"

The commands above will run tests from directories starting with ``test/cmdlineTests/standard_`` and
subdirectories of ``test/cmdlineTests/`` that have ``_yul_`` somewhere in the name,
but no test whose name starts with ``standard_yul_`` will be executed.
It will also assume that the file ``hyperion/build/hypc/hypc`` inside your home directory is the
compiler binary (unless you are on Windows -- then ``hyperion/build/hypc/Release/hypc.exe``).

There are several kinds of command-line tests:

- *Standard JSON test*: contains at least an ``input.json`` file.
  In general may contain:

    - ``input.json``: input file to be passed to the ``--standard-json`` option on the command line.
    - ``output.json``: expected Standard JSON output.
    - ``args``: extra command-line arguments passed to ``hypc``.

- *CLI test*: contains at least an ``input.*`` file (other than ``input.json``).
  In general may contain:

    - ``input.*``: a single input file, whose name will be supplied to ``hypc`` on the command line.
      Usually ``input.hyp`` or ``input.yul``.
    - ``args``: extra command-line arguments passed to ``hypc``.
    - ``stdin``: content to be passed to ``hypc`` via standard input.
    - ``output``: expected content of the standard output.
    - ``err``: expected content of the standard error output.
    - ``exit``: expected exit code. If not provided, zero is expected.

- *Script test*: contains a ``test.*`` file.
  In general may contain:

    - ``test.*``: a single script to run, usually ``test.sh`` or ``test.py``.
      The script must be executable.

Running the Fuzzer via AFL
==========================

Fuzzing is a technique that runs programs on more or less random inputs to find exceptional execution
states (segmentation faults, exceptions, etc). Modern fuzzers are clever and run a directed search
inside the input. We have a specialized binary called ``hypfuzzer`` which takes source code as input
and fails whenever it encounters an internal compiler error, segmentation fault or similar, but
does not fail if e.g., the code contains an error. This way, fuzzing tools can find internal problems in the compiler.

We mainly use `AFL <https://lcamtuf.coredump.cx/afl/>`_ for fuzzing. You need to download and
install the AFL packages from your repositories (afl, afl-clang) or build them manually.
Next, build Hyperion (or just the ``hypfuzzer`` binary) with AFL as your compiler:

.. code-block:: bash

    cd build
    # if needed
    make clean
    cmake .. -DCMAKE_C_COMPILER=path/to/afl-gcc -DCMAKE_CXX_COMPILER=path/to/afl-g++
    make hypfuzzer

At this stage, you should be able to see a message similar to the following:

.. code-block:: text

    Scanning dependencies of target hypfuzzer
    [ 98%] Building CXX object test/tools/CMakeFiles/hypfuzzer.dir/fuzzer.cpp.o
    afl-cc 2.52b by <lcamtuf@google.com>
    afl-as 2.52b by <lcamtuf@google.com>
    [+] Instrumented 1949 locations (64-bit, non-hardened mode, ratio 100%).
    [100%] Linking CXX executable hypfuzzer

If the instrumentation messages did not appear, try switching the cmake flags pointing to AFL's clang binaries:

.. code-block:: bash

    # if previously failed
    make clean
    cmake .. -DCMAKE_C_COMPILER=path/to/afl-clang -DCMAKE_CXX_COMPILER=path/to/afl-clang++
    make hypfuzzer

Otherwise, upon execution the fuzzer halts with an error saying binary is not instrumented:

.. code-block:: text

    afl-fuzz 2.52b by <lcamtuf@google.com>
    ... (truncated messages)
    [*] Validating target binary...

    [-] Looks like the target binary is not instrumented! The fuzzer depends on
        compile-time instrumentation to isolate interesting test cases while
        mutating the input data. For more information, and for tips on how to
        instrument binaries, please see /usr/share/doc/afl-doc/docs/README.

        When source code is not available, you may be able to leverage QEMU
        mode support. Consult the README for tips on how to enable this.
        (It is also possible to use afl-fuzz as a traditional, "dumb" fuzzer.
        For that, you can use the -n option - but expect much worse results.)

    [-] PROGRAM ABORT : No instrumentation detected
             Location : check_binary(), afl-fuzz.c:6920


Next, you need some example source files. This makes it much easier for the fuzzer
to find errors. You can either copy some files from the syntax tests or extract test files
from the documentation or the other tests:

.. code-block:: bash

    mkdir /tmp/test_cases
    cd /tmp/test_cases
    # extract from tests:
    path/to/hyperion/scripts/isolate_tests.py path/to/hyperion/test/libhyperion/HyperionEndToEndTest.cpp
    # extract from documentation:
    path/to/hyperion/scripts/isolate_tests.py path/to/hyperion/docs

The AFL documentation states that the corpus (the initial input files) should not be
too large. The files themselves should not be larger than 1 kB and there should be
at most one input file per functionality, so better start with a small number of.
There is also a tool called ``afl-cmin`` that can trim input files
that result in similar behavior of the binary.

Now run the fuzzer (the ``-m`` extends the size of memory to 60 MB):

.. code-block:: bash

    afl-fuzz -m 60 -i /tmp/test_cases -o /tmp/fuzzer_reports -- /path/to/hypfuzzer

The fuzzer creates source files that lead to failures in ``/tmp/fuzzer_reports``.
Often it finds many similar source files that produce the same error. You can
use the tool ``scripts/uniqueErrors.sh`` to filter out the unique errors.

Whiskers
========

*Whiskers* is a string templating system similar to `Mustache <https://mustache.github.io>`_. It is used by the
compiler in various places to aid readability, and thus maintainability and verifiability, of the code.

The syntax comes with a substantial difference to Mustache. The template markers ``{{`` and ``}}`` are
replaced by ``<`` and ``>`` in order to aid parsing and avoid conflicts with :ref:`yul`
(The symbols ``<`` and ``>`` are invalid in inline assembly, while ``{`` and ``}`` are used to delimit blocks).
Another limitation is that lists are only resolved one depth and they do not recurse. This may change in the future.

A rough specification is the following:

Any occurrence of ``<name>`` is replaced by the string-value of the supplied variable ``name`` without any
escaping and without iterated replacements. An area can be delimited by ``<#name>...</name>``. It is replaced
by as many concatenations of its contents as there were sets of variables supplied to the template system,
each time replacing any ``<inner>`` items by their respective value. Top-level variables can also be used
inside such areas.

There are also conditionals of the form ``<?name>...<!name>...</name>``, where template replacements
continue recursively either in the first or the second segment depending on the value of the boolean
parameter ``name``. If ``<?+name>...<!+name>...</+name>`` is used, then the check is whether
the string parameter ``name`` is non-empty.

.. _documentation-style:

Documentation Style Guide
=========================

In the following section you find style recommendations specifically focusing on documentation
contributions to Hyperion.

English Language
----------------

Use International English, unless using project or brand names. Try to reduce the usage of
local slang and references, making your language as clear to all readers as possible.
Below are some references to help:

* `Simplified technical English <https://en.wikipedia.org/wiki/Simplified_Technical_English>`_
* `International English <https://en.wikipedia.org/wiki/International_English>`_

.. note::

    While the official Hyperion documentation is written in English, there are community contributed :ref:`translations`
    in other languages available. Please refer to the Hyperion documentation community for information on how to
    contribute to the community translations.

Title Case for Headings
-----------------------

Use `title case <https://titlecase.com>`_ for headings. This means capitalise all principal words in
titles, but not articles, conjunctions, and prepositions unless they start the
title.

For example, the following are all correct:

* Title Case for Headings.
* For Headings Use Title Case.
* Local and State Variable Names.
* Order of Layout.

Expand Contractions
-------------------

Use expanded contractions for words, for example:

* "Do not" instead of "Don't".
* "Can not" instead of "Can't".

Active and Passive Voice
------------------------

Active voice is typically recommended for tutorial style documentation as it
helps the reader understand who or what is performing a task. However, as the
Hyperion documentation is a mixture of tutorials and reference content, passive
voice is sometimes more applicable.

As a summary:

* Use passive voice for technical reference, for example language definition and internals of the Quantum Resistant VM.
* Use active voice when describing recommendations on how to apply an aspect of Hyperion.

For example, the below is in passive voice as it specifies an aspect of Hyperion:

  Functions can be declared ``pure`` in which case they promise not to read
  from or modify the state.

For example, the below is in active voice as it discusses an application of Hyperion:

  When invoking the compiler, you can specify how to discover the first element
  of a path, and also path prefix remappings.

Common Terms
------------

* "Function parameters" and "return variables", not input and output parameters.

Code Examples
-------------

A CI process tests all code block formatted code examples that begin with ``pragma hyperion``, ``contract``, ``library``
or ``interface`` using the ``./test/cmdlineTests.sh`` script when you create a PR. If you are adding new code examples,
ensure they work and pass tests before creating the PR.

Ensure that all code examples begin with a ``pragma`` version that spans the largest where the contract code is valid.
For example ``pragma hyperion >=0.1.0 <0.2.0;``.

Running Documentation Tests
---------------------------

Make sure your contributions pass our documentation tests by running ``./docs/docs.sh`` that installs dependencies
needed for documentation and checks for any problems such as broken links or syntax issues.

.. _hyperion_language_design:

Hyperion Language Design
========================

To actively get involved in the language design process and to share your ideas concerning the future of Hyperion,
please join the `Hyperion issue tracker <https://github.com/theQRL/hyperion/issues>`_.

The issue tracker serves as the place to propose and discuss new language features and their implementation in
the early stages of ideation or modifications of existing features.

As soon as proposals get more tangible, their
implementation will also be discussed in the `Hyperion GitHub repository <https://github.com/theQRL/hyperion>`_
in the form of issues.

In addition to the forum and issue discussions, we regularly host language design discussion calls in which selected
topics, issues or feature implementations are debated in detail. The invitation to those calls is shared via the forum.

We are also sharing feedback surveys and other content that is relevant to language design in the forum.

If you want to know where the team is standing in terms or implementing new features, you can follow the implementation status in the `Hyperion Github project <https://github.com/theQRL/hyperion/projects/43>`_.
Issues in the design backlog need further specification and will either be discussed in a language design call or in a regular team call. You can
see the upcoming changes for the next breaking release by changing from the default branch (`develop`) to the `breaking branch <https://github.com/theQRL/hyperion/tree/breaking>`_.

For ad-hoc cases and questions, you can reach out to us via the `Hyperion-dev Gitter channel <https://gitter.im/theQRL/hyperion-dev>`_ — a
dedicated chatroom for conversations around the Hyperion compiler and language development.

We are happy to hear your thoughts on how we can improve the language design process to be even more collaborative and transparent.
