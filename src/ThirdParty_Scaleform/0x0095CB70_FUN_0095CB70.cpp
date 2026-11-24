#include "gfx/GRefCount.h"
#include "GColor.h"  // verified class header (tools/adopt.py)
#include "GFxGradientData.h"  // verified class header (tools/adopt.py)
#include "GFxStream.h"  // verified class header (tools/adopt.py)
inline void* __cdecl operator new(unsigned, void* p, int) { return p; }
struct GMatrix2D { char data[24]; };
struct ResourceEntry { int data[2]; };
struct RefHandle { int data[2]; RefHandle* Assign(const RefHandle&); };
struct ResourceKey {
    unsigned value;
    ResourceKey(unsigned v) : value(v) {}
    ResourceKey(const ResourceKey& r) : value(r.value) {}
};
struct ResourceTable { bool FUN_0091A880(ResourceEntry*, ResourceKey); };
// Stream entry points not yet declared in the shared header.
extern void FUN_00915D20();
extern bool FUN_00915C40();
extern void FUN_009162E0();
extern void FUN_009166C0();
extern void FUN_00916700();
extern void FUN_009CEFE0();

// Preserve the nontrivial by-value color argument used by this call site.
struct ColorArgument : GColor {
    ColorArgument(const GColor& color) { value = color.value; }
    ColorArgument(const ColorArgument& color) { value = color.value; }
};

__forceinline unsigned char ReadByte(GFxStream* stream) {
    reinterpret_cast<unsigned char*>(&stream->unk14)[1] = 0;
    if (stream->unk2C - stream->unk28 < 1)
        reinterpret_cast<void (__thiscall *)(GFxStream*)>(FUN_00915D20)(stream);
    return reinterpret_cast<unsigned char*>(stream->unk34)[stream->unk28++];
}

__forceinline unsigned short ReadWord(GFxStream* stream) {
    reinterpret_cast<unsigned char*>(&stream->unk14)[1] = 0;
    if (stream->unk2C - stream->unk28 < 2)
        reinterpret_cast<bool (__thiscall *)(GFxStream*, int)>(FUN_00915C40)(stream, 2);
    unsigned short value = reinterpret_cast<unsigned char*>(stream->unk34)[stream->unk28] | (reinterpret_cast<unsigned char*>(stream->unk34)[stream->unk28 + 1] << 8);
    stream->unk28 += 2;
    return value;
}

struct Reader {
    char pad0[0x28];
    ResourceTable* table;
    char pad2C[4];
    GFxStream stream;
    char pad68[0x310 - 0x30 - sizeof(GFxStream)];
    GFxStream* other;
};

struct Output {
    int data[2];
    void FUN_009CE1E0(Reader*, int);
};


struct FillStyle {
    unsigned char type;
    char pad1[3];
    union { unsigned color; GFxGradientData* gradient; };
    RefHandle handle;
    GMatrix2D matrix;
};

void FUN_00910540(GFxStream*, const char*, ...);

// Reads the starting and ending fill styles for a morph shape.
// FUNCTION: 0x0095CB70
void __stdcall FUN_0095CB70(Reader* reader, int version, FillStyle* start, FillStyle* end) {
    GFxStream* stream;
    if (!reader->other)
        stream = &reader->stream;
    else
        stream = reader->other;

    unsigned char type = ReadByte(stream);
    start->type = type;
    end->type = type;
    FUN_00910540(stream, "morph fill style type = 0x%X\n", start->type);
    if (!start->type) {
        struct ColorPair { GColor start, end; } colors;
        reinterpret_cast<void (__thiscall *)(GFxStream*, unsigned char*)>(FUN_009166C0)(stream, (unsigned char*)&colors.start);
        reinterpret_cast<void (__thiscall *)(GFxStream*, unsigned char*)>(FUN_009166C0)(stream, (unsigned char*)&colors.end);
        start->color = colors.start.value;
        end->color = colors.end.value;
        FUN_00910540(stream, "morph fill style begin color: ");
        reinterpret_cast<void (__thiscall *)(GFxStream*, ColorArgument)>(FUN_00916700)(stream, colors.start);
        FUN_00910540(stream, "morph fill style end color: ");
        reinterpret_cast<void (__thiscall *)(GFxStream*, ColorArgument)>(FUN_00916700)(stream, colors.end);
        return;
    }

    if (start->type & 0x10) {
        reinterpret_cast<void (__thiscall *)(GFxStream*, GMatrix2D*)>(FUN_009162E0)(stream, &start->matrix);
        reinterpret_cast<void (__thiscall *)(GFxStream*, GMatrix2D*)>(FUN_009162E0)(stream, &end->matrix);
        unsigned char count = ReadByte(stream);
        struct { unsigned reserved; unsigned char linearRGB; } flags;
        flags.linearRGB = 0;
        if (version == 0x54 || start->type == 0x13) {
            if (count & 0x10)
                flags.linearRGB = 1;
            count &= 15;
        }

        void* storage = GMemory::Alloc(sizeof(GFxGradientData));
        GFxGradientData* gradient;
        if (storage) {
            ((GFxGradientData*)storage)->RefCount = GFC_REFCOUNT_KEY1;
            ((GFxGradientData*)storage)->pRefCountImpl = (GRefCountImpl*)UPInt(GFC_REFCOUNT_KEY2);
            gradient = reinterpret_cast<GFxGradientData* (__thiscall *)(GFxGradientData*, unsigned char, unsigned short, unsigned char)>(FUN_009CEFE0)(static_cast<GFxGradientData*>(storage), start->type, count, flags.linearRGB);
        } else {
            gradient = 0;
        }
        start->gradient = gradient;

        storage = GMemory::Alloc(sizeof(GFxGradientData));
        if (storage) {
            ((GFxGradientData*)storage)->RefCount = GFC_REFCOUNT_KEY1;
            ((GFxGradientData*)storage)->pRefCountImpl = (GRefCountImpl*)UPInt(GFC_REFCOUNT_KEY2);
            gradient = reinterpret_cast<GFxGradientData* (__thiscall *)(GFxGradientData*, unsigned char, unsigned short, unsigned char)>(FUN_009CEFE0)(static_cast<GFxGradientData*>(storage), end->type, count, flags.linearRGB);
        } else {
            gradient = 0;
        }
        end->gradient = gradient;

        if (!start->gradient || !end->gradient) {
            start->type = 0;
            end->type = 0;
            return;
        }
        for (unsigned i = 0; i < count; ++i) {
            static_cast<Output*>(start->gradient->data)[i].FUN_009CE1E0(reader, version);
            static_cast<Output*>(end->gradient->data)[i].FUN_009CE1E0(reader, version);
        }
        FUN_00910540(stream, "morph fsr: numGradients = %d\n", (unsigned)count);
        if (start->type == 0x13) {
            start->gradient->field_18 = (float)(short)ReadWord(stream) * 0.00390625;
            end->gradient->field_18 = (float)(short)ReadWord(stream) * 0.00390625;
        }
    } else if (start->type & 0x40) {
        unsigned id = ReadWord(stream);
        FUN_00910540(stream, "morph fsr BitmapChar = %d\n", id);
        reader->table->FUN_0091A880((ResourceEntry*)&start->handle, id);
        end->handle.Assign(start->handle);
        reinterpret_cast<void (__thiscall *)(GFxStream*, GMatrix2D*)>(FUN_009162E0)(stream, &start->matrix);
        reinterpret_cast<void (__thiscall *)(GFxStream*, GMatrix2D*)>(FUN_009162E0)(stream, &end->matrix);
    }
}
