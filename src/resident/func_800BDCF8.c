#include "common.h"

typedef struct {
    u32 mask;
    u32 mode;
    u16 left;
    u16 right;
    u32 delay;
    u32 feedback;
} Request;

extern Request D_800E81B8;
extern s32 func_800C3008(Request *);

void func_800BDCF8(s32 left, s32 right)
{
    s32 leftProduct = (s16)left * 32767;
    s32 rightProduct = (s16)right * 32767;
    Request *request = &D_800E81B8;

    /* Keep the request pointer across the three stores and the call. */
    __asm__("" : "=r"(request) : "0"(request));
    request->mask = 6;
    request->left = leftProduct / 127;
    request->right = rightProduct / 127;
    func_800C3008(request);
}
