#include "common.h"

typedef struct {
    s16 rotation[9];
    s16 padding; /* The native transform leaves this halfword untouched. */
    s32 translation[3];
} Transform;

extern s32 func_800B6718(s32);
extern s32 func_800B6648(s32);
extern void func_800B50F8(void *, const Transform *);

void func_800B6588(void *destination, s32 angle)
{
    /* The signed quotient truncates toward zero for both lookup helpers. */
    s32 step = angle / 360;
    s32 cosine = func_800B6718(step);
    s32 sine = func_800B6648(step);

    if (angle != 0) {
        Transform transform;
        transform.rotation[1] = (s16)(0U - (u32)sine);
        transform.rotation[0] = (s16)cosine;
        transform.rotation[2] = 0;
        transform.rotation[3] = (s16)sine;
        transform.rotation[4] = (s16)cosine;
        transform.rotation[5] = 0;
        transform.rotation[6] = 0;
        transform.rotation[7] = 0;
        transform.rotation[8] = 0x1000;
        transform.translation[0] = 0;
        transform.translation[1] = 0;
        transform.translation[2] = 0;
        func_800B50F8(destination, &transform);
    }
}
