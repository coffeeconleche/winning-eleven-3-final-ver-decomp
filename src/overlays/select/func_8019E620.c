/* SELECT state dispatch. Address-based objects are measured guest-memory views.
 * Native constraints retain initialized values and emit no instructions.
 * The ordinary reference requires the documented mapped guest-memory/ABI adapter. */
#include "common.h"

#if defined(_PSYQ) && defined(__mips__) && (__GNUC__ == 2)
#define REG_BIND(name) __asm__(name)
#define MATCH_ASM __asm__
#define MATCH_VOLATILE_ASM __asm__ volatile
typedef u32 GuestAddress;
#else
#define REG_BIND(name)
#define MATCH_ASM(...)
#define MATCH_VOLATILE_ASM(...)
typedef unsigned long long GuestAddress;
#endif
extern u8 D_800FF748[];
extern void func_800501DC(s32), func_8005C49C(void), func_80096050(void),func_800AB620(s32);
extern s32 func_8006FA84(s32,s32),func_8006FAA8(s32,s32),func_8006FC08(s32,s32,s32);
extern void func_8018E4AC(s32,s32,s32);
extern s32 func_8018E69C(s32),func_8018E720(s32,s32),func_8018E994(void*,s32,s32);
extern void func_80193FB4(s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32);
extern void func_801A2610(void),func_801A3588(void),func_801A62EC(void),func_801A63A8(void);
extern s32 func_801A29FC(void),func_801A2B3C(void);
/* The callee consumes three formals. Native A3=0 is measured CPU transport
 * context at all six calls, not evidence of a fourth historical formal.
 * The old compiler transport declaration retains that initialized word;
 * the ordinary reference calls the actual three-argument helper API. */
#if defined(_PSYQ) && defined(__mips__) && (__GNUC__ == 2)
extern s32 func_801A39E4(s32,s32,s32,s32);
#define RESPONSE_CALL(side,input,argument2) func_801A39E4(side,input,argument2,0)
#else
extern s32 func_801A39E4(u8,u8,s32);
#define RESPONSE_CALL(side,input,argument2) func_801A39E4(side,input,argument2)
#endif
extern u32 func_801A2CA0(s32,s32);
extern void func_801A2F90(s32,s32),func_801A30F4(s32,s32),func_801A346C(s32,s32),func_801A5764(s32,s32),func_801A61FC(s32,s32,s32);
extern u8 D_8010A322;
extern s8 D_801D1F60;
extern s8 D_801D1F61;
extern s8 D_801D803B;
extern s8 D_801D8198;
extern s8 D_801D8199;
extern s8 D_801D819A;
extern s8 D_801D819B;
extern s8 D_801D819C;
extern s8 D_801D819D;
extern s8 D_801D819E;
extern s8 D_801D819F;
extern s8 D_801D81A0;
extern s8 D_801D81A1;
extern s8 D_801D8B17;
extern s8 D_801D8FE8;
extern s8 D_801D9000;
extern s8 D_801D9018;
extern s8 D_801D932F;
extern s32 D_801DA058;
extern s32 D_801DA05C;
extern s32 D_801DA060;
extern s32 D_801DA064;
extern u8 D_801DAD88[];
extern s8 D_801DADB0;
extern s8 D_801DADB1;
extern s8 D_801DADB2;
extern s8 D_801DADB3;
extern u8 D_801DAE50;

static __inline__ u32 readByteWord(u8 *p) { u32 v = *(volatile u8 *)p; MATCH_ASM("" : "=r"(v) : "0"(v)); return v; }
s32 func_8019E620(void) {
    register u8 *menu REG_BIND("$21");
    u8 *scratch;
    register s32 initialMask REG_BIND("$16") = 1;
    s32 snapshot;
    register s32 secondDescriptorFlag REG_BIND("$23");
    u32 state;
    s32 byteSnapshot;
    s32 firstResponse;
    s32 secondResponse;
    s32 modeBeforeExit;
    register s32 firstPalette REG_BIND("$4");
    register s32 firstPalette20 REG_BIND("$4");
    register s32 nextMode REG_BIND("$5");
    register s32 complete REG_BIND("$16");
    register s32 closingComplete REG_BIND("$16");
    s32 firstReadyUpdate;
    s32 secondReadyUpdate;
    s32 clearIndex;
    register s32 secondPalette REG_BIND("$3");
    register s32 secondPalette20 REG_BIND("$3");
    register s32 firstStyle REG_BIND("$17");
    register s32 secondStyle REG_BIND("$22");
    u32 temp_v1;
    u32 temp_v1_2;
    u8 secondIconGrid;
    register u32 opponent REG_BIND("$2");
    register u32 completionResult REG_BIND("$2");

    MATCH_ASM("" : "=r"(initialMask) : "0"(initialMask));
    firstStyle = func_8018E69C(0);
    secondStyle = func_8018E69C(1);
    menu = D_800FF748;
    MATCH_ASM("" : : "r"(menu));
    { register s32 flag REG_BIND("$2") = (secondStyle & 0xFF) != 2;
      MATCH_ASM("" : "=r"(flag) : "0"(flag));
      state = D_8010A322;
      MATCH_ASM("" : : "r"(state));
      secondDescriptorFlag = flag; }
    scratch = (u8 *)0x1F800000;
    switch (state) {
    case 0:
        D_801DAE50 = 0;
        D_801DA064 = 0;
        D_801DA060 = 0;
        D_801DA05C = 0;
        D_801DA058 = 0;
        (*(u8 *)(scratch + 0x1EC)) = 0;
        func_80096050();
        func_8005C49C();
        (*(s16 *)(menu + 0xAC28)) = -0x69;
        (*(s16 *)(menu + 0xAC2A)) = 0x69;
        (*(s16 *)(menu + 0xAC2E)) = -0x1E;
        (*(s16 *)(menu + 0xAC2C)) = -0x1E;
        (*(s16 *)(menu + 0xAC32)) = 0x300;
        (*(s16 *)(menu + 0xAC30)) = 0x300;
        (*(s16 *)(menu + 0xAC3C)) = -0x20;
        (*(s16 *)(menu + 0xAC34)) = -0x20;
        (*(u8 *)(menu + 0xAC21)) = 0;
        (*(u8 *)(menu + 0xAC20)) = 0;
        { u32 capture = (*(volatile u8 *)(scratch + 0x2E1));
        MATCH_ASM("" : "=r"(capture) : "0"(capture));
        { register u32 mode REG_BIND("$3") = capture;
        MATCH_ASM("" : : "r"(mode));
        (*(u8 *)(scratch + 0x2A2)) = 1;
        if (mode == 5) {
            D_801D932F = 0;
            (*(u8 *)(menu + 0x5FA4)) = 0;
        } } }
        clearIndex = 0x2B;
        { GuestAddress cursor = (GuestAddress)(D_801DAD88 + 43);
        D_801D1F60 = 0;
        D_801D1F61 = 0;
        do {
            *(u8 *)cursor = 0;
            clearIndex -= 1;
            cursor -= 1;
        } while (clearIndex >= 0); }
        if (((*(u8 *)(menu + 0xABE2)) & 1) && ((*(u8 *)(scratch + 0x2E1)) == 0)) {
            D_801DADB3 = 0;
        } else {
            D_801DADB3 = 3;
        }
        if (((u8) (*(u8 *)(menu + 0xABE2)) >> 1) & 1) {
            D_801DADB0 = 0;
            D_801DADB1 = 0;
        } else {
            D_801DADB0 = 3;
            D_801DADB1 = 3;
        }
        if (((u8) (*(u8 *)(menu + 0xABE2)) >> 2) & 1) {
            D_801DADB2 = 0;
        } else {
            D_801DADB2 = 3;
        }
        temp_v1 = (*(volatile u8 *)(scratch + 0x2DD)) & 0xFF;
        if ((temp_v1 >= 0x2CU) || ((*(u8 *)((GuestAddress)D_801DAD88 + (u32)(temp_v1))) == 3)) {
            (*(u8 *)(scratch + 0x2DD)) = 0;
        }
        temp_v1_2 = (*(volatile u8 *)(scratch + 0x2DE)) & 0xFF;
        if ((temp_v1_2 >= 0x2CU) || ((*(u8 *)((GuestAddress)D_801DAD88 + (u32)(temp_v1_2))) == 3)) {
            (*(u8 *)(scratch + 0x2DE)) = 0xA;
        }
        D_801D803B = 0;
        { u32 capture = (*(volatile u8 *)(scratch + 0x2E1));
        MATCH_ASM("" : "=r"(capture) : "0"(capture));
        { register u32 mode REG_BIND("$2") = capture;
        MATCH_ASM("" : : "r"(mode));
        D_801D8B17 = 1;
        if (mode == 3) {
            (*(u8 *)(scratch + 0x2DD)) = 0x29;
            (*(u8 *)(scratch + 0x2DE)) = 0x28;
            D_801D819E = 0;
            D_801D819F = 0;
        } } }
        func_801A3588();
        func_801A2610();
        goto advanceState;
    default: goto renderTail;
    case 1:
        complete = initialMask & func_801A29FC();
        if (((*(volatile u8 *)(scratch + 0x2E1)) & 0xFF) == 5) {
            complete = complete & func_8018E994(menu + 0x5E08, 0x1000, 0x100);
            complete = complete & func_8018E994(menu + 0x5E30, 0x1000, 0x100);
        }
        if (complete == 0) goto renderTail;
advanceState:
        (*(u8 *)(menu + 0xABDA)) = (u8)((*(u8 *)(menu + 0xABDA)) + 1);
        goto renderTail;
    case 2:
        if (((*(volatile u8 *)(scratch + 0x2E1)) & 0xFF) == 3) {
            (*(u8 *)(menu + 0xAC20)) = 1;
            (*(u8 *)(menu + 0xAC21)) = 0;
            func_800501DC(0);
            func_800501DC(1);
            func_80193FB4(0x12, 0x3130, 0, 0, 0, 0x1B, 0, 0x1000, 0x1000, 0, 0, 0x80, 0x80, 0x80, 0, 2, 0);
            D_801D803B = 1;
            func_801A5764(firstStyle & 0xFF, secondStyle & 0xFF);
            D_801D819A = firstStyle;
            D_801D819B = secondStyle;
            func_801A62EC();
            D_801D819E = 1;
        } else {
            D_801D803B = 1;
            func_80193FB4(3, (firstStyle & 0xFF) + 0x3067, 0, ((((*(u8 *)(scratch + 0x2DD)) & 0xFF) % 11) & 0xFF) * 0x1F, ((((*(u8 *)(scratch + 0x2DD)) & 0xFF) / 11) & 0xFF) * 0x16, 0x1A, 0, 0x1000, 0x1000, 0, 0, 0x80, 0x80, 0x80, 0, 2, 1);
            secondIconGrid = (*(u8 *)(scratch + 0x2DE));
            func_80193FB4(4, (secondStyle & 0xFF) + 0x3067, 0, (((secondIconGrid & 0xFF) % 11) & 0xFF) * 0x1F, (((secondIconGrid & 0xFF) / 11) & 0xFF) * 0x16, 0x1A, 0, 0x1000, 0x1000, 0, 0, 0x80, 0x80, 0x80, 0, 3, secondDescriptorFlag);
        }
        D_801DA05C = 0;
        D_801DA058 = 0;
        (*(u8 *)(menu + 0xABDA)) = 0xAU;
        goto renderTail;
    case 10:
        if (((*(u8 *)(scratch + 0x2DD)) == (*(volatile u8 *)(scratch + 0x2DE))) && ((*(u8 *)(menu + 0x5E64)) != 0)) {
            firstPalette = 4;
            if ((*(u32 *)(scratch + 0x290)) & 0x10) {
                firstPalette = 1;
            }
            { register u32 buttons REG_BIND("$2") = (*(volatile u32 *)(scratch + 0x290));
            MATCH_ASM("" : "=r"(buttons) : "0"(buttons));
            secondPalette = 1;
            (*(u32 *)(menu + 0x5E38)) = firstPalette;
            if (buttons & 0x10) {
                secondPalette = 4;
            }
            (*(u32 *)(menu + 0x5E60)) = secondPalette; }
        } else {
            (*(u32 *)(menu + 0x5E38)) = 1;
            (*(u32 *)(menu + 0x5E60)) = 1;
        }
        if (((*(volatile u8 *)(scratch + 0x2E1)) & 0xFF) != 3) {
            func_8006FC08(0x54, 1, 0xD);
            func_8006FC08(0x55, 1, 0xD);
            func_8006FC08(0x56, 1, 0xD);
        }
        if (((*(volatile u8 *)(scratch + 0x2E2)) & 0xFF) != 1) {
            func_801A2CA0(1, 0);
            func_801A2F90(1, 0);
            func_801A30F4(1, 0);
            func_801A346C(1, (*(volatile u8 *)(scratch + 0x2E1)) != 5);
            byteSnapshot = (*(u8 *)(scratch + 0x2E1));
            D_801D1F60 = 1;
            D_801D1F61 = 0;
            if (byteSnapshot == 3) {
                register s32 threshold REG_BIND("$3") = 0x28;
                MATCH_ASM("" : : "r"(threshold));
                if (readByteWord(scratch + 0x2DD) == threshold) {
                    func_801A61FC(0, 0, 0x2F);
                    D_801D81A0 = 0x45;
                } else {
                    func_801A61FC(0, 0, 0);
                    D_801D81A0 = 0x16;
                }
            } else {
                {
                    register u32 remainder REG_BIND("$3") = ((((*(volatile u8 *)(scratch + 0x2DD)) & 0xFF) % 11) & 0xFF);
                    register u32 columnByte REG_BIND("$2") = (*(volatile u8 *)(scratch + 0x2DD));
                    (*(s16 *)(menu + 0x5E48)) = remainder * 0x1F;
                    (*(s16 *)(menu + 0x5E4A)) = ((columnByte / 11) & 0xFF) * 0x16;
                }
            }
            { register s32 selected REG_BIND("$3") = RESPONSE_CALL(0, 0, 0);
            switch (selected) {
            case 0x20:
                D_801D8199 = 1;
                D_801D819C = 1;
                D_801D819F = 1;
                func_800AB620(0x528);
                {
                    u32 capturedMode = (*(volatile u8 *)(scratch + 0x2E1));
                    MATCH_ASM("" : "=r"(capturedMode) : "0"(capturedMode));
                    { register u32 mode REG_BIND("$2") = capturedMode;
                      MATCH_ASM("" : : "r"(mode));
                    if (mode == 3) {
                        register u32 threshold REG_BIND("$3") = 0x28;
                        u32 capturedTeam;
                        MATCH_ASM("" : : "r"(threshold));
                        capturedTeam = readByteWord(scratch + 0x2DD);
                        (*(u8 *)(menu + 0xAC21)) = 1;
                        { register u32 team REG_BIND("$2") = capturedTeam;
                          MATCH_ASM("" : : "r"(team));
                          if (team == threshold) opponent = 0x29;
                          else opponent = 0x28;
                        }
                        (*(volatile u8 *)(scratch + 0x2DE)) = opponent;
                        {
                            u32 capturedMode2 = (*(volatile u8 *)(scratch + 0x2E1));
                            MATCH_ASM("" : "=r"(capturedMode2) : "0"(capturedMode2));
                            { register u32 mode2 REG_BIND("$2") = capturedMode2;
                              MATCH_ASM("" : : "r"(mode2));
                            if (mode2 == 3) {
                                register u32 threshold REG_BIND("$3") = 0x28;
                                MATCH_ASM("" : : "r"(threshold));
                                if (readByteWord(scratch + 0x2DE) == threshold) {
                                    func_801A61FC(1, 0, 0x2F);
                                    D_801D81A1 = 0x45;
                                } else {
                                    func_801A61FC(1, 0, 0);
                                    D_801D81A1 = 0x16;
                                }
                                goto setFirstReady;
                            } }
                        }
                        goto secondCoordinates;
                    } }
                }
secondCoordinates:
                {
                    register u32 remainder REG_BIND("$6") = ((*(volatile u8 *)(scratch + 0x2DE)) & 0xFF) % 11;
                    register u32 columnByte REG_BIND("$2");
                    register s32 selector REG_BIND("$4") = 3;
                    register s32 image REG_BIND("$5") = (firstStyle & 0xFF);
                    MATCH_ASM("" : : "r"(selector), "r"(image));
                    columnByte = (*(volatile u8 *)(scratch + 0x2DE));
                    (*(s16 *)(menu + 0x5E70)) = (remainder & 0xFF) * 0x1F;
                    snapshot = (*(u8 *)(scratch + 0x2DD));
                    MATCH_ASM("" : "=r"(snapshot) : "0"(snapshot));
                    (*(s16 *)(menu + 0x5E72)) = ((columnByte / 11) & 0xFF) * 0x16;
                    (*(u8 *)((GuestAddress)D_801DAD88 + (u32)(snapshot))) = 1;
                    MATCH_VOLATILE_ASM("" : "=r"(image) : "0"(image), "r"(remainder), "r"(selector) : "memory");
                    func_8006FAA8(selector, image + 0x306E);
                }
                if (((*(volatile u8 *)(scratch + 0x2E1)) & 0xFF) != 5) {
                    (*(u8 *)(menu + 0x5E64)) = 1U;
setFirstReady:
                    (*(u8 *)(menu + 0xABDA)) = 0x14U;
                } else {
                    goto completeBoth;
                }
                break;
            case 0x40:
                D_801D8199 = 0;
                D_801D819C = 0;
                D_801D819F = 0;
                func_800AB620(0x529);
                completionResult = 1;
                goto storeResult;
            }
        } } else {
            func_801A2CA0(1, 1);
            func_801A2F90(1, 1);
            func_801A30F4(1, 1);
            func_801A346C(1, 1);
            { register u32 rawMode REG_BIND("$2") = (*(volatile u8 *)(scratch + 0x2E1));
              register s32 oneFlag REG_BIND("$3") = 1;
              MATCH_ASM("" : "=r"(rawMode) : "0"(rawMode));
              { register u32 modeSnapshot REG_BIND("$4") = rawMode & 255;
                D_801D1F60 = oneFlag;
                D_801D1F61 = oneFlag;
                MATCH_ASM("" : : "r"(modeSnapshot));
            if (modeSnapshot == 3) {
                register s32 threshold REG_BIND("$3");
                register s32 sameMode REG_BIND("$2") = (*(u8 *)(scratch + 0x2E1));
                register s32 oneFlag REG_BIND("$3") = 1;
                D_801D8199 = oneFlag;
                (*(u8 *)(menu + 0xAC21)) = oneFlag;
                D_801D819F = oneFlag;
                if (sameMode != modeSnapshot) goto firstCoordinates;
                threshold = 0x28;
                MATCH_ASM("" : "=r"(threshold) : "0"(threshold));
                if (((*(volatile u8 *)(scratch + 0x2DD)) & 0xFF) == threshold) {
                    func_801A61FC(0, 0, 0x2F);
                    D_801D81A0 = 0x45;
                } else {
                    func_801A61FC(0, 0, 0);
                    D_801D81A0 = 0x16;
                }
            } else {
firstCoordinates:
                {
                    register u32 remainder REG_BIND("$3") = ((((*(volatile u8 *)(scratch + 0x2DD)) & 0xFF) % 11) & 0xFF);
                    register u32 columnByte REG_BIND("$2") = (*(volatile u8 *)(scratch + 0x2DD));
                    (*(s16 *)(menu + 0x5E48)) = remainder * 0x1F;
                    (*(s16 *)(menu + 0x5E4A)) = ((columnByte / 11) & 0xFF) * 0x16;
                }
            }
            } }
            if (D_801DA058 == 0) {
                firstResponse = RESPONSE_CALL(0, 0, 0);
                switch (firstResponse) {
                case 0x20:
                    if (((*(volatile u8 *)(scratch + 0x2E1)) & 0xFF) == 3) {
                        D_801D8199 = 1;
                        D_801D819C = 1;
                    } else {
                        { register u32 selector REG_BIND("$4") = 3;
                          register u32 image REG_BIND("$5") = firstStyle & 0xFF;
                          MATCH_ASM("" : : "r"(image));
                        (*(u8 *)((GuestAddress)D_801DAD88 + (u32)(((*(volatile u8 *)(scratch + 0x2DD)) & 0xFF)))) = 1;
                          MATCH_VOLATILE_ASM("" : "=r"(image) : "0"(image), "r"(selector) : "memory");
                          func_8006FAA8(selector, image + 0x306E); }
                    }
                    func_800AB620(0x528);
                    firstReadyUpdate = (s32)((u32)D_801DA058 + 1U);
                    goto updateFirstReady;
                case 0x40:
                    D_801D8199 = 0;
                    D_801D819C = 0;
                    D_801D819F = 0;
                    D_801DAE50 = 1;
                    func_800AB620(0x529);
                    (*(u8 *)(menu + 0xABDA)) = 0x1EU;
                    break;
                }
            } else if (RESPONSE_CALL(0, 0, 1) == 0x40) {
                register u32 three REG_BIND("$3") = 3;
                MATCH_ASM("" : : "r"(three));
                if (readByteWord(scratch + 0x2E1) == three) {
                    D_801D819C = 0;
                } else {
                    { register u32 selector REG_BIND("$4") = 3;
                          register u32 image REG_BIND("$5") = firstStyle & 0xFF;
                          MATCH_ASM("" : : "r"(image));
                    (*(u8 *)((GuestAddress)D_801DAD88 + (u32)(((*(volatile u8 *)(scratch + 0x2DD)) & 0xFF)))) = 0;
                      MATCH_VOLATILE_ASM("" : "=r"(image) : "0"(image), "r"(selector) : "memory");
                      func_8006FAA8(selector, image + 0x3067); }
                }
                func_800AB620(0x529);
                firstReadyUpdate = (s32)((u32)D_801DA058 - 1U);
updateFirstReady:
                D_801DA058 = firstReadyUpdate;
            }
            if (((*(volatile u8 *)(scratch + 0x2E1)) & 0xFF) == 3) {
                register s32 threshold REG_BIND("$3") = 0x28;
                MATCH_ASM("" : : "r"(threshold));
                if (readByteWord(scratch + 0x2DD) == threshold) {
                    func_801A61FC(1, 0, 0);
                    D_801D81A1 = 0x16;
                    (*(u8 *)(scratch + 0x2DE)) = 0x29;
                } else {
                    func_801A61FC(1, 0, 0x2F);
                    D_801D81A1 = 0x45;
                    (*(u8 *)(scratch + 0x2DE)) = 0x28;
                }
            } else {
                {
                    register u32 remainder REG_BIND("$3") = ((((*(volatile u8 *)(scratch + 0x2DE)) & 0xFF) % 11) & 0xFF);
                    register u32 columnByte REG_BIND("$2") = (*(volatile u8 *)(scratch + 0x2DE));
                    (*(s16 *)(menu + 0x5E70)) = remainder * 0x1F;
                    (*(s16 *)(menu + 0x5E72)) = ((columnByte / 11) & 0xFF) * 0x16;
                }
            }
            if (D_801DA05C == 0) {
                if (RESPONSE_CALL(1, 1, 0) == 0x20) {
                    register u32 three REG_BIND("$3") = 3;
                    MATCH_ASM("" : : "r"(three));
                    if (readByteWord(scratch + 0x2E1) == three) {
                        D_801D819D = 1;
                    } else {
                        (*(u8 *)((GuestAddress)D_801DAD88 + (u32)(((*(volatile u8 *)(scratch + 0x2DE)) & 0xFF)))) = 1;
                        { register u32 selector REG_BIND("$4") = 4;
                          register u32 image REG_BIND("$5") = secondStyle & 0xFF;
                          MATCH_ASM("" : : "r"(image));
                          MATCH_VOLATILE_ASM("" : "=r"(image) : "0"(image), "r"(selector) : "memory");
                          func_8006FAA8(selector, image + 0x306E); }
                    }
                    func_800AB620(0x528);
                    secondReadyUpdate = (s32)((u32)D_801DA05C + 1U);
                    goto updateSecondReady;
                }
            } else if (RESPONSE_CALL(1, 1, 1) == 0x40) {
                register u32 three REG_BIND("$3") = 3;
                MATCH_ASM("" : : "r"(three));
                if (readByteWord(scratch + 0x2E1) == three) {
                    D_801D819D = 0;
                } else {
                    { register u32 selector REG_BIND("$4") = 4;
                          register u32 image REG_BIND("$5") = secondStyle & 0xFF;
                          MATCH_ASM("" : : "r"(image));
                    (*(u8 *)((GuestAddress)D_801DAD88 + (u32)(((*(volatile u8 *)(scratch + 0x2DE)) & 0xFF)))) = 0;
                      MATCH_VOLATILE_ASM("" : "=r"(image) : "0"(image), "r"(selector) : "memory");
                      func_8006FAA8(selector, image + 0x3067); }
                }
                func_800AB620(0x529);
                secondReadyUpdate = (s32)((u32)D_801DA05C - 1U);
updateSecondReady:
                D_801DA05C = secondReadyUpdate;
            }
            if (D_801DA058 != 0) {
                if (D_801DA05C == 0) goto renderTail;
                completionResult = 2;
                goto storeResult;
            }
        }
        goto renderTail;
    case 20:
        if ((*(u8 *)(scratch + 0x2DD)) == (*(volatile u8 *)(scratch + 0x2DE))) {
            firstPalette20 = 4;
            if ((*(u32 *)(scratch + 0x290)) & 0x10) {
                firstPalette20 = 1;
            }
            { register u32 buttons REG_BIND("$2") = (*(volatile u32 *)(scratch + 0x290));
            MATCH_ASM("" : "=r"(buttons) : "0"(buttons));
            secondPalette20 = 1;
            (*(u32 *)(menu + 0x5E38)) = firstPalette20;
            if (buttons & 0x10) {
                secondPalette20 = 4;
            }
            (*(u32 *)(menu + 0x5E60)) = secondPalette20; }
        } else {
            (*(u32 *)(menu + 0x5E38)) = 1;
            (*(u32 *)(menu + 0x5E60)) = 1;
        }
        if (((*(volatile u8 *)(scratch + 0x2E1)) & 0xFF) != 3) {
            func_8006FC08(0x54, 1, 0xD);
            func_8006FC08(0x55, 1, 0xD);
            func_8006FC08(0x56, 1, 0xD);
        }
        func_801A2CA0(1, 1);
        func_801A2F90(1, 1);
        func_801A30F4(1, 1);
        func_801A346C(1, 1);
        byteSnapshot = (*(u8 *)(scratch + 0x2E1));
        D_801D1F60 = 1;
        D_801D1F61 = 1;
        if (byteSnapshot == 3) {
            register u32 threshold REG_BIND("$3") = 0x28;
            MATCH_ASM("" : : "r"(threshold));
            if (readByteWord(scratch + 0x2DE) == threshold) {
                func_801A61FC(1, 0, 0x2E);
                D_801D81A1 = 0x45;
            } else {
                func_801A61FC(1, 0, 0);
                D_801D81A1 = 0x16;
            }
        } else {
            {
                register u32 remainder REG_BIND("$3") = ((((*(volatile u8 *)(scratch + 0x2DE)) & 0xFF) % 11) & 0xFF);
                register u32 columnByte REG_BIND("$2") = (*(volatile u8 *)(scratch + 0x2DE));
                (*(s16 *)(menu + 0x5E70)) = remainder * 0x1F;
                (*(s16 *)(menu + 0x5E72)) = ((columnByte / 11) & 0xFF) * 0x16;
            }
        }
        secondResponse = RESPONSE_CALL(1, 0, 0);
        switch (secondResponse) {
        case 0x20:
            { u32 rawIndex = (*(u8 *)(scratch + 0x2DE));
            MATCH_ASM("" : : "r"(rawIndex));
            D_801D8199 = 1;
            D_801D819D = 1;
            MATCH_ASM("" : "=r"(rawIndex) : "0"(rawIndex));
            { register u32 tableIndex REG_BIND("$3") = rawIndex;
              MATCH_ASM("" : : "r"(tableIndex));
            { register u32 selector REG_BIND("$4") = 4;
                          register u32 image REG_BIND("$5") = secondStyle & 0xFF;
                          MATCH_ASM("" : : "r"(image));
              (*(u8 *)((GuestAddress)D_801DAD88 + (u32)(tableIndex))) = 1;
              MATCH_VOLATILE_ASM("" : "=r"(image) : "0"(image), "r"(selector) : "memory");
              func_8006FAA8(selector, image + 0x306E); } } }
            func_800AB620(0x528);
completeBoth:
            completionResult = 2;
storeResult:
            D_801DAE50 = completionResult;
            (*(u8 *)(menu + 0xABDA)) = 0x1EU;
            goto renderTail;
        case 0x40:
            { u32 rawIndex = (*(u8 *)(scratch + 0x2DD));
            MATCH_ASM("" : : "r"(rawIndex));
            D_801D8199 = 0;
            D_801D819C = 0;
            (*(u8 *)(menu + 0xAC21)) = 0;
            D_801D819F = 0;
            { register u32 selector REG_BIND("$4") = 3;
                          register u32 image REG_BIND("$5") = firstStyle & 0xFF;
                          MATCH_ASM("" : : "r"(image));
            MATCH_ASM("" : "=r"(rawIndex) : "0"(rawIndex));
            (*(u8 *)((GuestAddress)D_801DAD88 + (u32)(rawIndex))) = 0;
              MATCH_VOLATILE_ASM("" : "=r"(image) : "0"(image), "r"(selector) : "memory");
              func_8006FAA8(selector, image + 0x3067); }
            func_800AB620(0x529);
            func_8006FA84(4, 0);
            (*(u8 *)(menu + 0xABDA)) = 0xAU;
            break; }
        }
        goto renderTail;
    case 30:
        { u32 rawMode = (*(u8 *)(scratch + 0x2E1));
          register u32 three REG_BIND("$2") = 3;
          MATCH_ASM("" : : "r"(rawMode), "r"(three));
        (*(u8 *)(menu + 0x5E3C)) = 0;
        (*(u8 *)(menu + 0x5E64)) = 0U;
        D_801D8FE8 = 0;
        D_801D9000 = 0;
        D_801D9018 = 0;
        D_801D803B = 0;
        MATCH_ASM("" : "=r"(rawMode) : "0"(rawMode));
        { register u32 mode REG_BIND("$3") = rawMode;
          MATCH_ASM("" : : "r"(mode));
        if (mode == three) {
            func_80193FB4(0x12, 0x3130, 0, 0, 0, 0x1B, 0, 0x1000, 0x1000, 0, 0, 0x80, 0x80, 0x80, 0, 2, 0);
            D_801D8198 = 0;
            D_801D8199 = 0;
            D_801D819C = 0;
            D_801D819D = 0;
        }
        } }
        func_801A30F4(0, 0);
        func_801A346C(0, 0);
        { register u32 stateBefore REG_BIND("$2") = (*(u8 *)(menu + 0xABDA));
          register u32 resultBefore REG_BIND("$3") = D_801DAE50;
          MATCH_ASM("" : : "r"(stateBefore), "r"(resultBefore));
        D_801D1F60 = 0;
        D_801D1F61 = 0;
        (*(u8 *)(menu + 0xAC21)) = 0;
        (*(u8 *)(menu + 0xAC20)) = 0;
        D_801D819E = 0;
        D_801D819F = 0;
        (*(u8 *)(menu + 0xABDA)) = (u8)(stateBefore + resultBefore); }
        goto renderTail;
    case 31:
        closingComplete = initialMask & func_801A2B3C();
        if (((*(volatile u8 *)(scratch + 0x2E1)) & 0xFF) == 3) {
            (*(u8 *)(scratch + 0x2DD)) = 0;
            (*(u8 *)(scratch + 0x2DE)) = 0xA;
        }
        if (((*(volatile u8 *)(scratch + 0x2E1)) & 0xFF) == 5) {
            closingComplete = closingComplete & func_8018E994(menu + 0x5E08, 0, 0x100);
            closingComplete = closingComplete & func_8018E994(menu + 0x5E30, 0, 0x100);
        }
        if (closingComplete != 0) {
            modeBeforeExit = (*(volatile u8 *)(scratch + 0x2E1)) & 0xFF;
            (*(u8 *)(scratch + 0x2A2)) = 0;
            { register u32 zeroArgument REG_BIND("$4");
            if (modeBeforeExit != 5) {
                zeroArgument = 0;
                MATCH_ASM("" : : "r"(zeroArgument));
                nextMode = modeBeforeExit + 1;
            } else {
                nextMode = (*(u8 *)(scratch + 0x2E2));
                zeroArgument = 0;
                MATCH_ASM("" : : "r"(nextMode), "r"(zeroArgument));
                nextMode += 0x1D;
            }
            func_8018E720(zeroArgument, nextMode); }
            func_8018E4AC(3, 0xF, 0);
            return 1;
        }
        goto renderTail;
    case 32:
        if (func_801A2B3C() != 0) {
            (*(u8 *)(scratch + 0x2A2)) = 0;
            func_8018E4AC(3, 0xF, 0);
            return 2;
        }
        goto renderTail;
    }
renderTail:
    func_801A63A8();
    return 0;
}
