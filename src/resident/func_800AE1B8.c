#include "common.h"

typedef struct {
    u32 reserved[13];
    s32 (*callback_34)(s32);
} CallbackTable;

typedef struct {
    u8 id;
    u8 active;
    u8 other_state[2];
    u16 first;
    u16 second;
    u8 other_header[8];
    u8 data[0x5C];
    u8 tail[0x14];
} State;

extern char D_80014E60[], D_80014E80[];
extern CallbackTable D_800CEA7C, *D_800CEABC;
extern s32 (*D_800CEAC0)(char *, ...);
extern volatile u8 D_800CEAC6;
extern State D_800CEAC4;
extern u16 D_800CEB50[];

extern s32 func_800AD698(char *, ...);
extern void func_800B10D8(void *, s32, u32);
extern void func_800BA738(void);
extern void func_800B1108(u32);
extern s32 func_800B07F4(s32);

s32 func_800AE1B8(s32 mode)
{
    State *state;
    u32 previous;
    u32 mask;

    switch (mode & 7) {
    case 0:
    case 3:
        {
            register char *format __asm__("$4") = D_80014E60;
            register CallbackTable *table __asm__("$5") = &D_800CEA7C;
            register u32 page __asm__("$6");
            /* Retain the argument order and the state address's split setup. */
            __asm__("" : : "r"(format), "r"(table));
            page = 0x800D0000U;
            __asm__("" : "=r"(page) : "0"(page));
            func_800AD698(format, table, (State *)(page - 0x153CU));
        }
        /* fall through */
    case 5:
        state = &D_800CEAC4;
        func_800B10D8(state, 0, sizeof(*state));
        func_800BA738();
        mask = 0xFFFFFF;
        previous = (u32)D_800CEABC;
        func_800B1108(previous & mask);
        {
            u32 id = func_800B07F4(mode);
            register u32 index __asm__("$2");
            u16 first;
            void *data = (void *)state->data;
            __asm__("" : : "r"(data));
            state->id = id;
            /* The original byte loads sample the stored ID separately. */
            __asm__("" : "+m"(state->id));
            index = state->id;
            __asm__("" : : "r"(index));
            state->active = 1;
            __asm__("" : "=r"(index) : "0"(index), "m"(state->active));
            {
                /* Address D_800CEB44 using v1 and the scaled ID in v0. */
                register u32 offset __asm__("$2") = index * 4U;
                register u32 page __asm__("$3");
                page = 0x800D0000U;
                __asm__("" : "=r"(page) : "0"(page));
                page += offset;
                first = *(u16 *)(page - 0x14BCU);
            }
            __asm__("" : "+m"(state->id));
            index = state->id;
            state->first = first;
            state->second = D_800CEB50[index * 2];
            func_800B10D8(data, -1, sizeof(state->data));
        }
        func_800B10D8(state->tail, -1, sizeof(state->tail));
        return state->id;
    default:
        if (D_800CEAC6 >= 2) {
            D_800CEAC0(D_80014E80, mode);
        }
        return D_800CEABC->callback_34(1);
    }
}
