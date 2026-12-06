### Unreleased

### 0.4.0 (2026-12-06)

Breaking Changes:
 * Code Generator: Derive the storage slot of a mapping value and of the data of a dynamic array, `bytes` or `string` with Keccak-512 instead of Keccak-256, as go-qrl's 512-bit state format requires of a compiler: `keccak512(h(k) . p)` and `keccak512(p)`, where the slot `p` is hashed as a 64-byte word and all 64 bytes of the hash are the slot, also as the `p` of a nested mapping or array. A `bytes` or `string` shorter than 64 bytes is kept in the slot `p` itself, as before. The storage layout of every contract with a mapping or a dynamic array changes: the same source reads and writes other slots than code compiled before, and a tool that computes such a slot off-chain has to use Keccak-512 too. Generated code needs a QRVM that has the `KECCAK512` opcode (`0x21`) and that keys storage by all 512 bits of a slot, which go-qrl does.
 * Code Generator: Generated code needs a QRVM that has the `MCOPY` opcode (EIP-5656, `0x5e`), which go-qrl has in Zond: the compiler uses it wherever it copies a range of memory. On a QRVM without the opcode such a copy is an invalid instruction.
 * Code Generator: Remove the run-time check that a derived storage slot lies below `2**256`, and its `Panic(0x32)` (CIPH-HYPERION-10). The chain keys storage by all 512 bits of a slot now, so a slot at or above `2**256` is no longer the slot of its low 256 bits, and slot arithmetic is modulo `2**512`. In inline assembly, `sload`, `sstore`, `tload` and `tstore` with keys that differ above bit 255 address two slots.
 * General: Derive function and error selectors and event topics with Keccak-512 instead of Keccak-256. The selector of a function or of an error is the first four bytes of the Keccak-512 hash of its signature. The first topic of a non-anonymous event is that hash itself, all 64 bytes of it, where it was a Keccak-256 hash followed by 32 zero bytes. The topic of an indexed event argument of a reference type (`string`, `bytes`, an array or a struct) or of an external function type is the Keccak-512 hash of its encoding, again all 64 bytes. Every selector and every such topic differs from the one earlier versions produce: also `type(I).interfaceId`, the selector of `Error(string)` (`0x2b24bd42`, was `0x08c379a0`) and the selector of `Panic(uint512)` (`0x137f82bd`, was `0xdf75fb3b`). Code compiled by this version and code compiled by an earlier one cannot call each other's functions by signature, do not catch each other's `Error` and `Panic`, and a tool that computes a selector or a topic off-chain has to use Keccak-512 too. Generated code that hashes an indexed argument needs a QRVM that has the `KECCAK512` opcode (`0x21`).
 * General: `abi.encodeWithSignature(signature, ...)` is equivalent to `abi.encodeWithSelector(bytes4(keccak512(bytes(signature))), ...)` now. Code that computes a selector itself as `bytes4(keccak256(...))` still compiles and gets a selector that no function has: use `keccak512`, or the member `selector`.
 * Inline Assembly and Yul: Reserve the identifier `clz`, which is a builtin function now. A variable or function of that name in an assembly block is a parser error.
 * Inline Assembly and Yul: Reserve the identifier `keccak512`, which is a builtin function now. A variable or function of that name in an assembly block is a parser error.
 * Inline Assembly and Yul: Reserve the identifier `mcopy`, which is a builtin function now. A variable or function of that name in an assembly block is a parser error.
 * Inline Assembly and Yul: Reserve the identifiers `tload` and `tstore`, which are builtin functions now. A variable or function of either name in an assembly block is a parser error.
 * Type System: The member `selector` of an event is `bytes64` instead of `bytes32`: it is the Keccak-512 hash of the event signature, which is the first topic of the event. Code that keeps it in a `bytes32` no longer compiles.
 * Type System: `<address>.codehash` is `bytes64` instead of `bytes32`. go-qrl keeps the Keccak-512 hash of the code of an account now, and `EXTCODEHASH` pushes all 64 bytes of it. The value no longer equals `keccak256(<address>.code)`. For an account that exists without code, it is the Keccak-512 hash of the empty string. For an account that does not exist, it is zero. Code compiled by an earlier version gets the first 32 bytes of the hash combined with the last 32 bytes by a bitwise OR on such a chain.
 * Type System: `block.prevrandao` is `uint512` instead of `uint256`. go-qrl's `prevRandao` is 64 bytes now, and `PREVRANDAO` pushes all of it. Code that keeps the value in a `uint256` no longer compiles; `uint256(block.prevrandao)` keeps the low 256 bits. Code compiled by an earlier version treats the value as a `uint256` although its upper 256 bits are set on such a chain.
 * Type System: `blockhash` returns `bytes64` instead of `bytes32`. go-qrl hashes a block with Keccak-512 now, and `BLOCKHASH` pushes all 64 bytes of the hash. Code that keeps a block hash in a `bytes32` no longer compiles; `bytes32(blockhash(n))` keeps the first 32 bytes. Code compiled by an earlier version gets the last 32 bytes of the hash on such a chain.

Language Features:
 * General: Add the global function `keccak512(bytes memory) returns (bytes64)` for the Keccak-512 hash of its argument, the hash go-qrl uses for the code hash of an account, for block hashes and for the state. As for `keccak256`, the hash of a string literal is computed at compile time. A declaration of that name shadows it.
 * Inline Assembly and Yul: Add the builtin function `clz` for the number of leading zero bits of a value (EIP-7939, opcode `CLZ` `0x1e`), which go-qrl has in Zond. The count is over the 512-bit word: it is 512 for zero and, for a value below `2**256`, 256 higher than on the EVM. It is allowed in a `pure` function.
 * Inline Assembly and Yul: Add the builtin function `keccak512(p, n)` for the Keccak-512 hash of a range of memory (opcode `KECCAK512` `0x21`), which go-qrl has in Zond. The hash is 64 bytes and fills the word, so it can be assigned to a `bytes64` variable as it is, where a `keccak256` hash has to be shifted for a `bytes32` one. It is allowed in a `pure` function.
 * Inline Assembly and Yul: Add the builtin function `mcopy` for copying from memory to memory (EIP-5656, opcode `MCOPY` `0x5e`), which go-qrl has in Zond. The two ranges may overlap. It is allowed in a `pure` function.
 * Inline Assembly and Yul: Add the builtin functions `tload` and `tstore` for transient storage (EIP-1153, opcodes `TLOAD` `0x5c` and `TSTORE` `0x5d`), which go-qrl has in Zond. `tload` needs `view` and `tstore` is not allowed in a `view` or `pure` function. The compiler warns on the first `tstore` of a compilation that transient storage outlives a call and should be cleared.

Compiler Features:
 * Code Generator: Use `MCOPY` instead of a loop of `MLOAD` and `MSTORE` to copy a range of memory, such as the content of a `bytes` or `string` value in ABI encoding and decoding. The copy still writes nothing behind the last word of the range it fills.
 * Gas Estimator: Know the constant cost of `CLZ`.
 * Gas Estimator: Know the constant cost of `TLOAD` and `TSTORE`.
 * Gas Estimator: Know the cost of `KECCAK512`: 60 gas and 12 gas for each 64-byte word hashed, twice the cost of `KECCAK256`.
 * Gas Estimator: Know the cost of `MCOPY`, which includes the growth of memory to the higher of its two ranges.
 * Optimizer: Do not move a `tload` over a write to transient storage or over a call that may write it, and never remove a `tstore`.
 * Optimizer: Evaluate `clz` of a constant at compile time.
 * Optimizer: Never remove an `mcopy`. A store to memory that an `mcopy` may read is kept, and one that it overwrites before anything reads it is removed.
 * Optimizer: Treat `keccak512` as `keccak256`: evaluate the hash of known memory content at compile time where that saves gas, reuse the result of an earlier call on unchanged memory, keep a store to memory that it may read and remove a call whose result is not used. The two functions are told apart, so the hash of one is never taken for the hash of the other.
 * SMTChecker: Model `block.prevrandao` as a 512-bit unsigned integer.
 * SMTChecker: Model `keccak512` as an uninterpreted function of its argument, as `shake256` is.
 * SMTChecker: Model the member `selector` of an event as the Keccak-512 hash of the event signature. It was modelled as a four-byte function selector, so an assertion about its value could be reported as violated although it holds.
 * Type Checker: Warn about a conversion of a `keccak256` hash to `bytes4`, as in `bytes4(keccak256("f(uint256)"))` and `bytes4(bytes32(keccak256(signature)))`. That was the selector of a function before selectors were derived with Keccak-512, and no function has it now. A hash that was first kept in a variable is not reported.

Bugfixes:
 * Yul IR Code Generation: Fix an internal compiler error ("Could not create stack layout after 1000 iterations") in code generation via IR without the optimizer for a function with a very long chain of calls that each take the result of the one before, such as a chain of about 500 member and index accesses. The limit on the steps of stack shuffling grows with the size of the stack now.
 * Yul IR Code Generation: Report an error for a function that needs more than the 1024 stack slots of the QRVM on its own. Such a function could only fail when it ran.

Build System:
 * CI: Build the documentation in a job of its own, from hash-pinned packages and with warnings as errors.
 * Documentation: Build the documentation with Sphinx 8 or later, on Python 3.12 or later, and render the grammar with `sphinx-syntax` in place of the deprecated `sphinx-a4doc`, which does not run on Python 3.13. The anchors of the grammar rules are kept.
 * Tests: Give the Yul interpreter a `prevrandao` of 64 bytes, the one of the test host. Its value had 65 bits, so nothing it ran saw the upper half of the word.
 * Tests: Give the test host transient storage. For that the imported QRVMC moves to the revision with the `get_transient_storage` and `set_transient_storage` Host methods, and the semantic tests of `tload` and `tstore` need a QRVM test engine that has `TLOAD` and `TSTORE`.
 * Tests: Hash a 64-byte RANDAO commitment in the test host's `depositroot` precompile, as go-qrl's precompile does now that the RANDAO hash onion is a SHA-512 chain, and check it against go-qrl's new test vectors. The documentation of `depositroot` gives the 64-byte commitment.
 * Tests: Keep the items of the `clz_gas` test alive while the gas meter refers to them. The address sanitizer run failed on the use of a temporary after its scope.
 * Tests: Limit seven SMTChecker tests to the targets they are about (`SMTTargets`). Their verdicts on other targets, such as an overflow next to the out-of-bounds access under test, changed whenever a constant in the encoding did, as with the Keccak-512 selectors.
 * Tests: Make the test host and the Yul interpreter key storage and transient storage by all 512 bits of a slot, as go-qrl does, instead of by its low 256 bits. The semantic tests need a QRVM test engine that does so too and that has `KECCAK512`: every test of a contract with a mapping or a dynamic storage array executes the opcode. The comments of the imported QRVMC follow that engine: a storage key is a whole 64-byte value, and block and code hashes are 64-byte Keccak-512 hashes.
 * Tests: Make the test host follow go-qrl in reporting a block hash of 64 bytes and the Keccak-512 hash of the code of an account, and in deriving the address of a `CREATE2` from the Keccak-512 hash of the init code. The Yul interpreter returns a hash of 64 bytes for `extcodehash` too.
 * Tests: Make the test host treat only the addresses of go-qrl's precompiles, `0x01` to `0x07`, as always warm, as go-qrl does. It did so for `0x08` and `0x09` too, which made the first access to either 2500 gas cheaper than on the chain.
 * Tests: Make the test host's `modexp` precompile follow go-qrl in failing a call whose base, exponent or modulus length exceeds 1024 bytes (EIP-7823) and in charging the gas of EIP-7883, and check it against go-qrl's updated test vectors.
 * Tests: Run the semantic tests on a QRVM test engine that has `CLZ`, which the tests of `clz` need. The imported QRVMC moves to the revision of that engine, in which only a comment differs.
 * Tests: Run the semantic tests on a QRVM test engine that has `MCOPY`. Every test of a contract that copies a range of memory needs it now, which is about one in nine.
 * Tests: Take a chain of 590 member and 590 index accesses, just below the recursion limit of the parser, through analysis, code generation and execution (500 of each via IR without the optimizer, where the stack of the QRVM is the limit).

### 0.3.1 (2026-11-13)

Breaking Changes:
 * Builtins: Widen all `addmod` and `mulmod` parameters and return values to `uint` (`uint512`). Narrower unsigned inputs widen implicitly; assigning the result to a narrower type requires an explicit conversion. Intermediate arithmetic remains exact even when it exceeds 512 bits.
 * Code Generator: Use `Panic(uint512)` with selector `0xdf75fb3b` for compiler-generated panics and `catch Panic`. The payload remains a 4-byte selector followed by a 64-byte code. Contracts compiled by 0.2.0 retain the `0x4e487b71` selector.
 * Type Checker: Reject a narrower fixed-size bytes value or a literal shorter than 64 bytes as the digest argument of `mldsa87verify`, also as a branch of a conditional, since the implicit conversion to `bytes64` would pad it with zero bytes on the right without any hint in the source. Pass a `bytes64` value, such as the result of `shake256`, or convert explicitly with `bytes64(...)` (CIPH-HYPERION-12).
 * Type System: Array and fixed-bytes indices, calldata slice bounds, allocation lengths and generated array getter indices accept full-word integers. `catch Panic(uint code)` binds a `uint512` code.
 * Type System: Bare `int` and `uint` now mean `int512` and `uint512`, the full QRVM word. Explicitly sized integers keep their declared widths. This changes ABI signatures, selectors and storage layouts containing bare integers.
 * Type System: Use full-word `uint` for call value and gas options, `msg.value` and account balances. Narrower unsigned inputs widen implicitly; narrowing message values or balances requires an explicit conversion.

Important Bugfixes:
 * Code Generator: Fix `delete` applied to an element of a `bytes` array in memory zeroing the whole 64-byte word starting at the element's location instead of only the element's byte, in the legacy code generator (upstream SOL-2026-5).
 * Code Generator: Fix clearing and copying of storage arrays that straddle the end of storage (slot `2**512 - 1`), which could make assignment, initialization, `delete`, `push()` and `pop()` skip some or all of the intended storage writes and leave old data behind, in both code generators (upstream SOL-2025-1).
 * Code Generator: Mask packed internal function pointers before testing for zero in the legacy pipeline, so calling an unset pointer reverts with `Panic(0x51)` even when a nonzero neighbour shares its storage slot (CIPH-HYPERION-7).
 * Yul Optimizer: Fix call graph cycle detection failing to classify some functions in intersecting recursive cycles as recursive, which let the IR code generator move their local variables to fixed memory offsets when working around stack-too-deep errors, so that recursive calls overwrote them (upstream SOL-2026-2).
 * Yul Optimizer: Fix knowledge about storage/memory address relations going stale in the `DataFlowAnalyzer` after a variable is reassigned in Yul, which could cause `LoadResolver` to replace loads with outdated values and `EqualStoreEliminator` to remove needed stores (upstream SOL-2026-7).
 * Yul Optimizer: Fix too few memory slots being reserved when moving local variables to memory to work around stack-too-deep errors in code containing mutually recursive functions, so that variables of two functions that can be live at the same time could get the same slot and overwrite each other (upstream SOL-2026-4).

Language Features:
 * Add the `shake256(bytes memory) returns (bytes64)` builtin, which computes a 64-byte SHAKE256 digest through the precompiled contract at address `6`, in both code generators and the SMTChecker.

Compiler Features:
 * SMTChecker: Model `shake256`, encoding its 64-byte result as two 256-bit halves so that Z3 can reconstruct CHC answers, and encode `xmssverify`, `shake256` and `mldsa87verify` only for contracts that reference them, which leaves the queries for every other contract unchanged.
 * Type Checker: Warn when an exponentiation or left shift with a literal base, which is computed in 256 bits, is converted to a wider integer type, as in `uint512 x = 2 ** n;` or `msg.value + (1 << n)`, where for `n >= 256` the exponentiation reverts and the shift is zero (CIPH-HYPERION-35).

Bugfixes:
 * Assembler: Print `data_` references in `--asm` output zero-padded like the data labels they refer to (CIPH-HYPERION-35).
 * C API: Make `hyperion_reset()` discard the state of a compilation that a JavaScript exception unwinding through the Emscripten build abandoned without running its destructors; until then every later `hyperion_compile()` failed with an internal error about another `CompilerStack`. The memory of the abandoned compilation is not reclaimed, since its destructors cannot be run safely afterwards; an embedder that can load a fresh module instance should prefer that (CIPH-HYPERION-16).
 * Code Generator: Check at run time that an element of a dynamic storage array, and an element or member of a static array or struct of at least `2**128` slots, lies below slot `2**256`, on element access, `push()`, `pop()`, `delete`, resizing and copying in both code generators, and revert with `Panic(0x32)` otherwise, since the chain keys storage by the low 256 bits of the slot and such an element would alias an unrelated slot (CIPH-HYPERION-10).
 * Code Generator: Clean narrowed and wrapped integer arguments when widening them for `addmod` and `mulmod` in the legacy code generator.
 * Code Generator: Clean narrowed and wrapped integer arguments when widening them for call value and gas options in the legacy code generator.
 * Code Generator: Convert `mldsa87verify` and `xmssverify` arguments in evaluation order in the IR code generator, so a storage `bytes` argument is copied to memory before later arguments can modify it, as the legacy code generator and the SMTChecker already do.
 * Code Generator: Copy each `depositroot` argument to memory right after evaluating it in both code generators, so a storage `bytes` argument that a later argument modifies is hashed with its original contents, as the SMTChecker models and as `mldsa87verify` and `xmssverify` already do (CIPH-HYPERION-11).
 * Code Generator: Decode the `xmssverify` result as `mldsa87verify` does, mapping only exactly 64 bytes of return data holding the value `1` to `true` instead of any non-zero word, and return `false` from `mldsa87verify` for arguments of the wrong length without calling the precompiled contract, which charged its full gas for the malformed frame (CIPH-HYPERION-15).
 * Code Generator: Fix constants read in both checked and `unchecked` contexts within one contract getting the checked or unchecked semantics of whichever read the IR code generator generated first, which could remove a required overflow panic or introduce a spurious one (CIPH-HYPERION-6).
 * Code Generator: Fix public getters of mappings cleaning the key as a `uint256` before hashing it in the legacy code generator, which truncated keys wider than 256 bits, including every `address`, so that the getter read a different slot than the contract's own code and returned the default value.
 * Code Generator: Read the 32-byte result of the `sha256` and `depositroot` precompiles and the 64-byte result of `shake256` as go-qrl returns them, and revert when a precompile returns data of another size, in both code generators.
 * Commandline Interface: Do not allow imports from the working directory by default when it is the root of the filesystem, which made every readable file importable when no base path was given (CIPH-HYPERION-20).
 * Commandline Interface: Report an assembly import error instead of crashing when a `tag` is the last item of a `.code` array in `--import-asm-json` input, and reject more than one input file for that option with a proper error instead of an internal assertion (CIPH-HYPERION-19).
 * Commandline Interface: Report stack too deep errors from the IR pipeline and from `--strict-assembly` as ordinary errors that point to the source location where the stack limit was hit, instead of printing diagnostic information meant for internal compiler errors and exiting with code 2.
 * Gas Estimator: Report infinite gas instead of an underestimate for `LOG` data lengths and call gas arguments that do not fit in 256 bits (CIPH-HYPERION-35).
 * Parser: Count every array suffix of a type and every member access, index access, call and call option of an expression against the recursion limit, by the depth they give the syntax tree, since the passes after the parser visit it recursively; such chains, including the ones read ahead to tell a declaration from an expression, were accepted at any length before and could exhaust the stack, or take cubic time in the length of a nested array type (CIPH-HYPERION-17).
 * Parser: Lower the recursion limit in the Emscripten build from 1200 to 256 guarded calls (about 50 nested parentheses or calls), because deeper nesting exhausts the JavaScript engine's stack long before the native limit is reached, and the resulting `RangeError` left the compiler unusable for the rest of the process (CIPH-HYPERION-16).
 * SMTChecker: Model message values and account balances as full-word integers.
 * Standard JSON Interface: Report stack too deep errors in Yul mode as errors with a source location instead of as internal compiler errors.
 * Yul Optimizer: Fix each bracketed part of a custom step sequence running at least twice even when the code size was already stable after its first round, so that nested brackets doubled the optimizer rounds per level (upstream 0.8.24, CIPH-HYPERION-18).
 * Yul Optimizer: Fix incorrect removal of `returndatacopy()` operations referencing a stale result of `returndatasize()` (CIPH-HYPERION-8).
 * Yul Optimizer: Limit the nesting depth of brackets in a custom step sequence to 3 levels, since every level can repeat its content up to 12 times (CIPH-HYPERION-18).

Build System:
 * Build with current Apple toolchains (Apple Clang 21, libc++ 22), Boost 1.88+ (Boost.Process v1 headers) and Boost 1.89+ (no compiled Boost.System library).
 * Emscripten: Set the wasm stack size to 5 MB explicitly (the default up to Emscripten 3.1.26, 64 KB from 3.1.27) and check the stack pointer on every assignment (`STACK_OVERFLOW_CHECK=2`), so that recursion which exhausts the stack aborts instead of corrupting memory (CIPH-HYPERION-16, CIPH-HYPERION-17). Export `stackSave` and `stackRestore`, which hypc-js uses to put the stack pointer back after an exception has unwound through the compiler.
 * Raise the macOS deployment target from 10.14 to 11.0, the lowest that libc++ 22 supports. The released `hypc-macos` binary requires macOS 11 or later.
 * Release `hypc-macos` as a universal binary that runs natively on Apple silicon and Intel Macs. Earlier releases were x86-64 only and needed Rosetta 2 on Apple silicon, which Apple supports for general use only through macOS 27. Build its Boost and jsoncpp libraries for the macOS 11.0 deployment target instead of the build machine's macOS version.
 * Tests: Check the test host's `mldsa87verify` and `xmssverify` precompiles against go-qrl's test vectors and its `shake256` precompile against vectors generated with go-qrl's implementation (CIPH-HYPERION-14).
 * Tests: Keep the full 64-byte topic of indexed `bytes33` to `bytes64` event parameters in the semantic test framework, mark exactly the seven dispatched precompiles as existing in the test host, return a 32-byte deposit root from it and make its `shake256` charge gas and refuse short calls as go-qrl does.
 * Tests: Make the test host's `depositroot` precompile pad and truncate its input like go-qrl instead of rejecting other lengths, implement the `modexp` precompile as go-qrl does, and check both against go-qrl's test vectors. A semantic test setting replaces the magic `shake256` input that made the host return a short output (CIPH-HYPERION-14).
 * Tests: Re-enable 47 Zond semantic regressions, extend dual-pipeline coverage, require explanations for single-pipeline fixtures, and report excluded tests as skipped. Add differential integer cleanup tests for every supported width and 512-bit opcode boundaries (CIPH-HYPERION-13).

### 0.2.0 (2026-10-19)

Breaking Changes:
 * ABI coder: Remove v1 support. All contracts use ABI coder v2; `pragma abicoder v1` is rejected.
 * QRVM: Use 512-bit (64-byte) VM words and 64-byte addresses.

Language Features:
 * Add the `xmssverify` and `mldsa87verify` builtins, which verify XMSS and ML-DSA-87 signatures through precompiles.

Bugfixes:
 * Test host: Verify real ML-DSA-87 signatures and reject weak public keys, matching go-qrl.
 * SMTChecker: Apply digest conversions to `bytes64` when modeling `mldsa87verify`, preventing incorrect proofs and errors on string literals.

Build System:
 * Publish a static Linux arm64 binary, `hypc-static-linux-arm`.

### 0.1.0 (2025-02-22)

 * Version number change only: the compiler is the same as 0.0.1.

### 0.0.2 (2025-02-21)

 * Version number change only: the compiler is the same as 0.0.1.

### 0.0.1 (2025-02-20)

 * First release, forked from Solidity 0.8.23 for the Zond QRVM.
