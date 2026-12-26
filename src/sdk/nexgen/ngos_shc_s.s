! NexGen ngos_shc_s (hand-written): ngBSwap16 and ngBSwap32, under the names that their callers import.
! R11b member with only the assembler's tool id (A_SH); SHC emits no SWAP from C.
        .text
        .global _ngBSwap16
        .global _ngBSwap32

_ngBSwap16:
        rts
        swap.b  r4,r0

_ngBSwap32:
        swap.b  r4,r0
        swap.w  r0,r0
        rts
        swap.b  r0,r0
