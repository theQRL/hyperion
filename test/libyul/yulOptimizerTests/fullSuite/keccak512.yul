{
    // The same hash twice, of a mapping key that is not known at compile time.
    mstore(0, calldataload(0))
    mstore(0x40, 1)
    sstore(keccak512(0, 0x80), add(sload(keccak512(0, 0x80)), 1))
}
// ----
// step: fullSuite
//
// {
//     {
//         mstore(0, calldataload(0))
//         mstore(0x40, 1)
//         let _1 := keccak512(0, 0x80)
//         sstore(_1, add(sload(_1), 1))
//     }
// }
