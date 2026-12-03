// The original translation unit of the object 0x00000000..0xFFFFFFFF (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxPathDataStorage.h"

extern const unsigned char g_gfxEdgeTypeBits[16];

// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GMemory.h"
#include "gfx/GContainers.h"
#include "Math/VectorUA4f.h" // verified class header (tools/adopt.py)
#include <string.h>

struct Curve
{
    char pad[12];
    float x, y;
    float *points;
    unsigned count;
    char pad2[8];
};

class GFxMorphCharacterDef
{
  public:
    char pad[0xd0];
    Curve *curves;
    unsigned count;
    void FUN_0095C640(float *);
};

__forceinline float minimum(float a, float b)
{
    return a < b ? a : b;
}

__forceinline float maximum(float a, float b)
{
    return a > b ? a : b;
}

__forceinline void bounds(float *b, float x, float y)
{
    b[0] = minimum(b[0], x);
    b[1] = minimum(b[1], y);
    b[2] = maximum(b[2], x);
    b[3] = maximum(b[3], y);
}

__forceinline float extremum(float a, float b, float c)
{
    float d = b * 2.0 - a - c;
    return d == 0.0 ? -1.0 : (b - a) / d;
}

__forceinline float lerp(float a, float b, float t)
{
    return (b - a) * t + a;
}

__forceinline void evaluate(float *out, float x, float y, float cx, float cy, float *p, float t)
{
    float a = lerp(x, cx, t), b = lerp(y, cy, t);
    float ex = lerp(a, lerp(cx, p[2], t), t), ey = lerp(b, lerp(cy, p[3], t), t);
    bounds(out, ex, ey);
}

// Computes the bounds of quadratic curves.

struct GFxZeroQuad
{
    float x, y, z, w;
    GFxZeroQuad();
};

GFxZeroQuad::GFxZeroQuad()
{
    x = 0.0f;
    y = 0.0f;
    z = 0.0f;
    w = 0.0f;
}

struct GFxArrayData
{
    Math::VectorUA4f *data;
    unsigned size;
    unsigned capacity;
    void FUN_009229C0(unsigned);
    void FUN_0095CEE0(unsigned);
    __forceinline void ClearCapacity()
    {
        unsigned mode = capacity >> 30;
        if (mode)
        {
            if ((unsigned char)(mode >> 1) & 1)
            {
                if ((capacity & 0x3fffffff) > 0)
                    return;
            }
            if (mode & 1)
                return;
        }
        capacity &= 0xc0000000;
        if (data)
            GMemory::Free(data);
        data = 0;
    }
};

// Resizes the array and constructs newly added vectors.

// Scaleform paged-byte cursor: reads the next packed values from a
// PagedByteReader into this object's fields, then splits the flag word at
// +0x1c.

struct PagedByteDir
{
    char pad0[0xc];
    signed char **pages;
};

class PagedByteReader
{
  public:
    PagedByteDir *dir;
    unsigned Read(unsigned idx, int *out);
};

// Stand-in for the caller's class: a PagedByteReader at +0, then the fields the
// function uses.
class PagedByteCursor : public PagedByteReader
{
  public:
    unsigned pos;      // +0x04
    char pad8[0x8];    // +0x08
    int v10;           // +0x10
    int v14;           // +0x14
    int flag18;        // +0x18
    unsigned v1c;      // +0x1c
    unsigned v20;      // +0x20
    unsigned char b24; // +0x24

    unsigned FUN_0095DEE0(unsigned idx, unsigned *out);
    void FUN_0095E000();
};

// The caller at 0x009613D0 also uses this decoder at +0x10 in its font.
struct FUN_0095E070_Data
{
    const GPodVector<unsigned char> *buffer;

    __forceinline unsigned readSigned(unsigned offset, int *out) const
    {
        const signed char *cur = reinterpret_cast<const signed char *>(&(*buffer)[offset]);
        int low = *cur;
        if (!(low & 1))
        {
            *out = low >> 1;
            return 1;
        }
        *out = (static_cast<signed char>((*buffer)[offset + 1]) << 7) | ((low >> 1) & 0x7f);
        return 2;
    }

    unsigned FUN_0095E070(unsigned offset, unsigned *value);
};

// The four shorts are unpacked by 0x0095F220 and converted by 0x0095F310.
struct FUN_0095F310_Data
{
    FUN_0095E070_Data decoder;
    unsigned pos;
    short bounds[4];
    int moveX, moveY;
    unsigned pathsLeft, edgesLeft, edgePos;
    bool inlineEdges;
    void FUN_0095E110();
};

// Reads the start point and locates the edge data for the next glyph contour.

struct PageTable
{
    int pad[3];
    unsigned char **pages;
};

struct Decoder
{
    PageTable *table;
    int decode(unsigned value, unsigned *out);
};

// Returns the number of bytes consumed while decoding one packed value.

struct Font
{
    void **vtable;
    char pad04[0x18];
    union {
        unsigned char flagsByte;
        volatile unsigned flags;
    };
};

struct FontState
{
    char pad00[0xc];
    Font *font;
    char pad10[0x18];
    short unk28, unk2A;
    unsigned short FUN_0095E7D0(unsigned short);
};

unsigned short __fastcall FUN_0095E7D0(void *, void *, int);

void __cdecl FUN_00917490(char *, const char *, ...);

// Finds hinting characters for a font and reports when none are available.

typedef GPodBVector<unsigned char, 12> PageStore;

template <class T> struct GFxCompactedFont
{
    int pad0[4];
    T *store;
    int unk14;
    int unk18;
    int count;
    unsigned dataOffset;

    float FUN_0095ED40(unsigned first, unsigned second);
};

static __forceinline unsigned ReadWord(PageStore *store, unsigned offset)
{
    unsigned high = store->at(offset + 1);
    unsigned low = store->at(offset);
    return (high << 8) | low;
}

// Searches six-byte records for a pair of character codes and returns the
// signed kerning adjustment.

struct Entry
{
    unsigned short key, value;
};

struct Array
{
    Entry *data;
    int size;
    __forceinline Entry &operator[](int i)
    {
        return data[i];
    }
};

__forceinline void Swap(Entry &a, Entry &b)
{
    Entry t = a;
    a = b;
    b = t;
}

// Sorts entries by their unsigned 16-bit keys.

struct Data
{
    int pad[2];
    signed char *bytes;
    __forceinline unsigned Decode(unsigned offset, int &out) const
    {
        const signed char *b = bytes + offset;
        int v = b[0];
        if (!(v & 1))
        {
            out = v >> 1;
            return 1;
        }
        out = (bytes[offset + 1] << 7) | ((v >> 1) & 0x7f);
        return 2;
    }
};

struct Reader
{
    Data *data;
    int pos;
    short values[4];
    void FUN_0095F220(int p);
};

// Reads four variable-length signed values from the data buffer.

typedef struct
{
    unsigned FUN_0095E230(unsigned, unsigned char *) const;
    unsigned FUN_0095F3D0(unsigned, int *) const;
} Unnamed;

// FUNCTION: 0x0095DDF0 GFxPathDataDecoder<GPodBVector<unsigned char,12> >::ReadUInt32fixlen
template UInt GFxPathDataDecoder<GPodBVector<UByte, 12> >::ReadUInt32fixlen(UInt) const;

// FUNCTION: 0x0095DE70
template <class ContainerType> UInt GFxPathDataDecoder<ContainerType>::ReadSInt15(UInt pos, SInt *value) const
{
    SInt first = SByte(Data->valueAt(pos));
    if (!(first & 1))
    {
        *value = first >> 1;
        return 1;
    }
    *value = (SInt(SByte(Data->valueAt(pos + 1))) << 7) | ((first >> 1) & 0x7f);
    return 2;
}

template UInt GFxPathDataDecoder<GPodBVector<UByte, 12> >::ReadSInt15(UInt, SInt *) const;

// FUNCTION: 0x0095DEE0
template <class ContainerType> UInt GFxPathDataDecoder<ContainerType>::ReadUInt30(UInt pos, UInt *v) const
{
    UInt t = Data->valueAt(pos);
    switch (t & 3)
    {
    case 0:
        *v = t >> 2;
        return 1;
    case 1:
        *v = (t >> 2) | (UInt(Data->valueAt(pos + 1)) << 6);
        return 2;
    case 2:
        *v = (t >> 2) | (UInt(Data->valueAt(pos + 1)) << 6) | (UInt(Data->valueAt(pos + 2)) << 14);
        return 3;
    default:
        *v = (t >> 2) | (UInt(Data->valueAt(pos + 1)) << 6) | (UInt(Data->valueAt(pos + 2)) << 14) |
             (UInt(Data->valueAt(pos + 3)) << 22);
        return 4;
    }
}

template UInt GFxPathDataDecoder<GPodBVector<UByte, 12> >::ReadUInt30(UInt pos, UInt *v) const;

// FUNCTION: 0x0095E070
template <> UInt GFxPathDataDecoder<GPodVector<UByte> >::ReadUInt30(UInt offset, UInt *result) const
{
    const GPodVector<UByte> &bytes = *Data;
    unsigned char first = bytes[offset];
    switch (first & 3)
    {
    case 0:
        *result = first >> 2;
        return 1;
    case 1:
        *result = (bytes[offset + 1] << 6) | (first >> 2);
        return 2;
    case 2: {
        unsigned upper = (bytes[offset + 2] << 8) | bytes[offset + 1];
        *result = (upper << 6) | (first >> 2);
        return 3;
    }
    default: {
        unsigned upper = (bytes[offset + 3] << 16) | (bytes[offset + 2] << 8) | bytes[offset + 1];
        *result = (upper << 6) | (first >> 2);
        return 4;
    }
    }
}

// From src/ThirdParty_Scaleform/0x0095E110_FUN_0095E110.cpp
// FUNCTION: 0x0095E110
void FUN_0095F310_Data::FUN_0095E110()
{
    if (pathsLeft)
    {
        pos += decoder.readSigned(pos, &moveX);
        pos += decoder.readSigned(pos, &moveY);

        pos += decoder.FUN_0095E070(pos, &edgesLeft);
        edgePos = pos;
        inlineEdges = true;
        if (edgesLeft & 1)
        {
            edgePos = edgesLeft >> 1;
            edgePos += decoder.FUN_0095E070(edgePos, &edgesLeft);
            inlineEdges = false;
        }
        edgesLeft >>= 1;
    }
}

// FUNCTION: 0x0095E1D0
template <class ContainerType> UInt GFxPathDataDecoder<ContainerType>::ReadUInt15(UInt pos, UInt *value) const
{
    UInt first = Data->valueAt(pos);
    if (!(first & 1))
    {
        *value = first >> 1;
        return 1;
    }
    UInt second = Data->valueAt(pos + 1);
    *value = (second << 7) | (first >> 1);
    return 2;
}

template UInt GFxPathDataDecoder<GPodBVector<UByte, 12> >::ReadUInt15(UInt, UInt *) const;

// FUNCTION: 0x0095E230
template <class ContainerType> UInt GFxPathDataDecoder<ContainerType>::ReadRawEdge(UInt pos, UByte *out) const
{
    UByte *begin = out;
    *begin++ = Data->valueAt(pos);
    UInt count = g_gfxEdgeTypeBits[begin[-1] & 15];
    UInt remaining = count;
    ++pos;
    ++out;
    while (remaining > 0)
    {
        *out++ = Data->valueAt(pos++);
        --remaining;
    }
    return count + 1;
}

template UInt GFxPathDataDecoder<GPodBVector<UByte, 12> >::ReadRawEdge(UInt, UByte *) const;

// FUNCTION: 0x0095E2B0
template <> UInt GFxPathDataDecoder<GPodVector<UByte> >::ReadRawEdge(UInt pos, UByte *out) const
{
    unsigned char *begin = out;
    *begin++ = (*Data)[pos];
    unsigned count = g_gfxEdgeTypeBits[begin[-1] & 15];
    ++pos;
    ++out;
    for (unsigned i = 0; i < count; ++i)
    {
        *out++ = (*Data)[pos++];
    }
    return count + 1;
}

// FUNCTION: 0x0095F3D0
template <> UInt GFxPathDataDecoder<GPodBVector<UByte, 12> >::ReadEdge(UInt pos, SInt *out) const
{
    UByte bytes[10];
    UInt length = ReadRawEdge(pos, bytes);
    switch (bytes[0] & 15)
    {
    case 0:
        out[0] = 0;
        out[1] = ((SByte)bytes[1] << 4) | (bytes[0] >> 4);
        break;
    case 1:
        out[0] = 0;
        out[1] = (((SByte)bytes[2] << 8) | bytes[1]) << 4 | (bytes[0] >> 4);
        break;
    case 2:
        out[0] = 1;
        out[1] = ((SByte)bytes[1] << 4) | (bytes[0] >> 4);
        break;
    case 3:
        out[0] = 1;
        out[1] = (((SByte)bytes[2] << 8) | bytes[1]) << 4 | (bytes[0] >> 4);
        break;
    case 4:
        out[0] = 2;
        out[1] = ((SByte)(bytes[1] << 6) | (bytes[0] >> 2)) >> 2;
        out[2] = (SByte)bytes[1] >> 2;
        break;
    case 5:
        out[0] = 2;
        out[1] = ((SByte)(bytes[1] << 2) << 2) | (bytes[0] >> 4);
        out[2] = (bytes[1] >> 6) | ((SByte)bytes[2] << 2);
        break;
    case 6:
        out[0] = 2;
        out[1] = (((SByte)(bytes[2] << 6) << 2) | bytes[1]) << 4 | (bytes[0] >> 4);
        out[2] = (bytes[2] >> 2) | ((SByte)bytes[3] << 6);
        break;
    case 7:
        out[1] = (((SByte)(bytes[2] << 2) << 6) | bytes[1]) << 4 | (bytes[0] >> 4);
        out[0] = 2;
        out[2] = ((((SByte)bytes[4] << 8) | bytes[3]) << 2) | (bytes[2] >> 6);
        break;
    case 8:
        out[1] = ((SByte)(bytes[1] << 7) | (bytes[0] >> 1)) >> 3;
        out[2] = (SByte)(bytes[1] << 2) >> 3;
        out[0] = 3;
        out[3] = ((bytes[1] >> 3) | (SByte)(bytes[2] << 5)) >> 3;
        out[4] = (SByte)bytes[2] >> 3;
        break;
    case 9:
        out[1] = ((SByte)(bytes[1] << 5) | (bytes[0] >> 3)) >> 1;
        out[2] = ((bytes[1] >> 2) | (SByte)(bytes[2] << 6)) >> 1;
        out[0] = 3;
        out[3] = ((bytes[2] >> 1) | (SByte)(bytes[3] << 7)) >> 1;
        out[4] = (SByte)bytes[3] >> 1;
        break;
    case 10:
        out[0] = 3;
        out[1] = ((SByte)(bytes[1] << 3) << 1) | (bytes[0] >> 4);
        out[2] = ((SByte)(bytes[2] << 2) << 1) | (bytes[1] >> 5);
        out[3] = ((SByte)(bytes[3] << 1) << 1) | (bytes[2] >> 6);
        out[4] = (bytes[3] >> 7) | ((SByte)bytes[4] << 1);
        break;
    case 11:
        out[0] = 3;
        out[1] = ((SByte)(bytes[1] << 1) << 3) | (bytes[0] >> 4);
        out[2] = (((SByte)(bytes[3] << 6) << 2) | bytes[2]) << 1 | (bytes[1] >> 7);
        out[3] = ((SByte)(bytes[4] << 3) << 3) | (bytes[3] >> 2);
        out[4] = (bytes[4] >> 5) | ((SByte)bytes[5] << 3);
        break;
    case 12:
        out[0] = 3;
        out[1] = (((SByte)(bytes[2] << 7) << 1) | bytes[1]) << 4 | (bytes[0] >> 4);
        out[2] = ((SByte)(bytes[3] << 2) << 5) | (bytes[2] >> 1);
        out[3] = (((SByte)(bytes[5] << 5) << 3) | bytes[4]) << 2 | (bytes[3] >> 6);
        out[4] = (bytes[5] >> 3) | ((SByte)bytes[6] << 5);
        break;
    case 13:
        out[0] = 3;
        out[1] = (((SByte)(bytes[2] << 5) << 3) | bytes[1]) << 4 | (bytes[0] >> 4);
        out[2] = (((SByte)(bytes[4] << 6) << 2) | bytes[3]) << 5 | (bytes[2] >> 3);
        out[3] = (((SByte)(bytes[6] << 7) << 1) | bytes[5]) << 6 | (bytes[4] >> 2);
        out[4] = (bytes[6] >> 1) | ((SByte)bytes[7] << 7);
        break;
    case 14:
        out[0] = 3;
        out[1] = (((SByte)(bytes[2] << 3) << 5) | bytes[1]) << 4 | (bytes[0] >> 4);
        out[2] = (((SByte)(bytes[4] << 2) << 6) | bytes[3]) << 3 | (bytes[2] >> 5);
        out[3] = (((SByte)(bytes[6] << 1) << 7) | bytes[5]) << 2 | (bytes[4] >> 6);
        out[4] = ((((SByte)bytes[8] << 8) | bytes[7]) << 1) | (bytes[6] >> 7);
        break;
    case 15:
        out[0] = 3;
        out[1] = (((SByte)(bytes[2] << 1) << 7) | bytes[1]) << 4 | (bytes[0] >> 4);
        out[2] = (((((SByte)(bytes[5] << 6) << 2) | bytes[4]) << 8) | bytes[3]) << 1 | (bytes[2] >> 7);
        out[3] = (((SByte)(bytes[7] << 3) << 5) | bytes[6]) << 6 | (bytes[5] >> 2);
        out[4] = ((((SByte)bytes[9] << 8) | bytes[8]) << 3) | (bytes[7] >> 5);
        break;
    }
    return length;
}

// FUNCTION: 0x0095F9A0
template <> UInt GFxPathDataDecoder<GPodVector<UByte> >::ReadEdge(UInt pos, SInt *out) const
{
    UByte bytes[11];
    UInt length = ReadRawEdge(pos, bytes);
    switch (bytes[0] & 15)
    {
    case 0:
        out[0] = 0;
        out[1] = ((SByte)bytes[1] << 4) | (bytes[0] >> 4);
        break;
    case 1:
        out[0] = 0;
        out[1] = (((SByte)bytes[2] << 8) | bytes[1]) << 4 | (bytes[0] >> 4);
        break;
    case 2:
        out[0] = 1;
        out[1] = ((SByte)bytes[1] << 4) | (bytes[0] >> 4);
        break;
    case 3:
        out[0] = 1;
        out[1] = (((SByte)bytes[2] << 8) | bytes[1]) << 4 | (bytes[0] >> 4);
        break;
    case 4:
        out[0] = 2;
        out[1] = ((SByte)(bytes[1] << 6) | (bytes[0] >> 2)) >> 2;
        out[2] = (SByte)bytes[1] >> 2;
        break;
    case 5:
        out[0] = 2;
        out[1] = ((SByte)(bytes[1] << 2) << 2) | (bytes[0] >> 4);
        out[2] = (bytes[1] >> 6) | ((SByte)bytes[2] << 2);
        break;
    case 6:
        out[0] = 2;
        out[1] = (((SByte)(bytes[2] << 6) << 2) | bytes[1]) << 4 | (bytes[0] >> 4);
        out[2] = (bytes[2] >> 2) | ((SByte)bytes[3] << 6);
        break;
    case 7:
        out[1] = (((SByte)(bytes[2] << 2) << 6) | bytes[1]) << 4 | (bytes[0] >> 4);
        out[0] = 2;
        out[2] = (((SByte)bytes[4] << 8) | bytes[3]) << 2 | (bytes[2] >> 6);
        break;
    case 8:
        out[1] = ((SByte)(bytes[1] << 7) | (bytes[0] >> 1)) >> 3;
        out[2] = (SByte)(bytes[1] << 2) >> 3;
        out[0] = 3;
        out[3] = ((bytes[1] >> 3) | (SByte)(bytes[2] << 5)) >> 3;
        static_cast<volatile SInt *>(out)[4] = (SByte)bytes[2] >> 3;
        break;
    case 9:
        out[1] = ((SByte)(bytes[1] << 5) | (bytes[0] >> 3)) >> 1;
        out[2] = ((bytes[1] >> 2) | (SByte)(bytes[2] << 6)) >> 1;
        out[0] = 3;
        out[3] = ((bytes[2] >> 1) | (SByte)(bytes[3] << 7)) >> 1;
        static_cast<volatile SInt *>(out)[4] = (SByte)bytes[3] >> 1;
        break;
    case 10:
        out[1] = ((SByte)(bytes[1] << 3) << 1) | (bytes[0] >> 4);
        out[2] = ((SByte)(bytes[2] << 2) << 1) | (bytes[1] >> 5);
        out[3] = ((SByte)(bytes[3] << 1) << 1) | (bytes[2] >> 6);
        out[0] = 3;
        static_cast<volatile SInt *>(out)[4] = (bytes[3] >> 7) | ((SByte)bytes[4] << 1);
        break;
    case 11:
        out[1] = ((SByte)(bytes[1] << 1) << 3) | (bytes[0] >> 4);
        out[2] = (((SByte)(bytes[3] << 6) << 2) | bytes[2]) << 1 | (bytes[1] >> 7);
        out[3] = ((SByte)(bytes[4] << 3) << 3) | (bytes[3] >> 2);
        out[0] = 3;
        out[4] = (bytes[4] >> 5) | ((SByte)bytes[5] << 3);
        break;
    case 12:
        out[1] = (((SByte)(bytes[2] << 7) << 1) | bytes[1]) << 4 | (bytes[0] >> 4);
        out[2] = ((SByte)(bytes[3] << 2) << 5) | (bytes[2] >> 1);
        out[3] = (((SByte)(bytes[5] << 5) << 3) | bytes[4]) << 2 | (bytes[3] >> 6);
        out[0] = 3;
        static_cast<volatile SInt *>(out)[4] = (bytes[5] >> 3) | ((SByte)bytes[6] << 5);
        break;
    case 13:
        out[1] = (((SByte)(bytes[2] << 5) << 3) | bytes[1]) << 4 | (bytes[0] >> 4);
        out[2] = (((SByte)(bytes[4] << 6) << 2) | bytes[3]) << 5 | (bytes[2] >> 3);
        out[3] = (((SByte)(bytes[6] << 7) << 1) | bytes[5]) << 6 | (bytes[4] >> 2);
        out[0] = 3;
        static_cast<volatile SInt *>(out)[4] = (bytes[6] >> 1) | ((SByte)bytes[7] << 7);
        break;
    case 14:
        out[0] = 3;
        out[1] = (((SByte)(bytes[2] << 3) << 5) | bytes[1]) << 4 | (bytes[0] >> 4);
        out[2] = (((SByte)(bytes[4] << 2) << 6) | bytes[3]) << 3 | (bytes[2] >> 5);
        out[3] = (((SByte)(bytes[6] << 1) << 7) | bytes[5]) << 2 | (bytes[4] >> 6);
        static_cast<volatile SInt *>(out)[4] = ((((SByte)bytes[8] << 8) | bytes[7]) << 1) | (bytes[6] >> 7);
        break;
    case 15:
        out[1] = (((SByte)(bytes[2] << 1) << 7) | bytes[1]) << 4 | (bytes[0] >> 4);
        out[2] = ((((SByte)(bytes[5] << 6) << 2) | bytes[4]) << 8 | bytes[3]) << 1 | (bytes[2] >> 7);
        out[3] = (((SByte)(bytes[7] << 3) << 5) | bytes[6]) << 6 | (bytes[5] >> 2);
        out[0] = 3;
        static_cast<volatile SInt *>(out)[4] = ((((SByte)bytes[9] << 8) | bytes[8]) << 3) | (bytes[7] >> 5);
        break;
    }
    return length;
}
