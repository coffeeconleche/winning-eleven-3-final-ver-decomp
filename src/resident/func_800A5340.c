#include "common.h"

typedef struct {
    u16 unknown0, value2, value4, value6;
    u8 unknown8[0x3BC - 8];
    u16 value3BC, value3BE;
} Resident9F554View;
extern u8 D_800FF748[];
extern u8 D_800FFAE1[];
extern u8 D_800CB670[];
extern u8 D_800CB680[];
extern s32 func_8005CE14(u32);
extern u32 func_8009F554(Resident9F554View *, u32, u32);
extern void func_8005BA30(u8 *, u32, u32);

void func_800A5340(void)
{
    s16 direction;
    register s16 zDirection __asm__("$21");
    register u8 *scratch = (u8 *)0x1F800000;
    register u8 *records __asm__("$23") = D_800FF748;
    register u8 *priorities;
    register s32 priority;
    register s32 count;
    register u8 *record __asm__("$16");
    register u8 *identifier;
    register s32 wideDirection __asm__("$18");
    s32 fiveDirection;
    register s32 narrowedDirection __asm__("$3");
    u32 selected;
    u8 selectedSide;

    selected = *(u8 *)0x1F8002AD;
    direction = -1;
    selectedSide = D_800FFAE1[(u8)(selected % 24U) * 1000];
    if (selectedSide == 0)
        direction = 1;
    zDirection = 1;
    if (*(s16 *)(*(u8 **)0x1F8002F4 + 6) < 0)
        zDirection = -1;
    priorities = D_800CB680;
    /* Preserve the halfword signed conversion before choosing the table. */
    {
        register u32 directionBits __asm__("$2") = (u32)direction << 16;
        narrowedDirection = (s32)directionBits >> 16;
    }
    if (narrowedDirection == (s16)zDirection)
        priorities = D_800CB670;
    *(u8 *)0x1F8002AE = 0;
    priority = 0;
    wideDirection = narrowedDirection;
    /* Keep the widened sign in s2 before forming the shared factor. */
    __asm__("" : "=r"(wideDirection) : "0"(wideDirection));
    {
        register s32 fourDirection = wideDirection * 4;
        fiveDirection = fourDirection + wideDirection;
    }
    do {
        register s32 coordinate;
        register u8 *priorityEntry;
        register u32 priorityIndex __asm__("$2");

        {
            register u32 recordOffset __asm__("$3") = (u8)func_8005CE14(scratch[0x2AD]) * 1000 + 1000;
            record = records + recordOffset;
        }
        count = 0;
        priorityIndex = (u8)priority;
        priorityEntry = priorities + priorityIndex;
        {
            register s32 scaled __asm__("$2");
            /* Form 5361 times the signed X direction before opening the scan. */
            scaled = 4 * fiveDirection + wideDirection;
            scaled = scaled * 16 - wideDirection;
            scaled *= 16;
            coordinate = scaled + wideDirection;
        }
        identifier = record + 0x38D;
        do {
            if (identifier[0] != scratch[0x2AD] && record[0] != 0) {
                count++;
                if (*priorityEntry == identifier[4]) {
                    func_8009F554((Resident9F554View *)record,
                                  coordinate * 2, zDirection * 0x19F4);
                    func_8005BA30(record, 1, 0);
                    scratch[0x2AE] = identifier[0];
                    break;
                }
            } else {
                count++;
            }
            identifier += 1000;
            record += 1000;
        } while ((u8)count < 10U);
        priority++;
    } while ((u8)priority < 14U && scratch[0x2AE] == 0);
}
