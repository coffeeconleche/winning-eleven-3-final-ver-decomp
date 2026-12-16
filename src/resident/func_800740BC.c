#include "common.h"
extern s32 func_800174E0(u32, s32, s32);
extern void func_8001CEE0(u8, u16, u32, s16, s16, u8, u8, s16);
extern u8 *func_8001D004(u32);
extern s32 func_8004FB68(u32);
extern s32 func_8004FBC4(u32);
extern void func_8005C49C(void);
extern s32 func_8006FA84(u32, u32);
extern s32 func_8006FB90(u32, u32, u32);
extern s32 func_8006FDB4(u8, u8 *);
extern void func_8006FF48(u32);
extern void func_80072A2C(void);
extern s32 func_800749A4(s32);
extern void func_8007524C(s32);
extern void func_80075B50(u32);
extern void func_800AB620(s32);
extern u8 D_800CA300[];
extern u8 D_800EF840[];
extern u8 D_800EF850[];
extern u8 *D_800F1068;
extern u8 D_800FF748[];
extern u8 D_8010A322;
extern u8 D_8010C1D0;
#define HU(p,o) (*(u16 *)((u8 *)(p)+(o)))
#define H(p,o) (*(s16 *)((u8 *)(p)+(o)))
#define W(p,o) (*(s32 *)((u8 *)(p)+(o)))

/* Partial aligned guest-record views; descriptor fields and byte modes retain
 * their full observed domains. Unsigned counters preserve low-halfword wrap.
 * The 72-byte frame comes from the eighteen real eight-argument calls and saves.
 * Matching-only register epochs and the empty initialized-base capture preserve
 * allocation/scheduling; the base has later ordinary completion consumers.
 * Empty assembly emits no instructions and has no memory clobber.
 */
u32 func_800740BC(void) {
    u32 status = 0;
    u8 *base = D_800FF748;
    u8 *scratch = (u8 *)0x1F800000;
    s32 phase = D_8010A322;
    u32 side;
    u32 entry;
    u8 *resource;
    u32 byteSide;
    s32 classification;
    u32 result;
    register s32 gate __asm__("$2");
    switch (phase) {
    case 0: {
        u32 rosterOffset;
        u8 *headerBank;
        u32 last;
        gate = func_8004FBC4(0);
        if (!gate) return gate;
        func_8006FF48(12);
        side = 0;
        headerBank = D_800EF840;
        last = 10;
        rosterOffset = 0xABAA;
        entry = 0;
        do {
            u8 *header;
            u32 sideWord = (u16)side;
            u8 *roster;
            u32 rowAddress = sideWord * 22;
            rowAddress += (u32)base;
            roster = (u8 *)rowAddress + rosterOffset;
            rowAddress = sideWord * 18;
            rowAddress += (u32)headerBank;
            header = (u8 *)rowAddress;
            D_800F1068 = header;
            HU(header,0) = 0;
            HU(header,2) = 0;
            HU(header,4) = 0;
            HU(header,6) = 0;
            HU(header,8) = 0;
            HU(header,10) = 0;
            HU(header,12) = 0;
            HU(header,14) = last;
            HU(header,16) = 0;
            do {
                u8 *slot;
                register s32 rosterValue __asm__("$2");
                if ((u16)entry < 11U) {
                    slot = roster + (u16)entry;
                    rosterValue = 11;
                    rosterValue -= entry;
                } else {
                    slot = roster + (u16)entry;
                    rosterValue = entry + 1;
                }
                *slot = rosterValue;
                entry++;
            } while ((u16)entry < 22U);
            side++;
            entry = 0;
        } while ((u16)side < 2U);
        D_8010C1D0 = 0;
        base[0xABDA]++;
        break;
    }
    case 1:
        func_8001CEE0(1,0x6A,0x50000000,0,0,9,0,phase);
        func_8001CEE0(2,0x6B,0x50000000,0,0,9,0,phase);
        func_8001CEE0(12,0x6C,0,0,0,9,0,phase);
        func_8001CEE0(13,0x6D,0,0,0,9,0,phase);
        func_8001CEE0(14,0x6E,0,0,0,9,0,phase);
        func_8001CEE0(15,0x6F,0,0,0,9,0,phase);
        func_8001CEE0(16,0x70,0,0,0,7,0,phase);
        func_8001CEE0(17,0x71,0,0,0,7,0,phase);
        func_8001CEE0(18,0x72,0,0,0,9,0,phase);
        func_8001CEE0(19,0x72,0,0x106,0,9,0,0);
        func_8001CEE0(26,0x73,0,0,0,9,0,phase);
        func_8001CEE0(27,0x74,0,0,0,9,0,phase);
        func_8001CEE0(28,0x79,0,-16,0,10,0,phase);
        func_8001CEE0(29,0x7A,0,16,0,10,0,phase);
        func_8001CEE0(30,0x77,0,-16,0,10,0,phase);
        func_8001CEE0(31,0x78,0,16,0,10,0,phase);
        func_8001CEE0(35,0x75,0,0,0,9,0,phase);
        func_8001CEE0(36,0x76,0,0,0,9,0,phase);
        side = 0;
        do {
            func_8007524C((u8)side);
            resource = func_8001D004((u16)side + 0x6A);
            resource[10] = 0x5B;
            if (scratch[0x2E1] == 4) resource[22] = 10;
            else resource[22] = 0x5B;
            side++;
        } while ((u16)side < 2U);
        switch ((u8)scratch[0x2E2]) {
        case 0: case 2: case 3:
            func_8001D004(0x6B)[22] = 0x5B;
            break;
        case 1:
            func_8006FA84(19,1);
            break;
        case 4:
            func_8001D004(0x6B)[22] = 0x5B;
            func_8001D004(0x6A)[22] = 0x5B;
            func_8006FA84(18,0);
            HU(scratch,0x294) = 0;
            break;
        }
        func_8005C49C();
        H(base,0xAC28) = -228;
        H(base,0xAC2A) = 228;
        H(base,0xAC2E) = -168;
        H(base,0xAC2C) = -168;
        H(base,0xAC32) = 1600;
        H(base,0xAC30) = 1600;
        H(base,0xAC3C) = -32;
        H(base,0xAC34) = -32;
        base[0xABDA]++;
        break;
    case 2:
        gate = func_8004FB68(0);
        if (!gate) return gate;
        switch (*(u8 *)0x1F8002E2) {
        case 4:
            if (HU(scratch,0x294) >= 97U) status = 1;
            else HU(scratch,0x294)++;
            break;
        case 0: case 2: case 3:
            classification = (u8)func_800749A4(0);
            if (classification == 1) status = 2;
            else if (classification == 2) status = 2;
            break;
        case 1:
            side = 0;
            do {
                u32 sideWord = (u16)side;
                u8 *header = D_800EF840 + sideWord * 18;
                u32 active = HU(header,16);
                D_800F1068 = header;
                if (active == 0) {
                    byteSide = (u8)side;
                    if ((u8)func_800749A4(byteSide) == 2) {
                        u32 oppositeOffset = (0U - (sideWord == 0)) & 18U;
                        if (HU(D_800EF850,oppositeOffset) != 0) {
                            status = 2;
                        } else {
                            HU(D_800F1068,16) = 1;
                            func_80075B50(byteSide);
                        }
                    }
                } else if (func_800174E0(sideWord,0,64)) {
                    HU(D_800F1068,16) = 0;
                    resource = func_8001D004(sideWord + 0x6A);
                    if (HU(D_800F1068,12) != 0 && scratch[0x2E1] == 4) resource[10] = 10;
                    if (HU(D_800F1068,14) != 21 && scratch[0x2E1] == 4) resource[22] = 10;
                    func_8006FA84((u16)side + 18,1);
                    func_800AB620(0x529);
                    goto after_options;
                }
                side++;
            } while ((u16)side < 2U);
            break;
        }
after_options:
        if (W(scratch,0x290) % 5 == 0) {
            if (D_8010C1D0 < 11U) {
                D_8010C1D0++;
                __asm__("" : : "g"(base));
                side = 0;
            }
            else {
                register u32 resetCursor __asm__("$2") = 0;
                D_8010C1D0 = resetCursor;
                side = 0;
            }
            do {
                u32 currentSide = (u16)side;
                u32 projectedEntry;
                u32 headerAddress = currentSide * 18;
                u8 *header;
                headerAddress += (u32)D_800EF840;
                header = (u8 *)headerAddress;
                entry = HU(header,12);
                D_800F1068 = header;
                projectedEntry = (u16)entry;
                if (projectedEntry <= (u32)HU(header,14)) {
                    u32 savedSide = currentSide;
                    do {
                        func_8006FB90(savedSide + 12,projectedEntry - HU(D_800F1068,12),D_800CA300[D_8010C1D0] * 16);
                        entry++;
                        projectedEntry = (u16)entry;
                    } while (projectedEntry <= (u32)HU(D_800F1068,14));
                }
                side++;
            } while ((u16)side < 2U);
        }
        break;
    }
    result = (u8)status;
    if ((u8)func_8006FDB4(result,base + 0xABDA)) {
        func_80072A2C();
        base[0x6404] = 0;
        base[0xAC21] = 0;
        base[0xAC20] = 0;
    }
    return result;
}
