#include "common.h"
#if defined(__mips__) && defined(_PSYQ)
#define BIND(r) __asm__(r)
/* The matching build addresses the actual R3000 frame. */
register u8 *guest_stack __asm__("$29");
#define KEEP(x) __asm__("" : "=r"(x) : "0"(x))
#define BARRIER() __asm__ __volatile__("" : : : "memory")
#define TAIL_USE(x,y) __asm__ __volatile__("" : : "r"(x), "r"(y))
#define SIGNED_WORD(x) ((s32)(x))
#define SIGNED_HALF(x) ((s16)(x))
#else
#define BIND(r)
#define KEEP(x) ((void)0)
#define BARRIER() ((void)0)
#define TAIL_USE(x,y) ((void)(x), (void)(y))
static s32 signed_word(u32 x) { return x <= 2147483647U ? (s32)x : -1 - (s32)~x; }
static s32 signed_half(u32 x) { x &= 65535U; return x <= 32767U ? (s32)x : -1 - (s32)(65535U ^ x); }
#define SIGNED_WORD(x) signed_word(x)
#define SIGNED_HALF(x) signed_half(x)
#endif
typedef struct { s32 x, y, z; } Vec;
typedef union { u32 w[8]; struct { s16 r[3][3]; s16 pad; Vec t; } v; } Matrix;
typedef struct { Vec a, b; s32 angle; void *extra; } Camera;
typedef struct { Vec points[2]; s32 angle; void *extra; } ScaledCamera;
extern Matrix D_800FF6B0, D_800FF708, D_800EF8F8;
/* Use the compiler's by-value temporaries for these wrapped operations. */
typedef struct { u32 bits; } WrappedWord;
static __inline__ u32 square(WrappedWord x) { return x.bits * x.bits; }
static __inline__ u32 shift12(WrappedWord x) { return x.bits << 12; }
static __inline__ u32 negate(WrappedWord x) { return 0U - x.bits; }
static __inline__ s32 narrow16(WrappedWord x) { return SIGNED_HALF(x.bits); }

extern void func_800B6588(Matrix *, s32);
extern void func_800B6378(Camera *, Vec *);
extern s32 func_800B1128(u32);
extern void func_800B5E48(Matrix *, s32, s32, s32);
extern void func_800B50F8(Matrix *, Matrix *);
extern void func_800B4E48(Matrix *, Vec *, Vec *);
extern void func_800B67B8(void *, Matrix *);
extern void func_800B6548(Matrix *, Matrix *);
extern void func_800B4B94(Matrix *, Matrix *);

s32 func_800B5FA8(Camera *input_arg)
{
    register Camera *input BIND("$20") = input_arg;
    ScaledCamera pts;
    register Matrix *world BIND("$21") = &D_800FF6B0;
    register Matrix *rot;
    register s32 length;
    register s32 horizontal BIND("$17");
    s32 a, b;
    KEEP(input);
    BARRIER();
    {
        register Matrix *cp BIND("$5");
        register u32 x, y, z;
        cp = &D_800FF708;
        x = (*cp).w[0];
        y = (*cp).w[1];
        z = (*cp).w[2];
        world->w[0] = x;
        world->w[1] = y;
        world->w[2] = z;
        x = (*cp).w[3];
        y = (*cp).w[4];
        z = (*cp).w[5];
        world->w[3] = x;
        world->w[4] = y;
        world->w[5] = z;
        x = (*cp).w[6];
        y = (*cp).w[7];
        world->w[6] = x;
        world->w[7] = y;
    }
    func_800B6588(world, SIGNED_WORD(0U - (u32)input->angle));
    func_800B6378(input, pts.points);
    {
        register u32 xx BIND("$5"), yy BIND("$4"), zz BIND("$3");
        {
            register u32 left BIND("$2") = (u32)pts.points[1].x;
            register u32 right = (u32)pts.points[0].x;
            left -= right;
            xx = square((WrappedWord){left});
        }
        {
            register u32 left BIND("$2") = (u32)pts.points[1].y;
            register u32 right = (u32)pts.points[0].y;
            left -= right;
            yy = square((WrappedWord){left});
        }
        {
            register u32 left BIND("$2") = (u32)pts.points[1].z;
            register u32 right = (u32)pts.points[0].z;
            left -= right;
            zz = square((WrappedWord){left});
        }
        length = func_800B1128(xx + yy + zz);
    }
    if (length == 0) {
        return 1;
    }
    {
        register s32 left BIND("$3") = pts.points[0].y;
        register s32 right BIND("$2") = pts.points[1].y;
        register s32 delta BIND("$17");
        delta = SIGNED_WORD((u32)left - (u32)right);
        a = SIGNED_WORD((u32)delta << 12) / length;
    }
    a = SIGNED_WORD(negate((WrappedWord){(u32)a}));
    {
        register u32 xx BIND("$4");
        register u32 zz BIND("$3");
        {
            register u32 left BIND("$2") = (u32)pts.points[1].x;
            register u32 right = (u32)pts.points[0].x;
            left -= right;
            xx = square((WrappedWord){left});
        }
        {
            register u32 left BIND("$2") = (u32)pts.points[1].z;
            register u32 right = (u32)pts.points[0].z;
            left -= right;
            zz = square((WrappedWord){left});
        }
        horizontal = func_800B1128(xx + zz);
    }
    KEEP(horizontal);
    b = SIGNED_WORD(shift12((WrappedWord){(u32)horizontal})) / length;
    {
        Matrix tmp, inverted;
        rot = &tmp;
        func_800B5E48(rot, narrow16((WrappedWord){(u32)a}), narrow16((WrappedWord){(u32)b}), 120);
        func_800B50F8(world, rot);
        if (horizontal != 0) {
            register s32 denominator BIND("$18") = horizontal;
            register s32 delta BIND("$17");
            {
                register s32 left BIND("$3") = pts.points[1].x;
                register s32 right BIND("$2") = pts.points[0].x;
                delta = SIGNED_WORD((u32)left - (u32)right);
            }
            a = SIGNED_WORD((u32)delta << 12) / denominator;
            {
                register s32 left BIND("$3") = pts.points[1].z;
                register s32 right BIND("$2") = pts.points[0].z;
                delta = SIGNED_WORD((u32)left - (u32)right);
            }
            b = SIGNED_WORD((u32)delta << 12) / denominator;
            func_800B5E48(rot, narrow16((WrappedWord){negate((WrappedWord){(u32)a})}), narrow16((WrappedWord){(u32)b}), 121);
            func_800B50F8(world, rot);
        }
        {
#if defined(__mips__) && defined(_PSYQ)
            /* The fixed-point temporaries are dead here. Reuse their stack
             * space for the vector at the retail address in the 192-byte frame.
             */
#define TRANSLATION ((Vec *)(guest_stack + 0x90))
#else
            Vec vector;
#define TRANSLATION (&vector)
#endif
            register Vec *neg BIND("$17");
            register Matrix *callMatrix BIND("$4") = world;
            register s32 coord BIND("$2");
            KEEP(callMatrix);
            coord = input->a.x;
            KEEP(coord);
            neg = TRANSLATION;
            KEEP(neg);
            TRANSLATION->x = SIGNED_WORD(0U - (u32)coord);
            TRANSLATION->y = SIGNED_WORD(0U - (u32)input->a.y);
            TRANSLATION->z = SIGNED_WORD(0U - (u32)input->a.z);
            func_800B4E48(callMatrix, neg, &world->v.t);
            if (input->extra != 0) {
                /* The parent transform overwrites the earlier rotation matrix. */
                func_800B67B8(input->extra, rot);
                func_800B6548(rot, &inverted);
                func_800B4E48(&inverted, &tmp.v.t, neg);
                {
                    register Matrix *callWorld BIND("$4") = world;
                    register Matrix *callInverse BIND("$5") = &inverted;
                    register s32 x BIND("$2"), z BIND("$3");
                    TAIL_USE(callWorld, callInverse);
                    x = TRANSLATION->x;
                    z = TRANSLATION->z;
                    TAIL_USE(x, z);
                    inverted.v.t.x = SIGNED_WORD(0U - (u32)x);
                    x = TRANSLATION->y;
                    inverted.v.t.z = SIGNED_WORD(0U - (u32)z);
                    inverted.v.t.y = SIGNED_WORD(0U - (u32)x);
                    func_800B4B94(callWorld, callInverse);
                }
                {
                    register u32 x, y, z, w;
                    x = inverted.w[0];
                    y = inverted.w[1];
                    z = inverted.w[2];
                    w = inverted.w[3];
                    world->w[0] = x;
                    world->w[1] = y;
                    world->w[2] = z;
                    world->w[3] = w;
                    x = inverted.w[4];
                    y = inverted.w[5];
                    z = inverted.w[6];
                    w = inverted.w[7];
                    world->w[4] = x;
                    world->w[5] = y;
                    world->w[6] = z;
                    world->w[7] = w;
                }
            }
        }
    }
    {
        register Matrix *cp BIND("$5") = &D_800EF8F8;
        register u32 x BIND("$2"), y, z;
        KEEP(cp);
        x = world->w[0];
        y = world->w[1];
        z = world->w[2];
        (*cp).w[0] = x;
        (*cp).w[1] = y;
        (*cp).w[2] = z;
        x = world->w[3];
        y = world->w[4];
        z = world->w[5];
        (*cp).w[3] = x;
        (*cp).w[4] = y;
        (*cp).w[5] = z;
        x = world->w[6];
        y = world->w[7];
        (*cp).w[6] = x;
        (*cp).w[7] = y;
        TAIL_USE(x, y);
    }
#undef TRANSLATION
    return 0;
}
