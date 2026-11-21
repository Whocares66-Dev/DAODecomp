class GFxLogConstants {};

template<class T>
class GFxLogBase : public GFxLogConstants {
public:
    virtual ~GFxLogBase() throw() {}
    virtual bool vf04() { return true; }
};

class GFxStream : public GFxLogBase<GFxStream> {
public:
    char pad4[0x11];
    unsigned char unk15;
    char pad16[6];
    int tagEnds[2];
    int tagDepth;

    struct {
        int cursor;
        int size;
        int fileEnd;

        __forceinline int Position() const {
            return fileEnd - size + cursor;
        }
    } window;
    unsigned char* buffer;

    bool FUN_00915C40(int requested);
    bool FUN_00915AF0();

    __forceinline unsigned short Read16(int remaining) {
        unk15 = 0;
        if (remaining < 2)
            FUN_00915C40(2);
        int cursor = window.cursor;
        unsigned short value = (buffer[cursor + 1] << 8) | buffer[cursor];
        window.cursor = cursor + 2;
        return value;
    }

    __forceinline unsigned Read32() {
        unk15 = 0;
        if (window.size - window.cursor < 4)
            FUN_00915C40(4);
        int cursor = window.cursor;
        unsigned value = (((buffer[cursor + 3] << 8 | buffer[cursor + 2]) << 8
                            | buffer[cursor + 1]) << 8) | buffer[cursor];
        window.cursor = cursor + 4;
        return value;
    }

    int FUN_00916130(int* out);
};

void FUN_00910540(GFxStream*, const char*, ...);

// Reads the tag type and length, records the header and payload offsets, and pushes the tag end.
// FUNCTION: 0x00916130
int GFxStream::FUN_00916130(int* out) {
    int size = window.size;
    int cursor = window.cursor;
    int offset = window.fileEnd;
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
    out[3] = window.Position();
    if (FUN_00915AF0())
        FUN_00910540(this, "---------------Tag type = %d, Tag length = %d, offset = %d\n",
                     type, length, offset);

    tagEnds[tagDepth] = window.Position() + length;
    ++tagDepth;
    return type;
}
