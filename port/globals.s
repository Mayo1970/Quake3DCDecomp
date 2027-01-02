! Data that no unit defines: the module markers around ov.c's library handle, and data the matching build
! copies from the disc. The modem images come from the user's own Q3_USA.BIN.

        .section .entry.first, "aw"
        .ascii  "Lib Handle Start"

        .section .entry.last, "aw"
        .space  16
        .ascii  "Lib Handle End  "

        .section .data.port, "aw"
        .balign 4
        .global _kmiFlowCTRLObject
_kmiFlowCTRLObject:
        .long   0
        .global _gInternalError
_gInternalError:
        .long   0
        .global __mp_SemaphoreAddress
__mp_SemaphoreAddress:
        .long   semaphore

        .balign 32
        .global _kmy_zero_block
_kmy_zero_block:
        .space  32
! kdapi.c uses the semaphore through the uncached mirror, so no cached data may share its line.
semaphore:
        .space  32

        .section .data.modem, "aw"
        .balign 4
        .global _DspImage
_DspImage:
        .incbin "orig/QUAKE3/Q3_USA.BIN", 0xff9f4, 28588
        .global _CountryImage
_CountryImage:
        .incbin "orig/QUAKE3/Q3_USA.BIN", 0x1069a0, 4840
