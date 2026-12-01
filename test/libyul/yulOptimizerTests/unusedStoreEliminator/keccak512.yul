{
    let x := calldataload(0)
    // Kept: keccak512 reads the two words.
    mstore(0, x)
    mstore(0x40, 1)
    sstore(keccak512(0, 0x80), 2)
    // Removed: nothing reads it before the end.
    mstore(0, 3)
}
// ----
// step: unusedStoreEliminator
//
// {
//     {
//         mstore(0, calldataload(0))
//         mstore(0x40, 1)
//         let _5 := 2
//         sstore(keccak512(0, 0x80), _5)
//         let _9 := 3
//         let _10 := 0
//     }
// }
