typedef unsigned char u8;
typedef int s32;
typedef unsigned int u32;

extern u8 D_800FF748[];
extern u8 D_8010865D;
extern u8 D_80108667;
extern u8 D_8010866B;
extern u8 D_8010A2EA;
extern u8 D_8010A2EB;
extern u8 D_8010A2F0;
extern u8 D_800E81FC;
extern void func_80057EC4(void);

void func_80084928(void)
{
    u8 *pool = D_800FF748;
    u8 *scratch = (u8 *)0x1F800000;
    s32 scores[2];
    u32 first;
    u32 second;
    u32 mode;

    if (scratch[0x2CE] != 0) {
        first = scratch[0x2DB];
        second = scratch[0x2DC];
        mode = scratch[0x2E1];
        scores[0] = first;
        scores[1] = second;
        if (mode == 2 && (D_80108667 & 0x60) == 0x40 && D_8010866B == mode) {
            D_8010A2F0 = (s32)second < (s32)first;
        }
    } else {
        mode = scratch[0x2E1];
        if (mode == 2 && (D_80108667 & 0x60) == 0x40 && D_8010866B == mode) {
            first = scratch[0x2D1];
            second = D_8010A2EA;
            scores[0] = first + second;
            scores[1] = scratch[0x2D2] + D_8010A2EB;
            /* A tied sum selects one contribution to double for each side. */
            if (scores[0] == scores[1]) {
                u32 flag = D_8010865D;
                s32 weightedFirst = (flag == 0 ? second * 2 : second) +
                                    (flag != 0 ? first * 2 : first);
                scores[0] = weightedFirst;
                {
                    u32 count = scratch[0x2D2];
                    u32 control = pool[0x8F15];
                    u32 prior = pool[0xABA3];
                    scores[1] = (control ? prior * 2 : prior) +
                                (control ? count : count * 2);
                }
            }
            pool[0xABA8] = scores[0] > scores[1];
        } else {
            scores[0] = scratch[0x2D1];
            scores[1] = scratch[0x2D2];
        }
    }
    if (scores[0] == scores[1]) {
        D_800E81FC = 0;
    } else {
        /* Pin the byte load to the register used by both selector tests. */
        register u32 finalMode __asm__("v0") = scratch[0x2E2];
        u8 result;
        if (finalMode == 0 || finalMode - 2U < 2U) {
            result = scores[1] >= scores[0];
        } else {
            result = (scores[1] >= scores[0]) * 2;
        }
        D_800E81FC = result;
    }
    /* The dispatch reads its inputs from game state. */
    func_80057EC4();
}
