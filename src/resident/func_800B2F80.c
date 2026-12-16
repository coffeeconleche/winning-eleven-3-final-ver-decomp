#include "types.h"

/* Layouts are the native vertex and 0x8c-byte subdivision buffer views. */
typedef struct Vertex {
    s16 xyz[3];
    u16 unused06;
    u8 uv[2], unused0a[6];
    s16 screen[2];
    u32 depth;
} Vertex;

typedef struct Node {
    Vertex generated[5];
    Vertex *corner[4];
    u32 continuation;
} Node;

#define READ_CONTROL(n, value) __asm__ volatile("cfc2 %0,$" #n : "=r"(value))
#define LOAD_FIRST(n) __asm__ volatile( \
    "lwc2 $0,0(%0); lwc2 $1,4(%0); lwc2 $2,24(%0); lwc2 $3,28(%0);" \
    "lwc2 $4,96(%0); lwc2 $5,100(%0)" : : "r"(n) : "memory")
#define RUN_RTPT(first_uv) __asm__ volatile("rtpt" : : "r"(first_uv) : "memory")
#define SAVE_FIRST(n) __asm__ volatile( \
    "swc2 $12,16(%0); swc2 $13,40(%0); swc2 $14,112(%0);" \
    "swc2 $17,20(%0); swc2 $18,44(%0); swc2 $19,116(%0)" : : "r"(n) : "memory")
#define LOAD_SECOND(n) __asm__ volatile( \
    "lwc2 $0,48(%0); lwc2 $1,52(%0); lwc2 $2,72(%0); lwc2 $3,76(%0)" \
    : : "r"(n) : "memory")
/*
 * Private subdivision ABI: a0 is the advancing packet cursor, a1 is the
 * descriptor, a2 the incoming level, and a3 the node buffer.  The leaf helper
 * also reads t0-t3.  The recursive side stores ra in the child node and
 * restores a2/a3 and ra after the four recursive calls; it never uses sp.
 */
#define ABI_DISPATCH(out, desc, depth, node) do { \
    register u8 *p4 __asm__("$4") = (out); \
    register u32 *p5 __asm__("$5") = (desc); \
    register u32 p6 __asm__("$6") = (depth); \
    register Node *p7 __asm__("$7") = (node); \
    __asm__ volatile( \
        "lw $12,0($5); addiu $6,$6,1; bne $12,$6,1f; nop;" \
        "addu $3,$31,$0; lw $8,120($7); addiu $9,$7,0; addiu $10,$7,24; addiu $11,$7,96;" \
        "swc2 $12,64($7); swc2 $13,88($7); jal func_800B3408; nop;" \
        "lw $8,124($7); addiu $9,$7,48; addiu $10,$7,0; addiu $11,$7,96; jal func_800B3408; nop;" \
        "lw $8,128($7); addiu $9,$7,24; addiu $10,$7,72; addiu $11,$7,96; jal func_800B3408; nop;" \
        "lw $8,132($7); addiu $9,$7,72; addiu $10,$7,48; addiu $11,$7,96; jal func_800B3408; nop;" \
        "addu $31,$3,$0; addiu $6,$6,-1; b 2f; nop;" \
        "1: addiu $7,$7,140; sw $31,136($7);" \
        "lw $12,-20($7); addiu $13,$7,-140; addiu $14,$7,-116; addiu $15,$7,-44;" \
        "sw $12,120($7); sw $13,124($7); sw $14,128($7); sw $15,132($7);" \
        "swc2 $12,-76($7); swc2 $13,-52($7); swc2 $17,-72($7); swc2 $18,-48($7);" \
        "jal func_800B2F80; nop;" \
        "lw $12,-16($7); addiu $13,$7,-92; addiu $14,$7,-140; addiu $15,$7,-44;" \
        "sw $12,120($7); sw $13,124($7); sw $14,128($7); sw $15,132($7);" \
        "jal func_800B2F80; nop;" \
        "lw $12,-12($7); addiu $13,$7,-116; addiu $14,$7,-68; addiu $15,$7,-44;" \
        "sw $12,120($7); sw $13,124($7); sw $14,128($7); sw $15,132($7);" \
        "jal func_800B2F80; nop;" \
        "lw $12,-8($7); addiu $13,$7,-68; addiu $14,$7,-92; addiu $15,$7,-44;" \
        "sw $12,120($7); sw $13,124($7); sw $14,128($7); sw $15,132($7);" \
        "jal func_800B2F80; nop; lw $31,136($7); addiu $7,$7,-140; addiu $6,$6,-1; 2:" \
        : "=r"(p4), "=r"(p6) : "0"(p4), "1"(p6), "r"(p5), "r"(p7) \
        : "$2", "$3", "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "$24", "$25", "memory"); \
    (out) = p4; \
} while (0)

/*
 * The private recursive ABI must leave a0-a3 and the incoming ra intact on a
 * cull, while returning the packet in v0.  The C reference is
 *     return native_packet;
 * This leaf has no compiler stack frame, so the explicit ABI return is safe.
 */
#define CULL_RETURN(packet) __asm__ volatile("addu $2,%0,$0; jr $31; nop" : : "r"(packet) : "$2", "memory")
/*
 * The register bindings and initialized, tied empty asms preserve the native
 * captures and scheduling; their C reference is the same expression or
 * assignment without the binding or empty asm.
 */
#define TEST_CMP(expr) ({ register int tmp __asm__("$1") = (expr); __asm__("" : : "r"(tmp)); tmp; })

/*
 * Each input is either s16 or u8, so all pair sums and four-way sums fit
 * s32.  The defined C references for the five add instructions are:
 * left = v0 + v2; right = v3 + v1;
 * p = v0 + v1; q = v3 + v2; center = p + q.
 * The native handwritten routine uses trapping ADD for these bounded sums.
 */
#define INTERPOLATE(field) do { \
    register s32 left __asm__("$25"), right __asm__("$24"); \
    register s32 p __asm__("$24"), q __asm__("$25"), center __asm__("$3"); \
    __asm__ volatile("add %0,%2,%4; add %1,%5,%3" \
        : "=&r"(left), "=&r"(right) \
        : "r"(v0), "r"(v1), "r"(v2), "r"(v3) : "memory"); \
    right >>= 1; left >>= 1; \
    native_node->generated[2].field = right; \
    native_node->generated[1].field = left; \
    __asm__ volatile("add %0,%3,%4; add %1,%6,%5; add %2,%0,%1" \
        : "=&r"(p), "=&r"(q), "=&r"(center) \
        : "r"(v0), "r"(v1), "r"(v2), "r"(v3) : "memory"); \
    p >>= 1; q >>= 1; center >>= 2; \
    native_node->generated[0].field = p; \
    native_node->generated[3].field = q; \
    native_node->generated[4].field = center; \
} while (0)

u8 *func_800B2F80(u8 *packet, u32 *descriptor, u32 level, Node *node)
{
    register u8 *native_packet __asm__("$4") = packet;
    register u32 *native_desc __asm__("$5") = descriptor;
    register u32 native_level __asm__("$6") = level;
    register Node *native_node __asm__("$7") = node;
    register Vertex *a __asm__("$8") = native_node->corner[0];
    register Vertex *b __asm__("$9") = native_node->corner[1];
    register Vertex *c __asm__("$10") = native_node->corner[2];
    register Vertex *d __asm__("$11") = native_node->corner[3];
    register u32 ctrl __asm__("$25"), limit __asm__("$24");
    register u32 xhalf __asm__("$2"), yhalf;
    s32 centre;
    register s32 x0, x1;
    register s32 x2, x3;
    READ_CONTROL(26, ctrl);
    {
        register u32 d0 __asm__("$12") = a->depth;
        register u32 d1 __asm__("$13") = b->depth;
        register u32 d2 __asm__("$14") = c->depth;
        register u32 d3 __asm__("$15") = d->depth;
        __asm__("" : "=r"(ctrl) : "0"(ctrl), "r"(d0), "r"(d1), "r"(d2), "r"(d3));
        limit = (u32)((s32)ctrl >> 1);
        if (TEST_CMP(d0 < limit) && TEST_CMP(d1 < limit) &&
            TEST_CMP(d2 < limit) && TEST_CMP(d3 < limit)) CULL_RETURN(native_packet);
    }

    READ_CONTROL(24, ctrl);
    xhalf = native_desc[1];
    yhalf = native_desc[2];
    __asm__("" : "=r"(ctrl) : "0"(ctrl), "r"(xhalf), "r"(yhalf));
    centre = (s32)ctrl >> 16;
    __asm__("" : "=r"(xhalf), "=r"(yhalf) : "0"(xhalf), "1"(yhalf), "r"(centre));
    xhalf >>= 1;
    yhalf >>= 1;
    __asm__("" : "=r"(xhalf) : "0"(xhalf), "r"(yhalf));
    limit = (u32)centre + xhalf;
    __asm__("" : : "r"(limit) : "memory");
    x0 = a->screen[0]; x1 = b->screen[0];
    x2 = c->screen[0]; x3 = d->screen[0];
    __asm__("" : : "r"(x0), "r"(x1), "r"(x2), "r"(x3));
    if (TEST_CMP((s32)limit < x0) && TEST_CMP((s32)limit < x1) &&
        TEST_CMP((s32)limit < x2) && TEST_CMP((s32)limit < x3)) CULL_RETURN(native_packet);
    __asm__ volatile("" : "=r"(xhalf) : "0"(xhalf));
    limit = (u32)centre - xhalf;
    if (TEST_CMP(x0 < (s32)limit) && TEST_CMP(x1 < (s32)limit) &&
        TEST_CMP(x2 < (s32)limit) && TEST_CMP(x3 < (s32)limit)) CULL_RETURN(native_packet);

    READ_CONTROL(25, ctrl);
    x0 = a->screen[1]; x1 = b->screen[1];
    x2 = c->screen[1]; x3 = d->screen[1];
    __asm__("" : "=r"(ctrl) : "0"(ctrl), "r"(x0), "r"(x1), "r"(x2), "r"(x3));
    centre = (s32)ctrl >> 16;
    limit = (u32)centre + yhalf;
    if (TEST_CMP((s32)limit < x0) && TEST_CMP((s32)limit < x1) &&
        TEST_CMP((s32)limit < x2) && TEST_CMP((s32)limit < x3)) CULL_RETURN(native_packet);
    __asm__ volatile("" : "=r"(yhalf) : "0"(yhalf));
    limit = (u32)centre - yhalf;
    if (TEST_CMP(x0 < (s32)limit) && TEST_CMP(x1 < (s32)limit) &&
        TEST_CMP(x2 < (s32)limit) && TEST_CMP(x3 < (s32)limit)) CULL_RETURN(native_packet);

    {
        register s32 v0 __asm__("$12") = a->xyz[0];
        register s32 v1 __asm__("$13") = b->xyz[0];
        register s32 v2 __asm__("$14") = c->xyz[0];
        register s32 v3 __asm__("$15") = d->xyz[0];
        INTERPOLATE(xyz[0]);
    }
    {
        register s32 v0 __asm__("$12") = a->xyz[1];
        register s32 v1 __asm__("$13") = b->xyz[1];
        register s32 v2 __asm__("$14") = c->xyz[1];
        register s32 v3 __asm__("$15") = d->xyz[1];
        INTERPOLATE(xyz[1]);
    }
    {
        register s32 v0 __asm__("$12") = a->xyz[2];
        register s32 v1 __asm__("$13") = b->xyz[2];
        register s32 v2 __asm__("$14") = c->xyz[2];
        register s32 v3 __asm__("$15") = d->xyz[2];
        INTERPOLATE(xyz[2]);
    }
    {
        register s32 v0 __asm__("$12");
        register s32 v1 __asm__("$13");
        register s32 v2 __asm__("$14");
        register s32 v3 __asm__("$15");
        LOAD_FIRST(native_node);
        v0 = a->uv[0];
        RUN_RTPT(v0);
        v1 = b->uv[0]; v2 = c->uv[0]; v3 = d->uv[0];
        INTERPOLATE(uv[0]);
    }
    SAVE_FIRST(native_node);
    {
        register s32 v0 __asm__("$12");
        register s32 v1 __asm__("$13");
        register s32 v2 __asm__("$14");
        register s32 v3 __asm__("$15");
        LOAD_SECOND(native_node);
        v0 = a->uv[1];
        RUN_RTPT(v0);
        v1 = b->uv[1]; v2 = c->uv[1]; v3 = d->uv[1];
        INTERPOLATE(uv[1]);
    }
    ABI_DISPATCH(native_packet, native_desc, native_level, native_node);
    {
        register u8 *result __asm__("$2") = native_packet;
        __asm__("" : : "r"(result));
        return result;
    }
}
