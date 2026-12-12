#include "types.h"

extern s16 D_80088710;
extern s16 D_800892B2;
extern s16 (*D_8006B8C8[])(s16, s16);

s16 func_800DDC20(u8 **pp);
s16 func_800DDD10(s16 arg0, s16 arg1);

u8 func_800DF0C4(u8 *p) {
    u8 *stack[10];
    u8 done;
    u8 depth;
    s32 op;
    u8 *base;
    u8 *q;
    u8 *r;
    s16 n;
    s16 i;
    s16 a;
    s16 b;
    s16 off;
    s32 idx;
    s32 c;
    s32 hi;
    u8 **pp;

    done = 0;
    depth = 0;
    do {
        p++;
        op = p[-1];
        switch (op & 0xF0) {
        case 0x00:
            for (;;) {
                if (depth == 0) { done = 3; break; }
                depth--;
                q = stack[depth];
                if (p < q) {
                    p = q - 1;
                    break;
                }
            }
            break;
        case 0x10:
            base = p;
            hi = *p++ << 8;
            c = *p++;
            n = op & 0xF;
            op = c | hi;
            if (n != 0) {
                do {
                    a = func_800DDC20(&p);
                    idx = *p++;
                    if (!D_8006B8C8[idx](a, func_800DDC20(&p))) {
                        p = base + (s16)op - 1;
                        goto next;
                    }
                } while (--n > 0);
            }
            break;
        case 0x20:
            base = p;
            pp = &p;
            /* Equivalent arms reproduce the target live ranges and branches. */
            if (depth) { op &= 0xF; } else if (D_800892B2) { op &= 0xF; } else { op &= 0xF; }
            idx = op;
            a = func_800DDC20(pp);
            stack[depth] = base + (*p++ << 8);
            stack[depth] += *p++;
            depth++;
            stack[depth] = base + (*p++ << 8);
            stack[depth] += *p++;
            i = 0;
            if (op != 0) do {
                base = p;
                p = base + 1;
                c = base[1];
                if ((c & 0xC0) == 0xC0) {
                    b = func_800DDD10(a, c & 0x3F) ? a : a + 1;
                    /* Equivalent arms preserve the target branch boundary. */
                    if (depth) { p++; } else { p++; }
                } else {
                    b = func_800DDC20(&p);
                }
                off = *p++ << 8;
                off += *p++;
                if (a == b) break;
                p = base + off;
            } while (++i < op);
            if (i == idx) {
                p = stack[depth] - 1;
            }
            break;
        case 0x30:
            /* Equivalent arms preserve the target branch boundary. */
            if (depth) { D_800892B2 = D_80088710 = op & 0xF; } else { D_800892B2 = D_80088710 = op & 0xF; }
            done = 4;
            break;
        case 0x40:
            D_800892B2 = *p;
            done = 1;
            break;
        case 0x50:
            D_800892B2 = *p++;
            D_800892B2 += *p << 8;
            done = 2;
            break;
        case 0x60:
            func_800DDC20(&p);
            p += 2;
            break;
        }
    next:;
    } while (!done);
    return done;
}
