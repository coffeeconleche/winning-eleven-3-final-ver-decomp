#include "types.h"

typedef struct { u32 words[8]; } Matrix;
typedef struct Node Node;
struct Node {
    u32 stamp;
    Matrix local;
    Matrix cached;
    u32 unused;
    Node *parent;
};
extern Node *D_8010C218[];
extern Node *D_8010C214[];
extern u32 D_8010CD50;
extern void func_800B4C14(Matrix *, Matrix *);

void func_800B67B8(Node *node, Matrix *out)
{
    u32 count;
    u32 first;
    register Node **slots;
    register Node *current = node;
    u32 stamp;
    Node **cursor;
    Node *parent;
    count = 0;
    first = 100;
    slots = D_8010C218;
    for (;;) {
        slots[count] = current;
        parent = current->parent;
        if (parent == 0) {
            if (current->stamp == D_8010CD50 || current->stamp == 0) {
                current->cached = current->local;
                stamp = D_8010CD50;
                *out = current->cached;
                current->stamp = stamp;
                break;
            }
            if (first == 100) {
                *out = D_8010C218[0]->cached;
                count = 0;
            } else {
                count = first + 1;
                *out = slots[count]->cached;
            }
            break;
        }
        if (current->stamp == D_8010CD50) {
            *out = current->cached;
            break;
        }
        if (current->stamp == 0)
            first = count;
        current = parent;
        count++;
    }
    if ((s32)count > 0) {
        /* This byte offset indexes the preceding cache slot; the register
         * choice preserves the original compiler scheduling. */
        register u32 off __asm__("$2") = count << 2;
        cursor = (Node **)((u32)D_8010C214 + off);
        do {
            func_800B4C14(out, &(*cursor)->local);
            count--;
            (*cursor)->cached = *out;
            (*cursor)->stamp = D_8010CD50;
            cursor--;
        } while ((s32)count > 0);
    }
}
