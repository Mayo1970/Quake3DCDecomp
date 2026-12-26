! The exception vectors of the port. syIntInit copies _port_crash_vector to _port_crash_vector_last to VBR + 0x100
! and VBR + 0x400. Adapted from engine/dc/crash.s of the Jet Set Radio project, MIT, see LICENSE.sonic-adventure.

        .section .bss.port_crash_stack, "aw", @nobits
        .balign 32
        .space  4096
.Lstack_top:

        .section .text.port_crash_vector, "ax", @progbits
        .balign 4
        .global _port_crash_vector
        .global _port_crash_vector_last
! The old stack may be the fault, so R15 changes first; SGR keeps its old value.
_port_crash_vector:
        mov.l   .Lstack,r15
! The order of syIntMasterISR, so crash.c reads both frames the same way.
        stc.l   ssr,@-r15
        stc.l   spc,@-r15
        sts.l   pr,@-r15
        stc.l   gbr,@-r15
        stc.l   vbr,@-r15
        sts.l   mach,@-r15
        sts.l   macl,@-r15
        mov.l   r14,@-r15
        mov.l   r13,@-r15
        mov.l   r12,@-r15
        mov.l   r11,@-r15
        mov.l   r10,@-r15
        mov.l   r9,@-r15
        mov.l   r8,@-r15
        mov.l   r7,@-r15
        mov.l   r6,@-r15
        mov.l   r5,@-r15
        mov.l   r4,@-r15
        mov.l   r3,@-r15
        mov.l   r2,@-r15
        mov.l   r1,@-r15
        mov.l   r0,@-r15
        stc.l   sr,@-r15
! Clear SR.FD, or the FPU registers cannot be read. SR.BL stays set.
        stc     sr,r0
        mov.l   .Lfpu_on,r1
        and     r1,r0
        ldc     r0,sr
        sts.l   fpul,@-r15
        sts.l   fpscr,@-r15
        mov     #4,r0
        shll16  r0
        lds     r0,fpscr
        mov.l   _port_crash_vector_last,r0
        jmp     @r0
        mov     r15,r4
        .balign 4
.Lstack:  .long .Lstack_top
.Lfpu_on: .long 0xffff7fff
_port_crash_vector_last:
        .long   _port_crash_exception
