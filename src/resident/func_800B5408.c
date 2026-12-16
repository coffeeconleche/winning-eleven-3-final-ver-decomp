#include "common.h"

/* Native 32-byte aggregate views, not recovered SDK or gameplay types. The
 * word view retains the original three/three/two grouped read/store order. */
typedef union MatrixView {
    struct {
        s16 m[3][3];
        s16 unused;
        s32 t[3];
    } narrow;
    u32 words[8];
} MatrixView;

typedef struct InputView {
    s32 x, y, z;
    u8 r, g, b;
} InputView;

extern MatrixView D_800F0EC0;
/* Only the consumed call-site arguments and results are represented. */
extern void func_800B5924();
extern void func_800B58C0();
extern s32 func_800B1128();

/* The six comment-only identities are explicit maspsx division-lookahead
 * boundaries. They emit no instructions or accesses, and retain all native
 * divide guards. Their quotient inputs are initialized. The two high values
 * observe the real /255 reciprocal prefix so its LUI can precede the boundary;
 * this is measured tool compatibility, not a historical assembler claim. */
s32 func_800B5408(s32 mode, InputView *p)
{
    MatrixView first, second;
    s32 r = p->r, g = p->g, b = p->b;
    s32 length;

    __asm__("" : : "r"(r));
    {
        register u32 a __asm__("$2");
        register u32 b __asm__("$3");
        register u32 c __asm__("$4");

        a = D_800F0EC0.words[0];
        b = D_800F0EC0.words[1];
        c = D_800F0EC0.words[2];
        first.words[0] = a;
        first.words[1] = b;
        first.words[2] = c;
        __asm__("" : : "m"(first.words[0]));
        a = D_800F0EC0.words[3];
        b = D_800F0EC0.words[4];
        c = D_800F0EC0.words[5];
        first.words[3] = a;
        first.words[4] = b;
        first.words[5] = c;
        __asm__("" : : "m"(first.words[3]));
        a = D_800F0EC0.words[6];
        b = D_800F0EC0.words[7];
        first.words[6] = a;
        first.words[7] = b;
        __asm__("" : : "m"(first.words[6]));
    }
    func_800B5924(&second);
    length = func_800B1128((u32)p->x * p->x + (u32)p->y * p->y + (u32)p->z * p->z);
    if (length == 0)
        return -1;

    switch (mode) {
    case 0:
    {
        register u32 high __asm__("$5") = 0x80800000;
        {
            s32 q = (s32)((0U - (u32)p->x) << 12) / length;
            __asm__("# quotient observation" : "=r"(q) : "0"(q), "r"(high));
            first.narrow.m[0][0] = q;
        }
        {
            s32 q = (s32)((0U - (u32)p->y) << 12) / length;
            __asm__("# quotient observation" : "=r"(q) : "0"(q));
            first.narrow.m[0][1] = q;
        }
        first.narrow.m[0][2] = (s32)((0U - (u32)p->z) << 12) / length;
        second.narrow.m[0][0] = (r << 12) / 255;
        second.narrow.m[1][0] = (g << 12) / 255;
        second.narrow.m[2][0] = (b << 12) / 255;
        break;
    }
    case 1:
        {
            s32 q = (s32)((0U - (u32)p->x) << 12) / length;
            __asm__("# quotient observation" : "=r"(q) : "0"(q));
            first.narrow.m[1][0] = q;
        }
        {
            s32 q = (s32)((0U - (u32)p->y) << 12) / length;
            __asm__("# quotient observation" : "=r"(q) : "0"(q));
            first.narrow.m[1][1] = q;
        }
        first.narrow.m[1][2] = (s32)((0U - (u32)p->z) << 12) / length;
        second.narrow.m[0][1] = (r << 12) / 255;
        second.narrow.m[1][1] = (g << 12) / 255;
        second.narrow.m[2][1] = (b << 12) / 255;
        break;
    case 2:
    {
        register u32 high __asm__("$5") = 0x80800000;
        {
            s32 q = (s32)((0U - (u32)p->x) << 12) / length;
            __asm__("# quotient observation" : "=r"(q) : "0"(q), "r"(high));
            first.narrow.m[2][0] = q;
        }
        {
            s32 q = (s32)((0U - (u32)p->y) << 12) / length;
            __asm__("# quotient observation" : "=r"(q) : "0"(q));
            first.narrow.m[2][1] = q;
        }
        first.narrow.m[2][2] = (s32)((0U - (u32)p->z) << 12) / length;
        second.narrow.m[0][2] = (r << 12) / 255;
        second.narrow.m[1][2] = (g << 12) / 255;
        second.narrow.m[2][2] = (b << 12) / 255;
        break;
    }
    }

    {
        register MatrixView *dest __asm__("$5") = &D_800F0EC0;
        register u32 a;
        register u32 b;
        register u32 c;

        __asm__("" : : "r"(dest));
        a = first.words[0];
        b = first.words[1];
        c = first.words[2];
        dest->words[0] = a;
        dest->words[1] = b;
        dest->words[2] = c;
        a = first.words[3];
        b = first.words[4];
        c = first.words[5];
        dest->words[3] = a;
        dest->words[4] = b;
        dest->words[5] = c;
        a = first.words[6];
        b = first.words[7];
        dest->words[6] = a;
        dest->words[7] = b;
        __asm__("" : : "m"(dest->words[6]));
    }
    func_800B58C0(&second);
    return 0;
}
