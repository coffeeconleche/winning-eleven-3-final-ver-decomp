#include "types.h"
extern u8 D_800C7DB8[],D_800C7DC8[],D_800C7DD8[],D_800C7DE8[],D_800E6C84[],D_800FF748[];
#define H(base,index) (*(u16 *)((u32)(base) + ((index) * 2)))

/* Numeric guest access views, not recovered full-array object bounds.
 * Matching-only GCC 2.7.2.SN16.3.7.0003 (-O2 -G0) product view:
 * with the retained real-product '=x'/'0' handoffs below, the first scalar
 * subword of the HI/LO pair is read with MFHI. Ordinary little-endian
 * C puts the LOW word first, so this view is deliberately compiler-specific.
 * Without the handoff this context instead folds to MULT/MFLO: do not port it.
 * Correct ordinary reference for each loaded unsigned byte n is q=n/7U,
 * r=n%7U. Equivalently for every u32 n:
 *   h=(u32)(((unsigned long long)n*0x24924925U)>>32);
 *   q=(h+((n-h)>>1))>>2; r=n-q*7U.
 * All three target products must remain MULTU/MFHI, with no product storage,
 * helpers or extra reads. Other divisions below remain ordinary C.
 */
typedef union {
    unsigned long long full;
    struct { u32 high, low; } words;
} MatchingUnsignedProduct64;

void func_8005A85C(u8 *actor, s16 *outX, s16 *outZ)
{
    /* Fresh epochs: actor address, grid address, fine offset, direction. */
    u32 guestWord = (u32)actor;
    register s16 *volatile destX __asm__("$15") = outX;
    register s16 *volatile destZ __asm__("$24") = outZ;
    u8 *bank;
    s16 sign;
    s16 zMinus, xFirst;
    u32 second;
    register s16 zPlus __asm__("$14");
    s16 scaledX, scaledZ, scaledXB, scaledZB;
    s32 resultX;
    s32 resultZ;
    register u32 direction __asm__("$12");
    u32 team;
    s32 x;
    u16 z;
    s32 xLeft, zLeft;
    s32 xRight;
    register s32 zRight __asm__("$6");
    u32 mode;
    s32 state;
    u8 *associated;

    {
    s32 side, row;
    u32 magic;
    MatchingUnsignedProduct64 firstProduct, secondProduct, thirdProduct;
    register s32 lookupByte __asm__("$2");
    u8 *lookup;
    u32 selector;
    u32 bankOffset;
    register u32 col __asm__("$10");
    register u32 first __asm__("$8");
    register u32 third __asm__("$10");
    /* Volatile views are matching-only allocation bookkeeping, not a
     * recovered runtime stack layout; every value is initialized and consumed. */
    register u32 qFirst __asm__("$5");
    register volatile u32 qSecond __asm__("$6");
    register volatile u32 qThird __asm__("$4");
    register volatile u32 rSecond __asm__("$8");
    register u32 rThird __asm__("$2");
    s32 zSum;
    register u32 rawFirst __asm__("$2");
    register u32 rawSecond __asm__("$2");
    u32 zCoarse;
    register u32 zFine __asm__("$5");
    u32 xFirstCoarse;
    u32 xFirstFine;
    u32 xSecondCoarse;
    u32 xSecondFine;
    register u8 *firstPtr __asm__("$2");
    register u8 *secondPtr __asm__("$2");
    u8 *thirdPtr;
    sign = -1;
    bank = D_800FF748;
    side = (s16)(*(u8 *)0x1F8002E0 ^ ((((u8 *)guestWord)[0x38D] - 1) / 11));

    __asm__("" : "=r"(destX), "=r"(destZ) : "0"(destX), "1"(destZ));
    lookup = (u8 *)((u32)bank + side * 26);
    bankOffset = 0xABE3;
    selector = ((u8 *)guestWord)[0x391];
    lookupByte = *(u8 *)((u32)lookup + bankOffset + selector);

    lookupByte -= 1;
    direction = ((u8 *)guestWord)[0x399];
    if (direction == 0) sign = 1;
    magic = 0x24924925U;
    col = lookupByte & 255;
    team = ((u8 *)guestWord)[0x398];
    guestWord = (u32)D_800E6C84;
    row = team * 30;
    firstPtr = (u8 *)(row + guestWord + col);
    __asm__("" : "=r"(firstPtr) : "0"(firstPtr));
    first = *firstPtr;
    firstProduct.full = (unsigned long long)first * magic;
    __asm__("" : "=x"(firstProduct.full) : "0"(firstProduct.full));
    secondPtr = (u8 *)(guestWord - 20);

    secondPtr = (u8 *)(row + (u32)secondPtr + col);
    __asm__("" : : "r"(secondPtr));
    guestWord -= 10;
    thirdPtr = (u8 *)(row + guestWord + col);
    second = *secondPtr;
    third = *thirdPtr;
    qFirst = firstProduct.words.high;
    qFirst = (qFirst + ((first - qFirst) >> 1)) >> 2;

    secondProduct.full = (unsigned long long)second * magic;
    __asm__("" : "=r"(qFirst), "=x"(secondProduct.full) : "0"(qFirst), "1"(secondProduct.full));
    rawFirst = first - qFirst * 7;
    guestWord = rawFirst & 255;

    qFirst &= 255;
    qFirst *= 2;
    guestWord *= 2;
    zCoarse = *(u16 *)((u32)D_800C7DD8 + qFirst);
    zFine = *(u16 *)((u32)D_800C7DE8 + guestWord);
    guestWord = direction;

    zSum = zCoarse + zFine;
    __asm__("" : "=x"(secondProduct.full) : "0"(secondProduct.full), "r"(zSum));
    qSecond = secondProduct.words.high;
    __asm__("" : : "r"(qSecond));
    zPlus = zSum + 1536;
    __asm__("" : : "r"(zPlus));
    rawSecond = second - qSecond;

    thirdProduct.full = (unsigned long long)third * magic;
    __asm__("" : "=r"(rawSecond) : "0"(rawSecond), "x"(thirdProduct.full));
    rawSecond >>= 1;
    qSecond = (qSecond + rawSecond) >> 2;
    rawSecond = second - qSecond * 7;
    rSecond = rawSecond & 255;
    __asm__("" : "=r"(rSecond) : "0"(rSecond));
    qSecond &= 255;
    qSecond *= 2;
    rSecond *= 2;

    xFirstCoarse = *(u16 *)((u32)D_800C7DB8 + qSecond);
    __asm__("" : "=x"(thirdProduct.full) : "0"(thirdProduct.full), "r"(xFirstCoarse));
    qThird = thirdProduct.words.high;
    qThird = (qThird + ((third - qThird) >> 1)) >> 2;
    rThird = third - qThird * 7;

    zMinus = zSum - 1536;
    xFirstFine = *(u16 *)((u32)D_800C7DC8 + rSecond);
    xSecondCoarse = H(D_800C7DB8,qThird & 255);
    xSecondFine = H(D_800C7DC8,rThird & 255);
    xFirst = xFirstCoarse + xFirstFine;
    second = xSecondCoarse + xSecondFine;
    mode = *(u8 *)0x1F80029A;
    }
    if (mode != 1) {
        associated = *(u8 **)0x1F8002F4;
        x = *(u16 *)(associated + 2);
        z = *(u16 *)(associated + 6);
    } else {
      state = *(s32 *)0x1F8002B0;
      if (state == mode) {
        if (*(u8 *)(0x1F8002CF + team) == state) {
            s32 displacement;
            displacement = sign * 1536;
            x = *(u16 *)0x1F8000FE - displacement;
            z = *(u16 *)0x1F800100;
        } else {
            x = *(u16 *)0x1F8000FE;
            z = *(u16 *)0x1F800100;
        }
      } else {
        register s32 selectedWord __asm__("$4");
        x = *(s16 *)0x1F8002B8;
        if (x != 32767) {
            selectedWord = x;
            __asm__("" : : "r"(selectedWord));
            x = selectedWord;
            z = *(u16 *)0x1F8002BA;
        } else {
            x = *(u16 *)0x1F80004A;
            z = *(u16 *)0x1F80007A;
        }
      }
    }
    if (guestWord != 0) {
        s32 numeratorX;
        register s32 signedZPlus __asm__("$4");
        register s32 zRightWeight __asm__("$2");
        s16 inputX;
        inputX = x;
        scaledX = -(inputX * 20 / 13088);

        xLeft = (s16)xFirst * (20 - scaledX);
        scaledZ = (s16)z * 25 / 8448;
        xRight = (s16)second * (scaledX + 20);
        zLeft = (s16)zMinus * (scaledZ + 25);
        signedZPlus = zPlus;

        zRightWeight = 25;

        zRightWeight -= scaledZ;
        numeratorX = -(xLeft + xRight);
        zRight = signedZPlus * zRightWeight;
        {
        register s32 numeratorZ __asm__("$2");
        s32 quotientX;
        s32 quotientZ;
        quotientX = numeratorX / 40;
        numeratorZ = -(zLeft + zRight);
        quotientZ = numeratorZ / 50;
        resultX = quotientX;
        resultZ = quotientZ;
        }
    } else {
        s32 numeratorX;
        register s32 signedZPlus __asm__("$4");
        register s32 zRightWeight __asm__("$2");
        s16 inputX;
        inputX = x;
        scaledXB = inputX * 20 / 13088;

        xLeft = (s16)xFirst * (20 - scaledXB);
        scaledZB = -((s16)z * 25) / 8448;
        xRight = (s16)second * (scaledXB + 20);
        zLeft = (s16)zMinus * (scaledZB + 25);
        signedZPlus = zPlus;

        zRightWeight = 25;

        zRightWeight -= scaledZB;
        numeratorX = xLeft + xRight;
        zRight = signedZPlus * zRightWeight;
        {
        register s32 numeratorZ __asm__("$2");
        s32 quotientX;
        s32 quotientZ;
        quotientX = numeratorX / 40;
        numeratorZ = zLeft + zRight;
        quotientZ = numeratorZ / 50;
        resultX = quotientX;
        resultZ = quotientZ;
        }
    }
    if ((s16)resultX < -12960) {
        resultX = -12960;
        goto clampedX;
    }
    if ((s16)resultX >= 12961) {
        resultX = 12960;
    }
clampedX:
    if ((s16)resultZ >= 8321) resultZ = 8320;
    else if ((s16)resultZ < -8320) resultZ = -8320;
    /* Preserve native X-then-Z stores, including aliased destinations. */
    *destX = resultX;
    *destZ = resultZ;
}
