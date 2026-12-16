#include "common.h"

extern u8 D_800FF748[];
extern u8 D_800FFAE1[];
extern u8 scratch2AE __asm__("0x1F8002AE");
extern u8 *scratch2F4 __asm__("0x1F8002F4");
extern s32 abs(s32);
extern void func_800A484C(void);
extern void func_8009F554(u8 *, s32, s32);
extern void func_800A5980(u8 *, s16 *, s16 *, u32);
extern void func_800A3730(void), func_800A3590(void);
extern void func_800688B8(u8 *, u32), func_80068A38(u8 *, u32);
extern u32 func_80068E24(u32);
extern u32 func_8007BA04(u8 *);
extern s32 func_8005CE14(u32);
extern s32 func_8005B36C(s32, s32, s32, s32);
extern s32 func_8001E694(u32, s32), func_8001E5A4(u32, s32);
extern void func_8009F574(void);

void func_800A69D8(void)
{
    /* Record identifiers, mapped bank memory and halfword alignment follow
     * the native caller/helper domain.  The 8007BA04 path additionally needs
     * an eligible native candidate; its no-candidate s5 path is not defined. */
    u8 order[10];
    s16 x, z;
    u16 oldX = *(u16 *)(scratch2F4 + 2);
    u16 oldZ;
    u8 *scratch = (u8 *)0x1F800000;
    u8 *bank = D_800FF748;
    u8 *record;
    u8 *cursor;
    u8 *other;
    s32 side, firstIndex, n, count;
    u8 selected;
    s32 angle;
    s16 targetX, targetZ;
    s32 offset;
    s32 delta;
    u32 direction;
    s32 rotation;
    s32 angleResult, orientation;
    u8 initialFlag;

    __asm__("" : "=r"(oldX) : "0"(oldX));
    {
        u8 *base = bank;
        register u16 value __asm__("$23") = *(u16 *)(scratch2F4 + 6);
        __asm__("" : "=r"(base), "=r"(value) : "0"(base), "1"(value));
        bank = base;
        oldZ = value;
    }
    func_800A484C();
    {
        register s32 value __asm__("$19") = 0;
        __asm__("" : "=r"(value) : "0"(value));
        side = value;
    }
    {
        u8 *selectedField = D_800FFAE1;
        u32 selectedOffset = scratch2AE * 1000U;
        {
            register u8 flag __asm__("$22") = 0x80;
            __asm__("" : "=r"(selectedOffset), "=r"(flag) : "0"(selectedOffset), "1"(flag));
            initialFlag = flag;
        }
        selectedField += selectedOffset;
        {
            register u8 value __asm__("$21") = *selectedField;
            __asm__("" : "=r"(value) : "0"(value));
            selected = value;
        }
    }
    do {
        record = bank + 12000;
        if (!(side & 255)) record = bank + 1000;
        firstIndex = 0;
        cursor = record + 0x397;
        for (; (firstIndex & 255U) < 11; firstIndex++, cursor += 1000, record += 1000) {
            s32 mode;
            __asm__("" : "=r"(cursor) : "0"(cursor));
            {
                register u32 value __asm__("$2") = scratch[0x2E1];
                __asm__("" : "=r"(value) : "0"(value));
                mode = value;
            }
            if ((mode & 255U) == 5 && cursor[3]) continue;
            if (cursor[-10] == 1) {
                func_8009F554(record, -0x3120, 0);
                __asm__("" : "=r"(record) : "0"(record));
                cursor[-1] = initialFlag;
            } else if (cursor[-10] == 12) {
                func_8009F554(record, 0x3120, 0);
                cursor[-1] = initialFlag;
            } else {
                func_800A5980(record, &x, &z, selected);
                func_8009F554(record, x, z);
                cursor[-1] = 0;
            }
            cursor[0] = 0;
        }
        side++;
    } while ((side & 255U) < 2);
    func_800A3730();
    func_800A3590();
    func_800688B8(order, selected);
    {
        register s32 result __asm__("$22") = func_80068E24(selected);
        __asm__("" : "=r"(result) : "0"(result));
        n = result;
    }
    if ((n & 255) && abs(*(s16 *)(*(u8 **)(scratch + 0x2F4) + 2)) >= 0xE01) {
        if ((u8)scratch[0x2AD] == 255) {
            u8 *callRecord = bank + 12000;
            if (!selected) callRecord = bank + 1000;
            scratch[0x2AD] = func_8007BA04(callRecord);
        }
    } else if ((u8)scratch[0x2AD] == 255) {
        u32 first = order[0];
        scratch[0x2AD] = first;
        if (abs((s16)oldX) >= 0x23E3 && abs((s16)oldZ) < 0x12F4)
            scratch[0x2AD] = func_8005CE14(first);
    }
    count = 0;
    if ((n & 255U) >= 4) {
        firstIndex = 0;
        record = bank + ((u8)func_8005CE14(scratch[0x2AD]) * 1000 + 1000);
        for (; (firstIndex & 255U) < 10; firstIndex++, record += 1000) {
            if (!record[0]) count++;
        }
        if ((count & 255U) >= 4) n--;
    }
    if ((u8)scratch[0x2E1] == 5) selected ^= 1;
    func_80068A38(order, (u8)(selected ^ 1));
    if (n & 255) {
        record = bank + 1000;
        if (!selected) record = bank + 12000;
        __asm__("" : "=r"(selected) : "0"(selected));
        *(s16 *)(record + 2) = selected == 1 ? -0x3220 : 0x3220;
        if ((n & 255U) >= 5) *(s16 *)(record + 6) = (s16)oldZ > 0 ? -0x2C5 : 0x2C5;
        if ((n & 255U) >= 4) *(s16 *)(record + 6) = (s16)oldZ > 0 ? -0xBD : 0xBD;
        else *(s16 *)(record + 6) = 0;
        other = bank + (u8)(scratch[0x2AD] % 24U) * 1000;
        angleResult = func_8005B36C(*(s16 *)(*(u8 **)(scratch + 0x2F4) + 2), *(s16 *)(*(u8 **)(scratch + 0x2F4) + 6),
                                   *(s16 *)(record + 2), *(s16 *)(record + 6));
        {
            s32 field = other[0x399] << 7;
            s32 value = angleResult;
            angle = value;
            orientation = field;
        }
        delta = (u8)(angle - orientation);
        if ((u32)delta > 128 ? ((orientation - angle) & 255) >= 49 : delta >= 49)
            *(s16 *)(record + 6) = (s16)oldZ > 0 ? 0x13B : -0x276;
        else {
            s32 nearOrientation, nearDelta;
            nearOrientation = other[0x399] << 7;
            nearDelta = (u8)(angle - nearOrientation);
            if ((u32)nearDelta > 128 ? ((nearOrientation - angle) & 255) >= 33 : nearDelta >= 33)
                *(s16 *)(record + 6) = (s16)oldZ > 0 ? 0x13B : -0x13B;
        }
        if ((u8)scratch[0x2E1] == 5) targetX = selected == 1 ? 0x3320 : -0x3320;
        else targetX = !selected ? 0x3320 : -0x3320;
        targetZ = (s16)oldZ > 0 ? 0x1D9 : -0x1D9;
        switch (n & 255) {
        case 1:
            targetZ = 0;
            break;
        case 2:
        case 3:
            targetZ = (s16)oldZ > 0 ? 0x3F2 : -0x3F2;
            if (abs(*(s16 *)(*(u8 **)(scratch + 0x2F4) + 6)) >= 0x12F5)
                targetZ = (s16)oldZ > 0 ? 0x4B2 : -0x4B2;
            break;
        case 4:
            if (abs((s16)oldZ) >= 0x393) targetZ = (s16)oldZ > 0 ? 0x472 : -0x472;
            else targetZ = (s16)oldZ > 0 ? 0x4C2 : -0x4C2;
            break;
        case 5:
            if (abs((s16)oldZ) >= 0x393) targetZ = (s16)oldZ > 0 ? 0x492 : -0x492;
            else targetZ = (s16)oldZ > 0 ? 0x4F2 : -0x4F2;
            break;
        }
        record = bank + (u8)(order[0] % 24U) * 1000;
        {
            s32 value =
                func_8005B36C(*(s16 *)(*(u8 **)(scratch + 0x2F4) + 2), *(s16 *)(*(u8 **)(scratch + 0x2F4) + 6),
                             (s16)targetX, (s16)targetZ);
            angle = value;
        }
        *(s16 *)(record + 2) = oldX + func_8001E694((u8)angle, 0x928);
        *(s16 *)(record + 6) = oldZ + func_8001E5A4((u8)angle, 0x928);
        record[0x396] = 0x35;
        record[0x397] = 0;
        if ((u8)scratch[0x2E1] == 5) selected ^= 1;
        if ((!selected && (s16)oldZ <= 0) || (selected == 1 && (s16)oldZ > 0))
            rotation = ((u8)angle + 0x40) % 256;
        else rotation = ((u8)angle + 0xC0) % 256;
        {
            u32 first = 1;
            __asm__("" : "=r"(first) : "0"(first));
            firstIndex = 1;
            if (first >= (n & 255U)) goto finalLoopDone;
        }
        direction = (u8)rotation;
finalLoop:
            if (order[firstIndex & 255] == 255) goto finalLoopDone;
            record = bank + (u8)(order[firstIndex & 255] % 24U) * 1000;
            offset = (firstIndex & 255) * 185;
            targetX = func_8001E694(direction, offset);
            {
                u8 *head = bank;
                head += order[0] * 1000;
                *(s16 *)(record + 2) = *(u16 *)(head + 2) + targetX;
            }
            targetZ = func_8001E5A4(direction, offset);
            {
                u8 *head = bank;
                head += order[0] * 1000;
                *(s16 *)(record + 6) = *(u16 *)(head + 6) + targetZ;
            }
            record[0x396] = 0x35;
            record[0x397] = 0;
            firstIndex++;
            if ((firstIndex & 255U) < (n & 255U)) goto finalLoop;
finalLoopDone:;
    }
    func_8009F574();
}
