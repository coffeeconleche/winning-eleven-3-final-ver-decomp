#include "common.h"

typedef const u8 *Reference;

extern const u8 scoreBytes[] __asm__("0x1F8002DB");
extern u8 gameMode __asm__("0x1F8002E2");
extern u8 firstScore __asm__("0x1F8002DB");
extern u8 secondScore __asm__("0x1F8002DC");
extern u16 D_800C7D88[];
extern s32 func_8001E6B8(s32);
extern void func_800AB620(s32);
extern s32 func_80083D94(u8, u8);

#define SCRATCH(type, offset) (*(type *)(scratch + (offset)))
#define REG(name) __asm__(name)
/* Keep the original byte mask before the alternate message choice. */
#define KEEP(value) __asm__("" : "=r"(value) : "0"(value))

void func_80059420(const u8 *record, u32 scored)
{
    register const u8 *actor REG("$19") = record;
    register u8 *scratch;
    register s32 difference;
    register u32 side;
    register u32 mode;
    register s32 message;

    scratch = (u8 *)0x1F800000;
    mode = gameMode;
    if (mode == 1 || mode == 4) {
        register u32 other;
        register u32 score REG("$3");
        register u32 opponentScore REG("$2");

        side = actor[0x398];
        other = side ^ 1U;
        score = scoreBytes[side];
        opponentScore = scoreBytes[other];
        difference = (s32)score - (s32)opponentScore;
    } else {
        register u32 score REG("$3");
        register u32 opponentScore REG("$2");

        side = 0;
        score = firstScore;
        opponentScore = secondScore;
        difference = (s32)score - (s32)opponentScore;
    }

    if ((u8)scored != 0) {
        s32 index;
        register u32 currentSide;
        func_800AB620(func_8001E6B8(9) + 0xEC2);
        if (func_8001E6B8(2))
            return;
        if ((u8)func_80083D94(SCRATCH(u8, 0x2DB), SCRATCH(u8, 0x2DC)))
            return;
        /* The earlier calls can change the record or scratch scores. */
        currentSide = actor[0x398];
        index = difference + 2;
        if (side == currentSide) {
            index = difference + 1;
            switch (index) {
            case 0:
                message = 0xED4;
                goto submit;
            case 1:
                message = 0xED9;
                goto submit;
            case 2:
                message = 0xED3;
                goto submit;
            case 3:
                message = func_8001E6B8(2) + 0xED6;
                goto submit;
            case 4:
                func_800AB620(0xED7);
                message = 0xED8;
                goto submit;
            }
        } else {
            switch (index) {
            case 0:
                message = 0xEDC;
                goto submit;
            case 1:
                message = 0xEDB;
                goto submit;
            case 2:
                message = 0xEDA;
                goto submit;
            case 3:
                message = 0xEDE;
                goto submit;
            case 4:
            case 5:
                return;
            }
        }
        return;
    }

    {
        register u32 modeByte REG("$2") = SCRATCH(u8, 0x2AA);
        KEEP(modeByte);
        mode = modeByte & 255U;
    }
    if (mode != 1 && mode != 12) {
        if (func_8001E6B8(2)) {
            s32 z = *(const s16 *)(SCRATCH(Reference, 0x2F4) + 6);
            if (z < 0)
                z = -z;
            message = 0xECC;
            if (z < 946 && SCRATCH(u32, 0x2B0) == 9)
                message = 0xECB;
            goto submit;
        }
        message = func_8001E6B8(2) + 0xECD;
        goto submit;
    }
    message = D_800C7D88[func_8001E6B8(5)];
submit:
    func_800AB620(message);
}
