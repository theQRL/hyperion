{
    sstore(0, keccak512(calldataload(0), calldataload(0x40)))
}
// ----
// Assembly:
//     /* "source":56:60   */
//   0x40
//     /* "source":43:61   */
//   calldataload
//     /* "source":39:40   */
//   0x00
//     /* "source":26:41   */
//   calldataload
//     /* "source":16:62   */
//   keccak512
//     /* "source":13:14   */
//   0x00
//     /* "source":6:63   */
//   sstore
//     /* "source":0:65   */
//   stop
// Bytecode: 6040355f35215f5500
// Opcodes: PUSH1 0x40 CALLDATALOAD PUSH0 CALLDATALOAD KECCAK512 PUSH0 SSTORE STOP
// SourceMappings: 56:4:0:-:0;43:18;39:1;26:15;16:46;13:1;6:57;0:65
