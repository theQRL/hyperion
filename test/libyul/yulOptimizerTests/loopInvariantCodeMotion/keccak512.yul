{
    let x := calldataload(0)
    for { let i := 0 } lt(i, 4) { i := add(i, 1) } {
        // Moved in front of the loop: nothing in the loop writes to memory.
        let h := keccak512(x, 0x40)
        sstore(i, h)
    }
}
// ----
// step: loopInvariantCodeMotion
//
// {
//     let x := calldataload(0)
//     let i := 0
//     let h := keccak512(x, 0x40)
//     for { } lt(i, 4) { i := add(i, 1) }
//     { sstore(i, h) }
// }
