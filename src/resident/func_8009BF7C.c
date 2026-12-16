#include "common.h"

extern const u16 *D_800CADF0[];
extern const u8 D_800CB30C[];
extern const u8 D_800CB3DC[][4];
extern const u8 D_800CB3DD;
extern const u8 D_800CB3DE[][4];
extern const u8 D_800CB3DF;
extern u8 D_800E8208[], D_800F3568[];
extern void *func_800B19A8(void *, void *);
extern void *func_800B1C38(s32, void *);
extern void *func_800B1DD8(s32, void *);
extern void *func_800B1348(void *, void *);
extern void *func_800B11B8(void *, void *);
extern s32 *func_800B12C8(u8 *, u16 *, s32 *);
extern void func_800ADC04(u32 *, u32 *);

/* PsyQ-style GTE operations used to project the two vertex pairs. */
#define gte_SetRotMatrix(r0) __asm__ volatile(                              \
    "lw $12, 0(%0);" "lw $13, 4(%0);"                                       \
    "ctc2 $12, $0;" "ctc2 $13, $1;"                                         \
    "lw $12, 8(%0);" "lw $13, 12(%0);" "lw $14, 16(%0);"                    \
    "ctc2 $12, $2;" "ctc2 $13, $3;" "ctc2 $14, $4"                          \
    : : "r"(r0) : "$12", "$13", "$14")
#define gte_SetTransMatrix(r0) __asm__ volatile(                            \
    "lw $12, 20(%0);" "lw $13, 24(%0);" "ctc2 $12, $5;"                     \
    "lw $14, 28(%0);" "ctc2 $13, $6;" "ctc2 $14, $7"                        \
    : : "r"(r0) : "$12", "$13", "$14")
#define gte_ldv0(r0) __asm__ volatile(                                      \
    "lwc2 $0, 0(%0);" "lwc2 $1, 4(%0)" : : "r"(r0))
#define gte_rtps() __asm__ volatile("nop;" "nop;" "rtps")
#define gte_stsxy(r0) __asm__ volatile(                                     \
    "swc2 $14, 0(%0)" : : "r"(r0) : "memory")

#define gte_stotz4(out) __asm__ volatile(                                   \
    "mfc2 $12, $19;" "nop;" "sra $12, $12, 2;" "sw $12, 0(%0)"              \
    : : "r"(out) : "$12", "memory")
#define BIND(r) __asm__(r)
#define KEEP(x) __asm__("" : "=r"(x) : "0"(x))
#define USE(x) __asm__("" : : "r"(x))
#define BARRIER() __asm__ volatile("" : : : "memory")
#define H(p, o) (*(u16 *)((p) + (o)))
#define W(p, o) (*(u32 *)((p) + (o)))
#define WS(p, o) (*(s32 *)((p) + (o)))

#if defined(__mips__) && defined(_PSYQ) && __GNUC__ == 2
/* The shift instruction uses only the low five bits of its count. */
#define SHIFT_COUNT(n) (n)
#else
#define SHIFT_COUNT(n) ((n) & 31U)
#endif

/* The nonzero lanes reuse the preceding projected pair. A caller starting
 * partway through the group reads the existing PS1 stack contents. The
 * matching frame writes these same halfwords at the end of each iteration.
 */
register u8 *guest_stack BIND("$29");
#define PREVIOUS(offset) (*(volatile u16 *)(guest_stack + (offset)))

typedef union {
    u16 half;
    u8 byte;
    u32 word;
    u8 slot[8];
} FrameSlot;

/* Render eight consecutive packets using the pose-dependent cursor steps. */
void func_8009BF7C(s32 x, s32 y, s32 z, s32 mirrored, u8 *pose, s32 first)
{
    static void *const dispatch[] = {
        &&case0, &&case1, &&case2, &&case3, &&case4, &&case5, &&case6
    };
    struct {
        FrameSlot x, y, z, mirrored, first;
        FrameSlot previousX1, previousY1, previousX2, previousY2;
        FrameSlot dispatch;
    } spill;
    register const u8 *selectedPose BIND("$3") = pose;
    register u32 initial BIND("$9") = (u8)first;
    register s32 pattern BIND("$8") = -1;
    register u8 *scratch BIND("$19") = (u8 *)0x1F800000;
    register u32 phase BIND("$5");
    register s32 dist BIND("$2");
    register s32 narrowed BIND("$4");
    register s32 test BIND("$2");
    register s32 cursor BIND("$17");
    register u8 *matrix BIND("$20");
    register s32 i BIND("$21");
    register const u8 *vertices BIND("$22");
    register s32 selector;
    register s32 next BIND("$2");

    *(volatile u16 *)&spill.x.half = x;
    *(volatile u16 *)&spill.y.half = y;
    *(volatile u16 *)&spill.z.half = z;
    *(volatile u8 *)&spill.mirrored.byte = mirrored;
    BARRIER();
    /* Pick a cursor-step pattern from the distance to each pose center. */
    phase = *selectedPose;
    dist = 36 - phase;
    if (dist < 0) dist = -dist;
    spill.first.byte = initial;
    if (dist < 12) {
        dist = phase - 36;
        if (dist < 0) dist = -dist;
        narrowed = (s16)dist;
        if (narrowed >= 11) goto pattern0;
        if (phase == 40) goto pattern6;
        if (narrowed >= 10) goto pattern1;
        if (narrowed >= 9) goto pattern2;
        if (narrowed >= 8) goto pattern3;
        goto classify7;
    }
    dist = 63 - phase;
    if (dist < 0) dist = -dist;
    if (dist < 11) {
        dist = phase - 63;
        if (dist < 0) dist = -dist;
        narrowed = (s16)dist;
        if (narrowed >= 9) goto pattern0;
        if (narrowed >= 6) goto pattern1;
        goto classify4;
    }
    dist = 91 - phase;
    if (dist < 0) dist = -dist;
    if (dist < 12) {
        dist = phase - 91;
        if (dist < 0) dist = -dist;
        narrowed = (s16)dist;
        if (narrowed >= 11) goto pattern0;
        if (phase != 95) goto classify10;
pattern6:
        pattern = 6;
        goto draw;
classify10:
        if (narrowed >= 10) goto pattern1;
        if (narrowed >= 9) goto pattern2;
        if (narrowed < 8) goto classify7;
pattern3:
        pattern = 3;
        goto draw;
classify7:
        test = narrowed < 7;
        pattern = 5;
        if (!test) pattern = 4;
        goto draw;
    }
    dist = 8 - phase;
    if (dist < 0) dist = -dist;
    if (dist < 11) {
        dist = phase - 8;
        if (dist < 0) dist = -dist;
        narrowed = (s16)dist;
        if (narrowed >= 9) goto pattern0;
        if (narrowed < 6) goto classify4;
pattern1:
        pattern = 1;
        goto draw;
classify4:
        test = narrowed < 4;
        pattern = 3;
        if (test) goto draw;
pattern2:
        pattern = 2;
        goto draw;
    }
    dist = 109 - phase;
    if (dist < 0) dist = -dist;
    if (dist >= 2) goto draw;
pattern0:
    pattern = 0;
draw:
    i = 0;
    KEEP(scratch);
    {
        register u32 patternBits BIND("$2") = (u32)pattern << 16;
        register u32 tableOffset BIND("$9");
        KEEP(patternBits);
        selector = (s32)patternBits >> 16;
        tableOffset = (u32)selector * 4;
        KEEP(tableOffset);
        matrix = scratch + 0x104;
        cursor = *selectedPose;
        USE(cursor);

        vertices = D_800CB30C;
        *(volatile u32 *)&spill.dispatch.word = tableOffset;
    }
    KEEP(selector);
    do {
        register s32 number BIND("$23");
        register s32 lane BIND("$18");
        register const u16 *angles BIND("$5");
        register u8 *transformed BIND("$16");
        register u8 *packet BIND("$7");
        register s32 depth BIND("$5");
        register u8 *depthSlot BIND("$2");
        register u32 lookup BIND("$3");
        register s32 packetNumber BIND("$4");
        register u32 secondLaneBits BIND("$3");

        {
            register u32 start BIND("$9") = *(volatile u8 *)&spill.first.byte;
            register s32 sum BIND("$3");
            register u32 sumBits BIND("$2");
            register s32 index BIND("$4");
            register s32 rounded BIND("$2");
            USE(start);
            sum = i + start;
            sumBits = (u32)sum << 16;
            USE(sumBits);
            index = (s32)sumBits >> 16;
            rounded = index;
            USE(rounded);
            number = sum;
            if (index < 0) rounded = index + 7;
            rounded >>= 3;
            lane = index - rounded * 8;
            KEEP(lane);
        }
        lookup = (u8)cursor;
        angles = D_800CADF0[lookup];
        if (lookup != 0) cursor--;
        else cursor = 109;
        if ((u8)cursor != 109 && (u32)selector < 7) {
            register u32 dispatchOffset BIND("$9") = *(volatile u32 *)&spill.dispatch.word;
            goto **(void *const *)((u32)dispatch + dispatchOffset);
        }
        goto setup;
case0:
        if ((s16)lane != 0) goto setup;
        cursor++;
        goto setup;
case1:
        {
            register u32 laneBits BIND("$2") = (u32)lane << 16;
            register s32 slot BIND("$3");
            USE(laneBits);
            slot = (s32)laneBits >> 16;
            if (slot == 0) goto advance;
            if (slot != 6) goto setup;
            cursor++;
            goto setup;
        }
case2:
        {
            register u32 laneBits BIND("$2") = (u32)lane << 16;
            register s32 slot BIND("$3");
            USE(laneBits);
            slot = (s32)laneBits >> 16;
            if (slot == 0) goto advance;
            if (slot < 0) goto setup;
            {
                register s32 test BIND("$2") = slot < 7;
                KEEP(test);
                if (!test) goto setup;
            }
            {
                register s32 test BIND("$2") = slot < 5;
                KEEP(test);
                if (test) goto setup;
            }
            cursor++;
            goto setup;
        }
case3:
        {
            register u32 laneBits BIND("$2") = (u32)lane << 16;
            register s32 slot BIND("$3");
            USE(laneBits);
            slot = (s32)laneBits >> 16;
            if (slot < 0) goto setup;
            {
                register s32 test BIND("$2") = slot < 2;
                KEEP(test);
                if (test) goto advance;
            }
            {
                register s32 test BIND("$2") = slot < 7;
                KEEP(test);
                if (!test) goto setup;
            }
            {
                register s32 test BIND("$2") = slot < 5;
                KEEP(test);
                if (test) goto setup;
            }
            cursor++;
            goto setup;
        }
case4:
        {
            register u32 laneBits BIND("$2") = (u32)lane << 16;
            register s32 slot BIND("$3");
            USE(laneBits);
            slot = (s32)laneBits >> 16;
            if (slot < 0) goto setup;
            {
                register s32 test BIND("$2") = slot < 2;
                KEEP(test);
                if (test) goto advance;
            }
            {
                register s32 test BIND("$2") = slot < 7;
                KEEP(test);
                if (!test) goto setup;
            }
            {
                register s32 test BIND("$2") = slot < 4;
                KEEP(test);
                if (test) goto setup;
            }
            cursor++;
            goto setup;
        }
case5:
        {
            register u32 laneBits BIND("$2") = (u32)lane << 16;
            register s32 slot BIND("$3");
            USE(laneBits);
            slot = (s32)laneBits >> 16;
            if (slot < 0) goto setup;
            {
                register s32 test BIND("$2") = slot < 3;
                KEEP(test);
                if (test) goto advance;
            }
            {
                register s32 test BIND("$2") = slot < 7;
                KEEP(test);
                if (!test) goto setup;
            }
            {
                register s32 test BIND("$2") = slot < 4;
                KEEP(test);
                if (test) goto setup;
            }
            cursor++;
            goto setup;
        }
case6:
        {
            register u32 laneBits BIND("$2") = (u32)lane << 16;
            register s32 slot BIND("$3");
            USE(laneBits);
            slot = (s32)laneBits >> 16;
            {
                register s32 test BIND("$2") = slot < 7;
                KEEP(test);
                if (!test) goto setup;
            }
            if (slot < 0) goto setup;
        }
advance:
        cursor++;
setup:
        {
            register u16 third BIND("$3");
            register u16 coordinate BIND("$9");
            register u8 *anglesScratch BIND("$4");
            register u8 *dest BIND("$5");
            register u32 scale BIND("$2");
            H(scratch, 0x124) = ((volatile const u16 *)angles)[0];
            H(scratch, 0x126) = ((volatile const u16 *)angles)[1];
            BARRIER();
            third = ((volatile const u16 *)angles)[2];
            coordinate = *(volatile u16 *)&spill.x.half;
            anglesScratch = scratch + 0x124;
            H(scratch, 0x12C) = coordinate;
            coordinate = *(volatile u16 *)&spill.y.half;
            dest = matrix;
            H(scratch, 0x12E) = coordinate;
            coordinate = *(volatile u16 *)&spill.z.half;
            scale = 0x1000;
            W(scratch, 0x14C) = scale;
            W(scratch, 0x150) = scale;
            W(scratch, 0x154) = scale;
            H(scratch, 0x128) = third;
            H(scratch, 0x130) = coordinate;
            func_800B19A8(anglesScratch, dest);
        }
        {
            register s32 angle BIND("$4");
            if (*(volatile u8 *)&spill.mirrored.byte == 0) {
                func_800B1C38(-0x400, matrix);
                angle = 0x300;
            } else {
                func_800B1C38(0x400, matrix);
                angle = -0x300;
            }
            func_800B1DD8(angle, matrix);
        }
        func_800B1348(matrix, scratch + 0x14C);
        transformed = scratch + 0x1A8;
        func_800B11B8(transformed, matrix);
        func_800B12C8(transformed, (u16 *)(scratch + 0x12C), (s32 *)(scratch + 0x13C));
        {
            register u32 x0 BIND("$2") = W(scratch, 0x13C);
            register u32 x1 BIND("$3") = W(scratch, 0x1BC);
            register u32 y1 BIND("$4") = W(scratch, 0x1C0);
            register u32 z1 BIND("$5") = W(scratch, 0x1C4);
            register u32 y0 BIND("$2");
            register u32 z0 BIND("$3");
            W(scratch, 0x118) = x0 + x1;
            y0 = W(scratch, 0x140);
            z0 = W(scratch, 0x144);
            y0 += y1;
            z0 += z1;
            W(scratch, 0x11C) = y0;
            W(scratch, 0x120) = z0;
        }
        gte_SetRotMatrix(matrix);
        gte_SetTransMatrix(matrix);

        {
            register u8 *pool BIND("$4") = D_800E8208;
            register u32 bank BIND("$2");
            register u32 offset BIND("$3");
            register u32 laneBits BIND("$5") = (u32)lane << 16;
            register s32 vertexLane BIND("$5");
            register u32 pointIndex BIND("$2");
            register const u8 *vertex BIND("$2");
            register u8 *projected BIND("$2");

            KEEP(laneBits);
            bank = scratch[0x29D];
            BARRIER();
            vertexLane = (s32)laneBits >> 16;

            *(u8 **)(scratch + 0x190) = pool;
            BARRIER();

            KEEP(bank);
            offset = (bank & 255U) * 15040U + (u32)pool;
            {
                register u32 numberBits BIND("$2") = (u32)number << 16;
                register s32 signedNumber BIND("$2");
                USE(numberBits);
                signedNumber = (s32)numberBits >> 16;
                packetNumber = signedNumber * 40 + 0x2A30;
            }
            pointIndex = D_800CB3DC[vertexLane][0];

            packet = (u8 *)(offset + (u32)packetNumber);
            pointIndex *= 8;
            USE(pointIndex);
            vertex = (const u8 *)(pointIndex + (u32)vertices);
            gte_ldv0(vertex);
            gte_rtps();
            projected = packet + 8;
            gte_stsxy(projected);
            KEEP(lane);
            secondLaneBits = (u32)lane << 16;
            if (vertexLane == 0) {
                pointIndex = D_800CB3DD * 8U;
                USE(pointIndex);
                vertex = (const u8 *)(pointIndex + (u32)vertices);
                gte_ldv0(vertex);
                gte_rtps();
                projected = packet + 0x10;
                gte_stsxy(projected);
            } else {
                register u16 saved BIND("$9");
                saved = PREVIOUS(0x38);
                H(packet, 0x10) = saved;
                saved = PREVIOUS(0x40);
                H(packet, 0x12) = saved;
            }
            BARRIER();
        }
        {
            register s32 vertexLane BIND("$3") = (s32)secondLaneBits >> 16;
            register u32 pointIndex BIND("$2");
            register const u8 *vertex BIND("$2");
            register u8 *projected BIND("$2");
            pointIndex = D_800CB3DE[vertexLane][0] * 8U;
            USE(pointIndex);
            vertex = (const u8 *)(pointIndex + (u32)vertices);
            gte_ldv0(vertex);
            gte_rtps();
            projected = packet + 0x18;
            gte_stsxy(projected);
            if (vertexLane == 0) {
                pointIndex = D_800CB3DF * 8U;
                USE(pointIndex);
                vertex = (const u8 *)(pointIndex + (u32)vertices);
                gte_ldv0(vertex);
                gte_rtps();
                projected = packet + 0x20;
                gte_stsxy(projected);
            } else {
                register u16 saved BIND("$9");
                saved = PREVIOUS(0x48);
                H(packet, 0x20) = saved;
                saved = PREVIOUS(0x50);
                H(packet, 0x22) = saved;
            }
        }
        {
            register u16 saved BIND("$9");
            saved = H(packet, 8);
            *(volatile u16 *)&spill.previousX1.half = saved;
            saved = H(packet, 0xA);
            *(volatile u16 *)&spill.previousY1.half = saved;
            saved = H(packet, 0x18);
            *(volatile u16 *)&spill.previousX2.half = saved;

            saved = H(packet, 0x1A);
            __asm__("" : "=r"(scratch) : "0"(scratch), "r"(saved));
            depthSlot = scratch + 0xEC;
            USE(depthSlot);
            *(volatile u16 *)&spill.previousY2.half = saved;
        }
        gte_stotz4(depthSlot);
        depth = WS(scratch, 0xEC);
        next = i + 1;
        if (depth > 0) {
            register s32 reciprocal BIND("$4");
            register u32 width BIND("$3");
            register u32 shift BIND("$2");
            register s32 rawDepth BIND("$2");
            register s32 scaled BIND("$3");
            register long long product BIND("hi");
            register s32 high BIND("hi");
            register s32 upper BIND("$9");
            register u32 bank BIND("$6");
            register u32 *submitted BIND("$5");
            register s32 sign BIND("$3");
            register u8 *bucketBase BIND("$2");
            register u32 bucketOffset BIND("$4");
            register u32 *bucket BIND("$4");
            USE(next);
            /* Scale depth by 19/20 using the signed HI half of the product. */
            reciprocal = 0x66666667;
            USE(reciprocal);
            width = W(scratch, 0);
            shift = 14U - width;
            rawDepth = depth >> SHIFT_COUNT(shift);
            scaled = rawDepth * 19;

            product = (long long)scaled * reciprocal;
            bank = scratch[0x29D];
            submitted = (u32 *)packet;
            bank <<= 14;
            sign = scaled >> 31;
            bucketBase = D_800F3568;
            __asm__("" : "=h"(high) : "x"(product), "r"(sign), "r"(bucketBase), "r"(bank), "r"(submitted));
            upper = high;
            __asm__("" : : "r"(upper), "r"(sign));
            bucketOffset = (u32)((upper >> 3) - sign) * 4;
            bucketOffset += (u32)bucketBase;

            bucket = (u32 *)(bank - (0U - bucketOffset));
            func_800ADC04(bucket, submitted);
            KEEP(i);
            next = i + 1;
        }
        USE(next);
        i = next;
        KEEP(next);
    } while ((s16)next < 8);
}
