#include "GFxFont.h"

struct Tag;
class GFxLoadProcess;

// The compacted-font header describes its base independently of GFxFont.h.
#define GFxFont GfxFontBase
#define GMemory GfxFontMemory
#define GRefCountBaseImpl GFxFontDataCompactedGfxRefImpl
#define GRefCountBase GFxFontDataCompactedGfxRefBase
#define pad60 pad60; void FUN_00961A10(GFxLoadProcess*, const Tag&)
#define vf38() const* vf38() const
#include "GFxFontDataCompactedGfx.h"
#undef vf38
#undef pad60
#undef GRefCountBase
#undef GRefCountBaseImpl
#undef GMemory
#undef GFxFont

#define unk3C unk3C; int FUN_00915D70(char*, unsigned)
#include "GFxStream.h"
#undef unk3C

#define _interlockedbittestandset _intrin_bittestandset
#define _interlockedbittestandreset _intrin_bittestandreset
#define GFxLogConstants LoadLogConstants
#define GFxLogBase LoadLogBase
#define GRefCountBaseImpl GFxLoadProcessRefImpl
#define GRefCountBase GFxLoadProcessRefBase
#include "GFxLoadProcess.h"
#undef GRefCountBase
#undef GRefCountBaseImpl
#undef GFxLogBase
#undef GFxLogConstants
#undef _interlockedbittestandreset
#undef _interlockedbittestandset

// This header supplies the complete GMemory allocation interface.
#define GRefCountBaseImpl FontDataRefImpl
#define GRefCountBase FontDataRefBase
#define GFxFont FontDataBase
#include "GFxFontData.h"
#undef GFxFont
#undef GRefCountBase
#undef GRefCountBaseImpl

struct Tag {
    unsigned pad0[2];
    unsigned size;
};

void FUN_00910540(GFxStream* stream, const char* format, ...);
void FUN_0090CDB0(GFxStream* stream, const char* format, ...);

template<class T> struct GPodVector {
    unsigned size;
    unsigned capacity;
    T* data;

    __forceinline void ClearAndReserve(unsigned n) {
        size = 0;
        if (n > capacity) {
            if (data)
                GMemory::Free(data);
            capacity = n;
            data = n ? static_cast<T*>(GMemory::Alloc(n * sizeof(T))) : 0;
        }
    }

    __forceinline void PushBack(const T& value) {
        data[size++] = value;
    }
};

template<class Container> struct GFxCompactedFont {
    char pad0[0x30];
    int unk30;
    int unk34;
    float unk38, unk3C, unk40;
    unsigned FUN_009613D0(unsigned position);
};

enum { BufferSize = 4096 };

__forceinline void ReadBytes(GPodVector<unsigned char>& bytes, GFxStream* stream, unsigned size, unsigned char* buffer) {
    bytes.ClearAndReserve(size);
    int total = 0;
    do {
        int count = (int)(size - total) > BufferSize ? BufferSize : size - total;
        int read = stream->FUN_00915D70(reinterpret_cast<char*>(buffer), count);
        total += read;
        if (read > 0) {
            // Indexing from the end preserves VC8's base and index register order.
            const unsigned char* end = buffer + BufferSize;
            for (int i = 0; i < read; ++i)
                bytes.PushBack(end[i - BufferSize]);
        }
        if (read != count) {
            FUN_0090CDB0(stream, "Could not read tag DefineCompactedFont. Broken gfx file.\n");
            break;
        }
    } while (total < (int)size);
}

// Reads the DefineCompactedFont payload and copies its metrics into the font.
// FUNCTION: 0x00961A10
void GFxFontDataCompactedGfx::FUN_00961A10(GFxLoadProcess* input, const Tag& tag) {
    GFxStream* stream = !input->unk310 ? reinterpret_cast<GFxStream*>(&input->stream) : reinterpret_cast<GFxStream*>(input->unk310);
    FUN_00910540(stream, "reading DefineCompactedFont:\n");

    unsigned size = tag.size - 2;
    unsigned char* buffer = static_cast<unsigned char*>(GMemory::Alloc(BufferSize));
    ReadBytes(*reinterpret_cast<GPodVector<unsigned char>*>(pad24), stream, size, buffer);

    typedef GFxCompactedFont<GPodVector<unsigned char> > CompactedFont;
    reinterpret_cast<CompactedFont*>(&data)->FUN_009613D0(0);
    reinterpret_cast<float&>(pad[5]) = *reinterpret_cast<float*>(reinterpret_cast<char*>(this) + 0x70);
    reinterpret_cast<float&>(pad[3]) = *reinterpret_cast<float*>(reinterpret_cast<char*>(this) + 0x68);
    reinterpret_cast<float&>(pad[4]) = *reinterpret_cast<float*>(reinterpret_cast<char*>(this) + 0x6c);
    FUN_00910540(stream, "read font \"%s\"\n", static_cast<const char*>(vf38()));
    pad[6] = *reinterpret_cast<int*>(reinterpret_cast<char*>(this) + 0x60);
    if (buffer)
        GMemory::Free(buffer);
}
