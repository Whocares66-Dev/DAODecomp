#include "gfx/GRefCount.h"
#include "GFxFont.h"

struct Tag;
class GFxLoadProcess;

#define pad60                                                                                                          \
    pad60;                                                                                                             \
    void FUN_00961A10(GFxLoadProcess *, const Tag &)
#include "GFxFontDataCompactedGfx.h"
#undef pad60

#include "GFxStream.h"

#define _interlockedbittestandset _intrin_bittestandset
#define _interlockedbittestandreset _intrin_bittestandreset
#include "GFxLoadProcess.h"
#undef _interlockedbittestandreset
#undef _interlockedbittestandset

// This header supplies the complete GMemory allocation interface.
#include "GFxFontData.h"

struct Tag
{
    unsigned pad0[2];
    unsigned size;
};

void FUN_00910540(GFxStream *stream, const char *format, ...);
void FUN_0090CDB0(GFxStream *stream, const char *format, ...);

template <class T> struct GPodVector
{
    unsigned size;
    unsigned capacity;
    T *data;

    __forceinline void ClearAndReserve(unsigned n)
    {
        size = 0;
        if (n > capacity)
        {
            if (data)
                GMemory::Free(data);
            capacity = n;
            data = n ? static_cast<T *>(GMemory::Alloc(n * sizeof(T))) : 0;
        }
    }

    __forceinline void PushBack(const T &value)
    {
        data[size++] = value;
    }
};

template <class Container> struct GFxCompactedFont
{
    char pad0[0x30];
    int unk30;
    int unk34;
    float unk38, unk3C, unk40;
    unsigned FUN_009613D0(unsigned position);
};

enum
{
    BufferSize = 4096
};

__forceinline void ReadBytes(GPodVector<unsigned char> &bytes, GFxStream *stream, unsigned size, unsigned char *buffer)
{
    bytes.ClearAndReserve(size);
    int total = 0;
    do
    {
        int count = (int)(size - total) > BufferSize ? BufferSize : size - total;
        int read = stream->ReadToBuffer(buffer, count);
        total += read;
        if (read > 0)
        {
            // Indexing from the end preserves VC8's base and index register order.
            const unsigned char *end = buffer + BufferSize;
            for (int i = 0; i < read; ++i)
                bytes.PushBack(end[i - BufferSize]);
        }
        if (read != count)
        {
            FUN_0090CDB0(stream, "Could not read tag DefineCompactedFont. Broken gfx file.\n");
            break;
        }
    } while (total < (int)size);
}

// Reads the DefineCompactedFont payload and copies its metrics into the font.
// From src/ThirdParty_Scaleform/0x00961A10_FUN_00961A10.cpp
// FUNCTION: 0x00961A10
void GFxFontDataCompactedGfx::FUN_00961A10(GFxLoadProcess *input, const Tag &tag)
{
    GFxStream *stream =
        !input->unk310 ? reinterpret_cast<GFxStream *>(&input->stream) : reinterpret_cast<GFxStream *>(input->unk310);
    FUN_00910540(stream, "reading DefineCompactedFont:\n");

    unsigned size = tag.size - 2;
    unsigned char *buffer = static_cast<unsigned char *>(GMemory::Alloc(BufferSize));
    ReadBytes(*reinterpret_cast<GPodVector<unsigned char> *>(pad24), stream, size, buffer);

    typedef GFxCompactedFont<GPodVector<unsigned char> > CompactedFont;
    reinterpret_cast<CompactedFont *>(&data)->FUN_009613D0(0);
    unk18 = *reinterpret_cast<float *>(reinterpret_cast<char *>(this) + 0x70);
    unk10 = *reinterpret_cast<float *>(reinterpret_cast<char *>(this) + 0x68);
    unk14 = *reinterpret_cast<float *>(reinterpret_cast<char *>(this) + 0x6c);
    FUN_00910540(stream, "read font \"%s\"\n", static_cast<const char *>(vf38()));
    unk1C = *reinterpret_cast<int *>(reinterpret_cast<char *>(this) + 0x60);
    if (buffer)
        GMemory::Free(buffer);
}

class GFxASCharacter
{
  public:
    unsigned char vfunction9(int, int);
};
class GFxSprite : public GFxASCharacter
{
  public:
    bool vfunction9(int, int);
};
// From src/ThirdParty_Scaleform/0x00965400_FUN_00965400.cpp
// FUNCTION: 0x00965400
bool GFxSprite::vfunction9(int a, int b)
{
    return GFxASCharacter::vfunction9(a, b);
}

struct Entry
{
    char pad[9];
    unsigned char flags;
    char rest[14];
};
struct Table
{
    unsigned pad;
    unsigned count;
    Entry entries[1];
};
struct Result
{
    Table **table;
    unsigned index;
};
struct Value
{
    int pad;
    unsigned char type;
};
class GASStringContext;
class GASString;
class GASObject
{
  public:
    char pad[4];
    Result *FUN_00938E40(Result *, unsigned *, int);
    void FUN_0099BB80(unsigned *);
    virtual bool DeleteMember(GASStringContext *, const GASString &);
};
// Removes a property when its entry is present and permits removal.
// From src/ThirdParty_Scaleform/0x0099CD30_FUN_0099CD30.cpp
// FUNCTION: 0x0099CD30
bool GASObject::DeleteMember(GASStringContext *psc, const GASString &name)
{
    Value *value = (Value *)psc;
    unsigned *key = (unsigned *)&name;
    Result result;
    bool mode = value->type > 6;
    GASObject *members = (GASObject *)((char *)this + 8);
    Result *found = members->FUN_00938E40((Result *)&result, key, *(int *)&mode);
    Table **table = found->table;
    unsigned index = found->index;
    bool valid = table && *table && index <= (*table)->count;
    if (!valid)
        return false;
    if ((*table)->entries[index].flags & 2)
        return false;
    members->FUN_0099BB80(key);
    return true;
}
