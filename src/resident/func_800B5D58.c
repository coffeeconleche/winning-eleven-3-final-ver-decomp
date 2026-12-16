#include "common.h"

typedef struct {
    u16 left, top, width, height;
    const void *data;
} ImageFields;

typedef struct {
    u32 flags;
    ImageFields image;
    ImageFields palette;
} ImageHeader;

void func_800B5D58(const u8 *source, ImageHeader *output)
{
    u32 header = *(const u32 *)source;
    output->flags = header;

    /* Bit 3 indicates a palette block before the image block. */
    if ((header >> 3) & 1U) {
        const u8 *image;
        u32 offset;
        u16 height;

        source += 4;
        offset = (*(const u32 *)source >> 2) << 2;
        image = (const u8 *)((u32)source + offset);
        source += 4;
        output->palette.left = *(const u16 *)source;
        output->palette.top = *(const u16 *)(source + 2);
        source += 4;
        output->palette.width = *(const u16 *)source;
        height = *(const u16 *)(source + 2);
        source += 4;
        output->palette.data = source;
        output->palette.height = height;
        image += 4;
        output->image.left = *(const u16 *)image;
        output->image.top = *(const u16 *)(image + 2);
        image += 4;
        output->image.width = *(const u16 *)image;
        height = *(const u16 *)(image + 2);
        image += 4;
        output->image.data = image;
        output->image.height = height;
    } else {
        u16 height;

        source += 8;
        output->image.left = *(const u16 *)source;
        output->image.top = *(const u16 *)(source + 2);
        source += 4;
        output->image.width = *(const u16 *)source;
        height = *(const u16 *)(source + 2);
        source += 4;
        output->image.data = source;
        output->image.height = height;
    }
    /* Both paths meet at the original shared return. */
    __asm__("");
}
