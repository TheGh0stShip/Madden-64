#ifndef FIXMUL_H
#define FIXMUL_H

/* 16.16 fixed-point multiply: (s32)(((s64)a * b) >> 16), always through $14/$15. */
#define FIXMUL(a, b) ({ \
    s32 _fm_r; \
    __asm__("mult %1,%2\n\tmfhi $14\n\tmflo $15\n\tsll $14,$14,16\n\tsrl $15,$15,16\n\tor %0,$14,$15" \
            : "=r"(_fm_r) : "r"(a), "r"(b) : "t6", "t7", "hi", "lo"); \
    _fm_r; \
})

/* 16.16 fixed-point multiply at 8.8 precision: (a >> 8) * (b >> 8), through $14/$15. */
#define FIXMUL8(a, b) ({ \
    s32 _fm_r; \
    __asm__("sra $14,%1,8\n\tsra $15,%2,8\n\tmult $14,$15\n\tmflo %0\n\tnop\n\tnop" \
            : "=r"(_fm_r) : "r"(a), "r"(b) : "t6", "t7", "hi", "lo"); \
    _fm_r; \
})

#endif
