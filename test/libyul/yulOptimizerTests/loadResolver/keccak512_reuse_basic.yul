{
    let x := calldataload(0)
    let y := calldataload(0x40)
    let a := keccak512(x, y)
    sstore(a, 2)
    // Replaced by `a`: memory has not changed.
    let b := keccak512(x, y)
    sstore(b, 3)
}
// ----
// step: loadResolver
//
// {
//     {
//         let x := calldataload(0)
//         let a := keccak512(x, calldataload(0x40))
//         sstore(a, 2)
//         sstore(a, 3)
//     }
// }
