#include "common.h"

#define KEEP(v) __asm__("" : "=r"(v) : "0"(v))

typedef struct {
    u32 words[8];
} Matrix;

typedef struct Node Node;
struct Node {
    u32 stamp;
    Matrix local;
    Matrix cache;
    u32 unknown44;
    Node *parent;
};

extern Node *D_8010C218[];
extern Node *D_8010C214[];
extern u32 D_8010CD50;
extern Matrix D_800FF6B0;
extern void func_800B4C14(Matrix *, const Matrix *);
extern void func_800B4B94(Matrix *, Matrix *);

#if defined(_PSYQ) && defined(__mips__) && defined(__GNUC__) && (__GNUC__ == 2)
/* The measured compiler emits two groups of four loads followed by four stores. */
#define COPY32(dst, src) (*(dst) = *(src))
#else
#define COPY4(dst, src) \
    do { \
        u32 word0 = (src)[0]; \
        u32 word1 = (src)[1]; \
        u32 word2 = (src)[2]; \
        u32 word3 = (src)[3]; \
        (dst)[0] = word0; \
        (dst)[1] = word1; \
        (dst)[2] = word2; \
        (dst)[3] = word3; \
    } while (0)

#define COPY32(dst, src) \
    do { \
        volatile u32 *d = (dst)->words; \
        const volatile u32 *s = (src)->words; \
        COPY4(d, s); \
        COPY4(d + 4, s + 4); \
    } while (0)
#endif

void func_800B6A78(u8 *nodeArg, u8 *matrixArg)
{
    register Matrix *result __asm__("$18") = (Matrix *)matrixArg;
    register Node *node __asm__("$7") = (Node *)nodeArg;
    register s32 depth __asm__("$17") = 0;
    register s32 fallback __asm__("$5") = 100;
    register Node **chain __asm__("$6") = D_8010C218;
    register s32 none __asm__("$8") = 100;
    register Node **slot __asm__("$16");
    Node *parent;
    u32 stamp;

    KEEP(result);

walk:
    /* Save each visited node before testing its parent and stamp. */
    *(Node **)((u32)chain + (u32)depth * 4U) = node;
    parent = node->parent;
    if (parent == 0) {
        stamp = node->stamp;
        if (stamp == D_8010CD50 || stamp == 0) {
            u32 current;
            COPY32(&node->cache, &node->local);
            current = D_8010CD50;
            COPY32(result, &node->cache);
            node->stamp = current;
            goto rewind;
        }
        /* With the sentinel still set, reuse the first recorded cache. */
        if (fallback == none) {
            COPY32(result, &D_8010C218[0]->cache);
            depth = 0;
            goto rewind;
        }
        depth = (s32)((u32)fallback + 1);
        COPY32(result, &(*(Node **)((u32)chain + (u32)depth * 4U))->cache);
        goto rewind;
    }
    stamp = node->stamp;
    if (stamp == D_8010CD50) {
        COPY32(result, &node->cache);
        goto rewind;
    }
    node = parent;
    if (stamp == 0)
        fallback = depth;
    depth = (s32)((u32)depth + 1);
    goto walk;

rewind:
    if (depth > 0) {
        register Node **base __asm__("$3") = D_8010C214;
        register u32 bytes __asm__("$2") = (u32)depth * 4;
        slot = (Node **)(bytes + (u32)base);
        do {
            Node *cached;
            func_800B4C14(result, &(*slot)->local);
            /* The helper can change the chain or the matrix. Reload before caching. */
            cached = *slot;
            depth--;
            COPY32(&cached->cache, result);
            (*slot)->stamp = D_8010CD50;
            slot = (Node **)((u32)slot - 4U);
        } while (depth > 0);
    }
    func_800B4B94(&D_800FF6B0, result);
}
