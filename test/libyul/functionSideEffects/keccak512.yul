{
    function a() -> x { x := keccak512(0, 0x40) }
    function f() -> x { x := a() }
}
// ----
// : movable, movable apart from effects, can be removed, can be removed if no msize
// a: movable apart from effects, can be removed if no msize, reads memory
// f: movable apart from effects, can be removed if no msize, reads memory
