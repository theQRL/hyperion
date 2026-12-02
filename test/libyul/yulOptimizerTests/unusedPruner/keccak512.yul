{
    // Both are removed: the hash reads memory and has no other effect.
    let a := keccak512(0, 0x40)
    pop(keccak512(calldataload(0), 0x40))
}
// ----
// step: unusedPruner
//
// { { } }
