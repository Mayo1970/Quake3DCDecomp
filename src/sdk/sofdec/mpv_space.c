/* CRI MPV: the empty parts of the decoder sections. Each macroblock decoder has its own 8 KB of PSGSFD02, and the
 * empty space before it decides its cache lines (the SDK reserves it in assembly). */
typedef unsigned char Uint8;

/* All of section PSGSFD01, which only has the size that mpvasec.s expects. */
const Uint8 mpv_empty_section[1582] = { 0 };

#pragma section I
const Uint8 mpv_before_i[7704] = { 0 };

#pragma section P
const Uint8 mpv_before_p[7284] = { 0 };

#pragma section B
const Uint8 mpv_before_b[6844] = { 0 };
