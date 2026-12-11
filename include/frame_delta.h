#ifndef FRAME_DELTA_H
#define FRAME_DELTA_H

/*
 * Per-frame elapsed-retrace delta, written once per frame by the main game
 * thread's pacing loop and read by timers across the resident image and all
 * overlays. It is declared volatile at source level for every reader
 * (agent 13 audit: consistent with all credited readers, not per-function
 * codegen steering). Spelled without the u16 typedef so units that define
 * their own basic types can include it.
 */
extern volatile unsigned short D_8008A5B4; /* u16 */

#endif
