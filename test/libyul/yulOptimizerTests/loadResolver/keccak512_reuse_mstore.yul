{
    let x := calldataload(0)
    let y := calldataload(0x40)
    let a := keccak512(x, y)
    sstore(a, 2)
    mstore(x, 1)
    // Kept: the range may have changed.
    let b := keccak512(x, y)
    sstore(b, 3)
}
// ----
// step: loadResolver
//
// {
//     {
//         let x := calldataload(0)
//         let y := calldataload(0x40)
//         sstore(keccak512(x, y), 2)
//         mstore(x, 1)
//         sstore(keccak512(x, y), 3)
//     }
// }
