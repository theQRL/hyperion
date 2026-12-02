{
    // The slot of a mapping value, a hash of two words: it is not evaluated.
    mstore(0, 5)
    mstore(0x40, 1)
    let a := keccak512(0, 0x80)
    sstore(a, 2)
}
// ----
// step: loadResolver
//
// {
//     {
//         let _1 := 5
//         let _2 := 0
//         mstore(_2, _1)
//         mstore(0x40, 1)
//         sstore(keccak512(_2, 0x80), 2)
//     }
// }
