#include "GFxResource.h"
#include "GRefCountBaseImpl.h"

struct ResourceEntry {
    int tag;
    GFxResource* resource;
};

struct GMatrix2D {
    float m[6];
};

class GFxStream {
public:
    char pad0[0x15];
    unsigned char unusedBits;
    char pad16[0x12];
    int pos, end;
    char pad30[4];
    unsigned char* data;

    bool FUN_00915C40(int size);
    void FUN_00915D20();
    void FUN_009165C0(float* rect);
    void FUN_009162E0(GMatrix2D* matrix);
    void FUN_00916840(GMatrix2D* matrix);
    void FUN_00916630(unsigned char* color);
    void FUN_009166C0(unsigned char* color);

    __forceinline unsigned char ReadByte() {
        unusedBits = 0;
        if (end - pos < 1)
            FUN_00915D20();
        return data[pos++];
    }

    __forceinline unsigned short ReadWord() {
        unusedBits = 0;
        if (end - pos < 2)
            FUN_00915C40(2);
        unsigned short value = (data[pos + 1] << 8) | data[pos];
        pos += 2;
        return value;
    }
};

struct ResourceKey {
    unsigned value;
    __forceinline ResourceKey(unsigned id) : value(id) {}
    __forceinline ResourceKey(const ResourceKey& key) : value(key.value) {}
};

class ResourceTable {
public:
    bool FUN_0091A880(ResourceEntry* entry, ResourceKey key);
};

struct Data {
    char pad0[12];
    ResourceEntry res;
    unsigned color;
    float x, y, height;
    unsigned short font;

    void FUN_00943420(GFxStream* stream, int count, int glyphBits, int advanceBits);
    float FUN_009431F0();
};

class GArrayDataBase {
public:
    Data* FUN_00943D70();
};

struct Loader {
    char pad0[0x28];
    ResourceTable* table;
    char pad2C[4];
    GFxStream stream;
    char pad68[0x2a8];
    GFxStream* streamPtr;

    __forceinline ResourceTable* GetTable() { return table; }
};

void FUN_00910540(GFxStream*, const char*, ...);

class FUN_00943DB0_this {
public:
    char pad0[0x10];
    float rect[4];
    GMatrix2D matrix;
    GArrayDataBase array;

    void FUN_00943DB0(Loader*, int);
};

// Reads text bounds, a transform and style changes, then appends each glyph run.
// FUNCTION: 0x00943DB0
void FUN_00943DB0_this::FUN_00943DB0(Loader* loader, int tagType) {
    GFxStream* stream = loader->streamPtr;
    if (!stream)
        stream = &loader->stream;

    stream->FUN_009165C0(rect);
    FUN_00910540(stream, "  TextRect = { l: %f, t: %f, r: %f, b: %f }\n",
                 (double)rect[0], (double)rect[1], (double)rect[2], (double)rect[3]);
    stream->FUN_009162E0(&matrix);
    FUN_00910540(stream, "  mat:\n");
    stream->FUN_00916840(&matrix);

    unsigned glyphBits = stream->ReadByte(), advanceBits = stream->ReadByte();
    FUN_00910540(stream, "begin text records\n");

    bool pending = false;
    float height = 0;
    unsigned font = 0;
    struct Point { float x, y; };
    Point offset;
    offset.y = 0;
    ResourceEntry current = {0, 0};
    offset.x = 0;
    unsigned color;

    for (;;) {
        int n = stream->ReadByte();
        if (!n)
            break;

        if (!pending) {
            pending = true;
            bool hasFont = (n >> 3) & 1, hasColor = (n >> 2) & 1;
            bool hasY = (n >> 1) & 1, hasX = n & 1;
            FUN_00910540(stream, "  text style change\n");

            if (hasFont) {
                short raw = stream->ReadWord();
                unsigned key = (unsigned short)raw;
                font = raw & 0xffff;
                FUN_00910540(stream, "  HasFont: font id = %d\n", key);

                ResourceEntry tmp = {0, 0};
                loader->GetTable()->FUN_0091A880(&tmp, ResourceKey(key));
                if (!tmp.tag && tmp.resource)
                    ((GRefCountBaseImpl*)tmp.resource)->AddRef();
                if (!current.tag && current.resource)
                    current.resource->Release();
                current = tmp;
                if (!tmp.tag && tmp.resource)
                    tmp.resource->Release();
            }
            if (hasColor) {
                if (tagType == 11)
                    stream->FUN_00916630((unsigned char*)&color);
                else
                    stream->FUN_009166C0((unsigned char*)&color);
                FUN_00910540(stream, "  HasColor\n");
            }
            if (hasX) {
                offset.x = (short)stream->ReadWord();
                FUN_00910540(stream, "  XOffset = %g\n", (double)offset.x);
            }
            if (hasY) {
                offset.y = (short)stream->ReadWord();
                FUN_00910540(stream, "  YOffset = %g\n", (double)offset.y);
            }
            if (hasFont) {
                height = stream->ReadWord();
                FUN_00910540(stream, "  TextHeight = %g\n", (double)height);
            }
        } else {
            pending = false;
            Data* run = array.FUN_00943D70();
            if (run) {
                run->x = offset.x;
                run->y = offset.y;
                if (!current.tag && current.resource)
                    ((GRefCountBaseImpl*)current.resource)->AddRef();
                if (!run->res.tag && run->res.resource)
                    run->res.resource->Release();
                run->res = current;
                (volatile float&)run->height = height;
                run->color = color;
                (volatile unsigned short&)run->font = (unsigned short)font;
                run->FUN_00943420(stream, n, glyphBits, advanceBits);
                offset.x += run->FUN_009431F0();
            }
            FUN_00910540(stream, "  GlyphRecords: count = %d\n", n);
        }
    }

    FUN_00910540(stream, "end text records\n");
    if (!current.tag && current.resource)
        current.resource->Release();
}
