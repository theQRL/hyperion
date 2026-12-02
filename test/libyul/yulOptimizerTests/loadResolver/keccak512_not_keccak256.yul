{
    let x := calldataload(0)
    let y := calldataload(0x40)
    let a := keccak256(x, y)
    // Not replaced by `a`: it is another hash of the same range.
    let b := keccak512(x, y)
    // These two are replaced, each by the result of its own function.
    let c := keccak256(x, y)
    let d := keccak512(x, y)
    sstore(a, b)
    sstore(c, d)
}
// ----
// step: loadResolver
//
// {
//     {
//         let x := calldataload(0)
//         let y := calldataload(0x40)
//         let a := keccak256(x, y)
//         let b := keccak512(x, y)
//         let c := a
//         let d := b
//         sstore(a, b)
//         sstore(c, d)
//     }
// }
