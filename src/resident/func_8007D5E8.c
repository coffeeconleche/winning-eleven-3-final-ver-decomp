typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;

extern u8 D_800FF748[];
extern s32 func_800537D0(u8 *);
extern s32 func_8001E6B8(s32);
extern void func_8005BA30(u8 *, u32, u32);
extern void func_8004B0F0(u8 *, u32, u32, u32);
extern void func_800AB620(s32);
extern void func_800477A0(u8 *, u32);
extern void func_8002283C(void);
extern void func_8004A2D0(void);
extern void func_80051810(void);
extern s32 func_800525A4(void);
extern void func_8005C8D0(u8 *, u32, u32);
extern void func_800171FC(u32);

#define TIMER (*(u16 *)(scratch + 0x294))

void func_8007D5E8(void)
{
    u8 *scratch = (u8 *)0x1F800000;
    u8 *pool = D_800FF748;
    u8 *record = pool + 1000;
    int index = 0;
    /* Keep the loop's shared cursor for all accesses to the current record. */
    register u8 *fields __asm__("s0") = pool + 0x788;
    u16 timer;
    u32 transition;

    do {
        if (func_800537D0(record)) {
            if (*(u16 *)(fields - 0x12) != 1) {
                u8 chance = func_8001E6B8(21);
                func_8005BA30(record, 1, chance);
            }
            fields[-0xA] = 0x33;
            fields[-9] = 0;
        }
        if (fields[-0x13] == scratch[0x2A8]) {
            func_8004B0F0(record, fields[0xA], *(u32 *)fields + 8, 0);
            func_800AB620(0x509);
        }
        index++;
        fields += 1000;
        record += 1000;
    } while (index < 22);

    func_800477A0(pool + (u8)(scratch[0x2AD] % 24U) * 1000, 5);
    func_8002283C();
    func_8004A2D0();
    /* Dispatch from scratch state before reading and advancing the timer. */
    func_80051810();
    timer = TIMER + 1;
    TIMER = timer;
    if (timer < 30)
        return;

    scratch[0x2C0] = 0;
    if (func_800525A4()) {
        func_800AB620(0x11);
        transition = 3;
    } else {
        u8 selected;
        if (TIMER < 121)
            return;
        selected = scratch[0x2AD];
        TIMER = 0;
        func_8005C8D0(pool + (u8)(selected % 24U) * 1000, 0, 0x1A);
        transition = 2;
    }
    func_800171FC(transition);
}
