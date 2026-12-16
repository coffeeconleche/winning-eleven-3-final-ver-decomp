#include "types.h"

/* Byte-only aggregates preserve the unaligned source and destination copies. */
typedef struct { u8 b[8]; } Block8;
typedef struct { u8 b[4]; } Block4;
extern Block8 D_80012348, D_80012350, D_80012358, D_80012360;
extern Block4 D_80012368, D_8001236C, D_80012370, D_80012374;
extern Block8 D_80012378, D_80012380, D_80012388, D_80012390;
extern u8 D_800C84A8[], D_800C84B0[], D_800C84D8[], D_800C84DC[], D_800C84E0[], D_800C84E8[];

void func_8005E634(u8 selector)
{
    Block8 a, b, c, d;
    Block4 e, f, g, h;
    Block8 i, j, k, l;
    u8 n;

    /* Snapshot all twelve fragments before applying the selected mapping. */
    a = D_80012348; b = D_80012350; c = D_80012358; d = D_80012360;
    e = D_80012368; f = D_8001236C; g = D_80012370; h = D_80012374;
    i = D_80012378; j = D_80012380; k = D_80012388; l = D_80012390;
    switch (selector) {
    case 0:
        for (n = 0; n < 8; n++) {
            D_800C84A8[n] = a.b[n]; D_800C84B0[n] = c.b[n];
            D_800C84E0[n] = i.b[n]; D_800C84E8[n] = k.b[n];
        }
        break;
    case 1:
        for (n = 0; n < 8; n++) {
            D_800C84A8[n] = b.b[n]; D_800C84B0[n] = d.b[n];
            D_800C84E0[n] = j.b[n]; D_800C84E8[n] = l.b[n];
        }
        break;
    case 2:
        for (n = 0; n < 4; n++) {
            D_800C84D8[n] = f.b[n]; D_800C84DC[n] = h.b[n];
        }
        break;
    case 3:
        for (n = 0; n < 4; n++) {
            D_800C84D8[n] = e.b[n]; D_800C84DC[n] = g.b[n];
        }
        break;
    }
}
