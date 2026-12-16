typedef unsigned int u32;
typedef short s16;

extern u32 D_800F1014;
extern u32 D_800FF72C;
extern s16 D_8010CD40;
extern s16 D_8010CD48;
extern unsigned char *D_8010C2A8[];

extern void func_800BE4A8(void);
extern void func_800BBC08(int, int);
extern void func_800BB4B8(int, int);
extern void func_800BB7C8(int, int);
extern void func_800BD108(int, int);
extern void func_800BBB68(int, int);
extern void func_800BC4D8(int, int);
extern void func_800BCA78(int, int);

#define FLAGS(base, offset) (*(u32 *)((offset) + (u32)(base) + 0x98))

void func_800BB248(void)
{
    int group;

    if (D_800F1014 == 1)
        return;
    D_800F1014 = 1;
    func_800BE4A8();

    group = 0;
    if (D_8010CD40 > 0) {
        do {
            register u32 groupBit __asm__("v0") = 1;
            u32 groups = D_800FF72C;
#if defined(_PSYQ) && defined(__mips__)
            /* R3000 SLLV uses group modulo 32. The groups input keeps its load first. */
            __asm__("sllv %0,%1,%2" : "=r"(groupBit) : "0"(groupBit), "r"(group), "r"(groups));
#else
            groupBit = groupBit << ((u32)group & 31);
#endif
            if (groups & groupBit) {
                int entry = 0;
                if (D_8010CD48 > 0) {
                    do {
                        u32 offset = (u32)entry * 0xB0;
                        /* Each helper may change the entry flags or the group base. */
                        if (FLAGS(D_8010C2A8[group], offset) & 1) {
                            func_800BBC08((s16)group, (s16)entry);
                            if (FLAGS(D_8010C2A8[group], offset) & 0x10)
                                func_800BB4B8((s16)group, (s16)entry);
                            if (FLAGS(D_8010C2A8[group], offset) & 0x20)
                                func_800BB7C8((s16)group, (s16)entry);
                            if (FLAGS(D_8010C2A8[group], offset) & 0x40)
                                func_800BD108((s16)group, (s16)entry);
                            /* Both bits dispatch the same group and entry. */
                            if (FLAGS(D_8010C2A8[group], offset) & 0x80)
                                func_800BD108((s16)group, (s16)entry);
                        }
                        if (FLAGS(D_8010C2A8[group], offset) & 2)
                            func_800BBB68((s16)group, (s16)entry);
                        if (FLAGS(D_8010C2A8[group], offset) & 8)
                            func_800BC4D8((s16)group, (s16)entry);
                        if (FLAGS(D_8010C2A8[group], offset) & 4) {
                            func_800BCA78((s16)group, (s16)entry);
                            FLAGS(D_8010C2A8[group], offset) = 0;
                        }
                    } while (++entry < D_8010CD48);
                }
            }
        } while (++group < D_8010CD40);
    }
    D_800F1014 = 0;
}

