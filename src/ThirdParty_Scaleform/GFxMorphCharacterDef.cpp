#include "gfx/GRefCount.h"
#include "GColor.h"  // verified class header (tools/adopt.py)
#include "GFxGradientData.h"  // verified class header (tools/adopt.py)
#include "GFxStream.h"  // verified class header (tools/adopt.py)

struct Wrapper;
struct Owner_0095BB00 { void FUN_0095BB00(Wrapper* obj); };
struct ScaleformValue { void FUN_009D5810(float value); };
void __fastcall FUN_009D5830(void* p);
struct GFxMorphCharacterDef {
    int pad0[0xD0 / 4];
    char* items;
    unsigned count;
    void vfunction13(Wrapper* obj, float value);
};

inline void* __cdecl operator new(unsigned, void* p, int) { return p; }
struct ResourceEntry { int data[2]; };
struct RefHandle { int data[2]; RefHandle* Assign(const RefHandle&); };
struct ResourceKey {
    unsigned value;
    ResourceKey(unsigned v) : value(v) {}
    ResourceKey(const ResourceKey& r) : value(r.value) {}
};
struct ResourceTable { bool FUN_0091A880(ResourceEntry*, ResourceKey); };
extern void FUN_009CEFE0();

// Preserve the nontrivial by-value color argument used by this call site.
struct ColorArgument : GColor {
    ColorArgument(const GColor& color) { Raw = color.Raw; }
    ColorArgument(const ColorArgument& color) { Raw = color.Raw; }
};

struct Reader {
    char pad0[0x28];
    ResourceTable* table;
    char pad2C[4];
    char stream[0x2b4 - 0x30];
    char pad2b4[0x310 - 0x2b4];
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
    GRenderer::Matrix matrix;
};

void FUN_00910540(GFxStream*, const char*, ...);

// Reads the starting and ending fill styles for a morph shape.

// From src/ThirdParty_Scaleform/0x0095BB60_FUN_0095BB60.cpp
// FUNCTION: 0x0095BB60
void GFxMorphCharacterDef::vfunction13(Wrapper* obj, float value) {
    FUN_009D5830(obj);
    ((ScaleformValue*)obj)->FUN_009D5810(value);
    unsigned count = this->count;
    for (unsigned i = 0; i < count; ++i) {
        ((Owner_0095BB00*)(this->items + i * 0x24))->FUN_0095BB00(obj);
    }
}

// From src/ThirdParty_Scaleform/0x0095CB70_FUN_0095CB70.cpp
// FUNCTION: 0x0095CB70
void __stdcall FUN_0095CB70(Reader* reader, int version, FillStyle* start, FillStyle* end) {
    GFxStream* stream;
    if (!reader->other)
        stream = (GFxStream*)reader->stream;
    else
        stream = reader->other;

    unsigned char type = stream->ReadU8();
    start->type = type;
    end->type = type;
    FUN_00910540(stream, "morph fill style type = 0x%X\n", start->type);
    if (!start->type) {
        struct ColorPair { GColor start, end; } colors;
        stream->ReadRgba((GColor*)&colors.start);
        stream->ReadRgba((GColor*)&colors.end);
        start->color = colors.start.Raw;
        end->color = colors.end.Raw;
        FUN_00910540(stream, "morph fill style begin color: ");
        stream->LogParseClass(colors.start);
        FUN_00910540(stream, "morph fill style end color: ");
        stream->LogParseClass(colors.end);
        return;
    }

    if (start->type & 0x10) {
        stream->ReadMatrix(&start->matrix);
        stream->ReadMatrix(&end->matrix);
        unsigned char count = stream->ReadU8();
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
            reinterpret_cast<Output*>(&(*start->gradient)[i])->FUN_009CE1E0(reader, version);
            reinterpret_cast<Output*>(&(*end->gradient)[i])->FUN_009CE1E0(reader, version);
        }
        FUN_00910540(stream, "morph fsr: numGradients = %d\n", (unsigned)count);
        if (start->type == 0x13) {
            start->gradient->SetFocalRatio((float)(short)stream->ReadU16() * 0.00390625);
            end->gradient->SetFocalRatio((float)(short)stream->ReadU16() * 0.00390625);
        }
    } else if (start->type & 0x40) {
        unsigned id = stream->ReadU16();
        FUN_00910540(stream, "morph fsr BitmapChar = %d\n", id);
        reader->table->FUN_0091A880((ResourceEntry*)&start->handle, id);
        end->handle.Assign(start->handle);
        stream->ReadMatrix(&start->matrix);
        stream->ReadMatrix(&end->matrix);
    }
}
