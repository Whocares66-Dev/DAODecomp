#include "gfx/GContainers.h"
#include "GRefCountBaseImpl.h"
#include "GFxResource.h"

struct PageTable
{
    int pad[3];
    unsigned char **pages;
};
struct Reader
{
    PageTable *object;
    int pad04;
    unsigned GetByte(unsigned index) const;
};
struct Decoder
{
    PageTable *table;
    unsigned unk04;
    unsigned short unk08, unk0A, unk0C, unk0E;
    int decode(unsigned value, unsigned *out);
    void FUN_0095F1A0(unsigned idx);
    void FUN_0095E000();
};
struct FUN_00960A10_owner
{
    int pad0[4];
    Reader reader;
    unsigned unk18;
    void FUN_00960A10(unsigned index, Decoder *decoder);
};

template <class Buffer> struct FUN_0095E070_Data
{
    const Buffer *buffer;

    __forceinline unsigned Read32(unsigned offset) const
    {
        unsigned value = unsigned((*buffer)[offset + 3]) << 24;
        value |= unsigned((*buffer)[offset + 2]) << 16;
        value |= unsigned((*buffer)[offset + 1]) << 8;
        value |= (*buffer)[offset];
        return value;
    }
};

struct FUN_0095F310_Data
{
    void FUN_0095F370(int start);
};

template <class Buffer> struct GFxCompactedFont : GRefCountBaseImpl
{
    FUN_0095E070_Data<Buffer> decoder;
    unsigned glyphCount;
    unsigned glyphTableOffset;

    void FUN_00960BD0(unsigned index, FUN_0095F310_Data *reader) const;
};

// Reads the glyph's little-endian offset and initializes its contour decoder.

struct RefPayload
{
    int count;
    GFxResource *object;
};
struct RefInput
{
    void ***base;
    RefPayload *payload;
};
class ResourceRef
{
  public:
    void *vtable;
    int unk4;
    GFxResource *unk8;
    void Assign(const RefInput &);
};
struct HashObject
{
    unsigned FUN_00961670(unsigned);
};
struct GFxRecord4
{
    int unk0;
    ResourceRef value;
    GFxRecord4 &operator=(const GFxRecord4 &);
};
struct Table
{
    unsigned count, mask;
    GFxRecord4 entries[1];
};
class FUN_00961DC0_Context
{
  public:
    Table *table;
    void FUN_00961DC0(unsigned);
    void FUN_00963600(const RefInput &, unsigned);
};
// Inserts a resource reference into the hash table.

struct ResourceValue
{
    int unk0;
    GFxResource *unk4;
};
struct HashEntry
{
    unsigned next;
    unsigned value;
    ResourceValue resource;
};
struct HashTableData
{
    unsigned unk0;
    unsigned mask;
    HashEntry entries[1];
};
struct HashArg
{
    const unsigned *key;
    ResourceValue *value;
};
struct HashTable
{
    HashTableData *data;
    unsigned FUN_00961B90(const unsigned *const *, unsigned) const;
    void FUN_00963600(HashArg *, unsigned);
    void FUN_00963CF0(HashArg *);
};
// Inserts or replaces a resource value for a hashed key.

// From src/ThirdParty_Scaleform/0x00960A10_FUN_00960A10.cpp
// FUNCTION: 0x00960A10
void FUN_00960A10_owner::FUN_00960A10(unsigned index, Decoder *decoder)
{
    unsigned value = reader.GetByte(unk18 + index * 8 + 4);
    decoder->FUN_0095F1A0(value);
    unsigned *out = (unsigned *)((char *)decoder + 0x18);
    decoder->unk04 += decoder->decode(decoder->unk04, out);
    decoder->FUN_0095E000();
}

// From src/ThirdParty_Scaleform/0x00960BD0_FUN_00960BD0.cpp
// FUNCTION: 0x00960BD0
template <>
void GFxCompactedFont<GPodVector<unsigned char> >::FUN_00960BD0(unsigned index, FUN_0095F310_Data *reader) const
{
    reader->FUN_0095F370(decoder.Read32(glyphTableOffset + index * 8 + 4));
}
