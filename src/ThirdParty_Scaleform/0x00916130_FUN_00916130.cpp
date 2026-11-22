#include "GFxStream.h"

struct StreamWindow {
    int cursor;
    int size;
    int fileEnd;

    __forceinline int Position() const { return fileEnd - size + cursor; }
};

struct TagState {
    int tagEnds[2];
    int tagDepth;
    StreamWindow window;
    unsigned char* buffer;
};

struct GFxStreamOperations : GFxStream {
    __forceinline TagState& Tags() { return *reinterpret_cast<TagState*>(&unk1C); }
    bool FUN_00915C40(int requested);
    bool FUN_00915AF0();

    __forceinline unsigned short Read16(int remaining) {
        reinterpret_cast<unsigned char*>(&unk14)[1] = 0;
        if (remaining < 2)
            FUN_00915C40(2);
        int cursor = Tags().window.cursor;
        unsigned short value = (Tags().buffer[cursor + 1] << 8) | Tags().buffer[cursor];
        Tags().window.cursor = cursor + 2;
        return value;
    }

    __forceinline unsigned Read32() {
        reinterpret_cast<unsigned char*>(&unk14)[1] = 0;
        if (Tags().window.size - Tags().window.cursor < 4)
            FUN_00915C40(4);
        int cursor = Tags().window.cursor;
        unsigned value = (((Tags().buffer[cursor + 3] << 8 | Tags().buffer[cursor + 2]) << 8
                            | Tags().buffer[cursor + 1]) << 8) | Tags().buffer[cursor];
        Tags().window.cursor = cursor + 4;
        return value;
    }

    int FUN_00916130(int* out);
};

void FUN_00910540(GFxStream*, const char*, ...);

// Reads the tag type and length, records the header and payload offsets, and pushes the tag end.
// FUNCTION: 0x00916130
int GFxStreamOperations::FUN_00916130(int* out) {
    int size = Tags().window.size;
    int cursor = Tags().window.cursor;
    int offset = Tags().window.fileEnd;
    offset -= size;
    offset += cursor;

    int header = Read16(size - cursor);
    int type = header >> 6;
    int length = header & 0x3f;
    if (length == 0x3f)
        length = Read32();

    out[1] = offset;
    out[0] = type;
    out[2] = length;
    out[3] = Tags().window.Position();
    if (FUN_00915AF0())
        FUN_00910540(this, "---------------Tag type = %d, Tag length = %d, offset = %d\n",
                     type, length, offset);

    Tags().tagEnds[Tags().tagDepth] = Tags().window.Position() + length;
    ++Tags().tagDepth;
    return type;
}
