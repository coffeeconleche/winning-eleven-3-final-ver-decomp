#include "common.h"

typedef struct {
    u8 rotation[0x14];
    u32 translation[3];
} Transform;

extern void func_800B4E48(Transform *, u32 *, u32 *);
extern void func_800B4D38(Transform *, Transform *, Transform *);

void func_800B4B04(Transform *left, Transform *right, Transform *out)
{
    func_800B4E48(left, right->translation, out->translation);
    func_800B4D38(left, right, out);
    /* Reload each translation word after the two helpers. */
    out->translation[0] += left->translation[0];
    out->translation[1] += left->translation[1];
    out->translation[2] += left->translation[2];
}
