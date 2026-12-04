#include "Gff4/Block.h"
#include "CBWCBlowFish/Block.h"
#include "Data/StructAccessor.h"
#include "Gff4/File.h"
#include "LocString.h"
#include "Quaternion.h"
#include "Map.h"
#include "ECMemory/Pools.h"
#include "dao_vc8_intrin.h"
#include <string.h>
#include <stdlib.h>
#include <wchar.h>

// GFF4 primitive field type codes (low 16 bits of a type word).
namespace
{
enum FieldTypeCode
{
    kFieldTypeUint8 = 0,
    kFieldTypeSint8 = 1,
    kFieldTypeUint16 = 2,
    kFieldTypeSint16 = 3,
    kFieldTypeUint32 = 4,
    kFieldTypeSint32 = 5,
    kFieldTypeUint64 = 6,
    kFieldTypeSint64 = 7,
    kFieldTypeFloat32 = 8,
    kFieldTypeFloat64 = 9,
    kFieldTypeVector3f = 10,
    kFieldTypeVector4f = 12,
    kFieldTypeQuaternionf = 13,
    kFieldTypeString = 14,
    kFieldTypeColor4f = 15,
    kFieldTypeMatrix4x4f = 16,
    kFieldTypeTlkString = 17
};
} // namespace

namespace Data
{
float __cdecl ReadFloatAtOffset(void *buffer, unsigned int offset);
} // namespace Data

namespace Gff4
{
ECBase::ECString __cdecl ReadChildString(void *block, unsigned int offset);
void *__cdecl CopyFloatVector4At(void *out, void *data, int offset);
void *__cdecl CopyVector3(void *out, void *block, unsigned int offset);
unsigned int __cdecl ReadUint32(void *block, unsigned int offset);
} // namespace Gff4

template __declspec(noinline) Map<unsigned int, Gff4::Block *>::Map(Gff4::Block *); // 0x004DC000
// FUNCTION: 0x004DB9D0 Map<unsigned int,Gff4::Block *>::Insert
template __declspec(noinline) bool Map<unsigned int, Gff4::Block *>::Insert(const unsigned int &, Gff4::Block *const &);

extern const unsigned int DAT_00AF0F9C;
extern const unsigned int DAT_00B0577C;

bool dao_emit_Block_comdats(Gff4::Block *b, unsigned int offset, const unsigned int *v, Gff4::Block **child)
{
    b->WriteUint32(offset, v);
    return b->FindChild(offset, child);
}

// FUNCTION: 0x005FE3E0
void Gff4::Block::WriteVector4AlignedAt(unsigned int offset, __m128 *source)
{
    *(__m128 *)((unsigned char *)this->data + offset) = *source;
}

// FUNCTION: 0x005FEA20
void *Gff4::Block::ReadVector3Checked(void *out, unsigned int offset, TypeWord typeWord)
{
    if (offset + 0x10 <= this->size)
    {
        CopyVector3(out, this, offset);
        return out;
    }
    float *f = (float *)out;
    f[0] = 0.0f;
    f[1] = 0.0f;
    f[2] = 0.0f;
    return out;
}

// FUNCTION: 0x0062A040
void Gff4::Block::WriteByte(unsigned int offset, unsigned char *value)
{
    ((unsigned char *)data)[offset] = *value;
}

// FUNCTION: 0x0062A060
void *__cdecl Gff4::Block::GetBlockData(void *file, unsigned int offset)
{
    const Block *block = static_cast<const Block *>(file);
    const Block *child = 0;
    if (block->FindChild(offset, &child))
    {
        return (char *)child->data + 4;
    }
    return 0;
}

// FUNCTION: 0x0062A180
void *Gff4::Block::GetBlockDataChecked(unsigned int offset, TypeWord typeWord)
{
    if (offset + 4 <= this->size)
    {
        return GetBlockData(this, offset);
    }
    return 0;
}

// FUNCTION: 0x0062A1A0
unsigned char Gff4::Block::ReadByte(void *file, unsigned int offset)
{
    Gff4::Block *block = (Gff4::Block *)file;
    return ((unsigned char *)block->data)[offset];
}

// FUNCTION: 0x0062F700
LocString Gff4::Block::ReadTlkStringAt(unsigned int offset, TypeWord typeWord)
{
    if (offset + 8 <= this->size)
    {
        return Data::StructAccessor::ReadFieldNameSet(this, offset);
    }
    return LocString();
}

namespace Data
{
// FUNCTION: 0x0062F7F0
float __cdecl ReadFloatAtOffset(void *buffer, unsigned int offset)
{
    Gff4::Block *block = static_cast<Gff4::Block *>(buffer);
    return *reinterpret_cast<float *>(static_cast<char *>(block->data) + offset);
}
} // namespace Data

// FUNCTION: 0x006303C0
void Gff4::Block::SetLocalisedString(unsigned int fieldId, void *localisedString)
{
    LocString *value = static_cast<LocString *>(localisedString);
    unsigned int stringId = value->stringId;
    WriteUint32(fieldId, &stringId);
    bool isLiteral;
    memcpy(&isLiteral, &value->isLiteral, sizeof(isLiteral));
    if (isLiteral)
    {
        const wchar_t *text = value->GetText()->c_str();
        File *owner = file;
        unsigned int count = wcslen(text) + 1;
        Block *child = owner->NewBlockFwd(TypeWord(kFieldTypeString), count, const_cast<wchar_t *>(text));
        SetChild(fieldId + 4, child);
        return;
    }
    RemoveChild(fieldId + 4);
    WriteUint32(fieldId + 4, &DAT_00B0577C);
}

// FUNCTION: 0x00630AE0
float Gff4::Block::ReadFloatAt(unsigned int offset, TypeWord typeWord)
{
    if (offset + 4 <= this->size)
    {
        return Data::ReadFloatAtOffset(this, offset);
    }
    return 0.0f;
}

// FUNCTION: 0x00695470
void Gff4::Block::WriteVector4At(unsigned int offset, float *q)
{
    float *p = (float *)((unsigned char *)this->data + offset);
    p[0] = q[0];
    p[1] = q[1];
    p[2] = q[2];
    p[3] = q[3];
}

// FUNCTION: 0x006954A0
float *__cdecl Gff4::Block::ReadFloatVector4At(float *out, void *structPtr, unsigned int offset)
{
    Gff4::CopyFloatVector4At(out, ((Gff4::Block *)structPtr)->data, offset);
    return out;
}

// FUNCTION: 0x006969D0
void *__cdecl Gff4::Block::ReadQuaternion(void *out, void *file, int offset)
{
    ReadFloatVector4At((float *)out, file, offset);
    return out;
}

// FUNCTION: 0x00697AA0
Quaternion Gff4::Block::ReadQuaternionChecked(unsigned int offset, TypeWord typeWord)
{
    Quaternion result;
    if (offset + 0x10 <= size)
    {
        ReadQuaternion(&result, this, offset);
    }
    else
    {
        result.x = 0.0f;
        result.y = 0.0f;
        result.z = 0.0f;
        result.w = 1.0f;
    }
    return result;
}

// FUNCTION: 0x006A4D50
unsigned short Gff4::Block::ReadUInt16(void *file, int offset)
{
    Gff4::Block *block = (Gff4::Block *)file;
    return *(unsigned short *)((unsigned char *)block->data + offset);
}

// FUNCTION: 0x006EB700
unsigned short Gff4::Block::ReadUInt16Checked(unsigned int offset, TypeWord typeWord)
{
    if (offset + 2 <= this->size)
    {
        return ReadUInt16(this, offset);
    }
    return 0;
}

struct BlockChildMap : Map<unsigned int, Gff4::Block *>
{
    __declspec(noinline) void BeginInto(Iterator &first) const;

    __declspec(noinline) Iterator Erase(Iterator &current)
    {
        Iterator next;
        if (current.valid)
        {
            current.valid = false;
            next.it = entries.erase(current.it);
            if (next.it != entries.end())
                next.valid = true;
        }
        return next;
    }
};

template <class I> static __forceinline void AssignBlockMapIterator(I &dst, const I &src)
{
    dst.it = src.it;
    dst.valid = src.valid;
}
