typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;

extern u8 D_800FF748[];
extern u8 D_800E81FC;
extern u16 D_800E6B86;
extern u8 D_800EF838;
extern s32 func_800537D0(u8 *);
extern void func_8004B0F0(u8 *, u32, u32, u32);
extern void func_8004FD5C(void);
extern void func_8004FB68(u32);
extern void func_800AB620(s32);
extern void func_8002283C(void);
extern void func_8004A2D0(void);
extern s32 func_800525A4(void);
extern void func_800171DC(void);

#define TIMER (*(u16 *)(scratch + 0x294))

void func_80084B40(void)
{
    u8 *scratch = (u8 *)0x1F800000;
    u8 *pool = D_800FF748;
    u8 *record = pool + 1000;
    int index = 0;
    int mode = 0x2E;
    /* Share the record-field base across the predicate and dispatch calls. */
    register u8 *fields __asm__("s0") = pool + 0x788;
    u32 timer;
    /* Both sequence paths join with the reloaded timer in v0. */
    register u32 nextCue __asm__("v1");
    u32 elapsed;

    do {
        if (func_800537D0(record)) {
            fields[-0xA] = mode;
            fields[-9] = 0;
        }
        if (fields[-0x13] == scratch[0x2A8])
            func_8004B0F0(record, fields[0xA], *(u32 *)fields + 8, 0);
        index++;
        fields += 1000;
        record += 1000;
    } while (index < 22);

    func_8004FD5C();
    if (scratch[0x2CE]) {
        func_8004FB68(0);
        pool[0xAC21] = 0;
        pool[0xAC20] = 0;
    }
    {
        u16 prior = TIMER;
        /* Read the outcome before storing the incremented timer. */
        register u32 result __asm__("v1") = D_800E81FC;
        timer = prior + 1;
        TIMER = timer;
        if (result == 4) {
            u8 variant = scratch[0x2DF];
            if (variant != 1)
                goto short_sequence;
        }
        if ((u16)timer == 1 || (u16)timer == 20)
            func_800AB620(0x516);
        elapsed = TIMER;
        nextCue = 40;
        goto second_cue;
    }
short_sequence:
    if ((u16)timer == 1)
        func_800AB620(0x516);
    elapsed = TIMER;
    nextCue = 20;

second_cue:
    if ((u16)elapsed == nextCue)
        func_800AB620(0x517);

    func_8002283C();
    func_8004A2D0();
    /* Outcome 0, 1, and 2 take the final predicate path. */
    if (TIMER >= 101) {
        u32 result = D_800E81FC;
        if (result < 2)
            goto check_predicate;
        if (result != 2)
            goto complete;
    check_predicate:
        if (!func_800525A4()) {
            if (TIMER < 201 || D_800E6B86 != 0)
                return;
        }
    complete:
        D_800EF838 = 0;
        func_800171DC();
    }
}

