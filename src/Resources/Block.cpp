#include "Gff4/Block.h"
#include "CBWCBlowFish/Block.h"
#include "Gff4/File.h"
#include "LocString.h"
#include "Quaternion.h"
#include "Map.h"
#include "ECMemory/Pools.h"
#include <intrin.h>
#include <string.h>
#include <stdlib.h>
#include <wchar.h>

// GFF4 primitive field type codes (low 16 bits of a type word).
namespace
{
enum FieldTypeCode
{
    kFieldTypeString = 14
};
} // namespace

namespace Data
{
float __cdecl ReadFloatAtOffset(void *buffer, unsigned int offset);

namespace StructAccessor
{
void *ReadFieldNameSet(void *out, void *block, unsigned int offset);
}
} // namespace Data

namespace Gff4
{
void *__cdecl ReadChildString(void *out, void *block, unsigned int offset);
void *__cdecl CopyFloatVector4At(void *out, void *data, int offset);
void __cdecl CopyVector3(void *out, void *block, unsigned int offset);
unsigned int __cdecl ReadUint32(void *block, unsigned int offset);
} // namespace Gff4

template __declspec(noinline) Map<unsigned int, Gff4::Block *>::Map(Gff4::Block *); // 0x004DC000

extern const unsigned int DAT_00AF0F9C;
extern const unsigned int DAT_00B0577C;

// FUNCTION: 0x00474E10
void Gff4::Block::WriteUint32(unsigned int offset, const unsigned int *value)
{
    *(unsigned int *)((unsigned char *)this->data + offset) = *value;
}

// FUNCTION: 0x00475930
void Gff4::Block::SetStringPtr(unsigned int offset, wchar_t **str)
{
    wchar_t *data = *str;
    File *f = this->file;
    int len = wcslen(data) + 1;
    void *blk = f->NewBlockFwd(TypeWord(kFieldTypeString), len, data);
    this->SetChild(offset, blk);
}

// FUNCTION: 0x004784F0
void *Gff4::Block::ReadStringChecked(void *out, unsigned int offset, TypeWord typeWord)
{
    volatile int result = 0;
    if (offset + 4 <= this->size)
    {
        ReadChildString(out, this, offset);
        return out;
    }
    static_cast<ECBase::ECString *>(out)->ECString::ECString();
    return out;
}

// FUNCTION: 0x00478A40
void Gff4::Block::SetString(unsigned int field, std::wstring *text)
{
    const wchar_t *data = text->c_str();
    Gff4::File *file = this->file;
    unsigned int count = wcslen(data) + 1;
    Block *block = file->NewBlockFwd(Gff4::TypeWord(kFieldTypeString), count, (void *)data);
    this->SetChild(field, block);
}

// FUNCTION: 0x00479A90
unsigned int Gff4::Block::ReadUint32Checked(unsigned int offset, TypeWord typeWord)
{
    if (offset + 4 <= this->size)
    {
        return ReadUint32(this, offset);
    }
    return 0;
}

// FUNCTION: 0x00479AB0
unsigned char Gff4::Block::ReadByteChecked(unsigned int offset, TypeWord typeWord)
{
    if (offset + 1 <= this->size)
    {
        return ReadByte(this, offset);
    }
    return 0;
}

// FUNCTION: 0x004D9450
Gff4::Block::Block(File *file, unsigned int typeWord, void *data, unsigned int size, unsigned int count)
{
    this->file = file;
    this->typeWord = typeWord;
    this->data = data;
    this->size = size;
    this->buffer = (void *)count;
    this->children = 0;
}

// FUNCTION: 0x004D9DB0
bool Gff4::Block::FindChild(unsigned int offset, Block **child)
{
    Block *result = 0;
    if (children)
    {
        Map<unsigned int, Block *>::Iterator i = static_cast<Map<unsigned int, Block *> *>(children)->TryFind(offset);
        if (i.valid)
            result = i.it->second;
    }
    *child = result;
    return result != 0;
}

// FUNCTION: 0x004D9E10
bool Gff4::Block::FindChild(unsigned int offset, const Block **child) const
{
    const Block *result = 0;
    if (children)
    {
        typedef Map<unsigned int, Block *> ChildMap;
        ChildMap::Iterator found((ChildMap::Iterator::UninitTag()));
        found = static_cast<ChildMap *>(children)->TryFind(offset);
        if (found.valid)
        {
            result = found.it->second;
        }
    }
    *child = result;
    return result != 0;
}

// FUNCTION: 0x004DACD0
bool Gff4::Block::IsUnset(unsigned int offset, TypeWord typeWord)
{
    unsigned int length = file->GetTypeSizeFwd(typeWord);
    if (data)
    {
        unsigned char *p = (unsigned char *)data + offset;
        for (unsigned int i = 0; i < length; ++i, ++p)
        {
            if (*p != 0xff)
                return false;
        }
    }
    typedef Map<unsigned int, Block *> Children;
    Children *owner = static_cast<Children *>(children);
    if (owner)
    {
        Children::Iterator i = owner->Begin();
        for (; i.valid; static_cast<Children *>(children)->Next(i))
        {
            unsigned int key = static_cast<Children *>(children)->Key(i);
            if (key >= offset && key < offset + length)
                return false;
        }
    }
    return true;
}

// FUNCTION: 0x004DC430
void Gff4::Block::Clear()
{
    typedef Map<unsigned int, Block *> Children;
    if (children)
    {
        Children::Iterator i = static_cast<Children *>(children)->Begin();
        if (i.valid)
        {
            for (;;)
            {
                bool cur = i.valid;
                Block *child = static_cast<Children *>(children)->Value(i);
                if (child)
                {
                    child->Clear();
                    delete child;
                }
                Children::Tree *t = &static_cast<Children *>(children)->entries;
                if (!cur)
                    break;
                ++i.it;
                if (i.it == t->end() || !i.valid)
                    break;
            }
        }
        delete static_cast<Children *>(children);
        children = 0;
    }
    ::operator delete(buffer);
    buffer = 0;
    data = 0;
}

// FUNCTION: 0x004DC530
bool Gff4::Block::SetChild(unsigned int offset, void *value)
{
    typedef Map<unsigned int, Block *> ChildMap;
    Block *child = static_cast<Block *>(value);
    if (child && !children)
        children = new ChildMap(0);

    ChildMap *map = static_cast<ChildMap *>(children);
    if (map)
    {
        ChildMap::Iterator found = map->TryFind(offset);
        if (found.valid)
        {
            Block *previous = found.it->second;
            if (previous)
            {
                // VC8 merges these calls. Keeping replacement and removal separate here
                // gives the original registers for the child and the map iterator.
                if (child)
                    previous->Clear();
                else
                    previous->Clear();
                delete previous;
            }

            if (child)
            {
                static_cast<ChildMap *>(children)->ValueOrDefault(found) = child;
                goto writeOffset;
            }
            static_cast<ChildMap *>(children)->entries.erase(found.it);
            if (static_cast<ChildMap *>(children)->entries.empty())
            {
                delete static_cast<ChildMap *>(children);
                children = 0;
            }
        }
        else
        {
            if (child)
                static_cast<ChildMap *>(children)->entries.insert(ChildMap::Tree::value_type(offset, child));
            goto writeOffset;
        }
    }
    _ReadWriteBarrier();
writeOffset:
    WriteUint32(offset, &DAT_00AF0F9C);
    return true;
}

// FUNCTION: 0x004DC680
bool Gff4::Block::RemoveChild(unsigned int offset)
{
    typedef Map<unsigned int, Block *> ChildMap;
    if (this->children != 0)
    {
        ChildMap::Tree::iterator it;
        bool found = false;
        {
            ChildMap::Iterator result = static_cast<ChildMap *>(this->children)->TryFind(offset);
            if (result.valid)
            {
                it = result.it;
                found = true;
            }
        }
        if (found)
        {
            Block *child = it->second;
            if (child != 0)
            {
                child->Clear();
                delete child;
            }
            static_cast<ChildMap *>(this->children)->entries.erase(it);
        }
        if (static_cast<ChildMap *>(this->children)->entries.size() == 0)
        {
            delete static_cast<ChildMap *>(this->children);
            this->children = 0;
        }
    }
    WriteUint32(offset, &DAT_00AF0F9C);
    return true;
}

// FUNCTION: 0x004EF090
CBWCBlowFish::Block::Block(unsigned int a, unsigned int b)
{
    this->a = a;
    this->b = b;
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
void *Gff4::Block::ReadTlkStringAt(void *out, unsigned int offset, TypeWord typeWord)
{
    volatile unsigned int local = 0;
    if (offset + 8 <= this->size)
    {
        Data::StructAccessor::ReadFieldNameSet(out, this, offset);
        return out;
    }
    static_cast<LocString *>(out)->LocString::LocString();
    return out;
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

// FUNCTION: 0x00642DF0
void Gff4::Block::WriteUInt64(unsigned int offset, unsigned long long *value)
{
    *(unsigned long long *)((unsigned char *)this->data + offset) = *value;
}

// FUNCTION: 0x00643400
unsigned long long Gff4::Block::ReadUInt64(void *file, int offset)
{
    Gff4::Block *block = (Gff4::Block *)file;
    return *(unsigned long long *)((unsigned char *)block->data + offset);
}

// FUNCTION: 0x00643980
unsigned long long Gff4::Block::ReadUInt64Checked(unsigned int offset, TypeWord typeWord)
{
    if (offset + 8 <= this->size)
    {
        return Gff4::Block::ReadUInt64(this, offset);
    }
    return 0;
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

// FUNCTION: 0x006EACE0
void Gff4::Block::WriteUInt16(unsigned int offset, unsigned short *value)
{
    *(unsigned short *)((unsigned char *)this->data + offset) = *value;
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
    __declspec(noinline) Iterator FUN_004DB5C0(Iterator &current)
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
    BlockChildMap(Gff4::Block *defaultChild) : Map<unsigned int, Gff4::Block *>(defaultChild)
    {
    }
    // 0x004D9840: out of line for this instance
    __declspec(noinline) void FUN_004D9840(Iterator &first)
    {
        Begin(first);
    }
    // 0x004DB9D0
    __declspec(noinline) bool FUN_004DB9D0(const unsigned int &childKey, Gff4::Block *const &child)
    {
        return entries.insert(Tree::value_type(childKey, child)).second;
    }
};

template <class I> static __forceinline void AssignBlockMapIterator(I &dst, const I &src)
{
    dst.it = src.it;
    dst.valid = src.valid;
}

// FUNCTION: 0x004DC750
bool Gff4::Block::ResizeData(unsigned int newSize, unsigned int prefix, unsigned int alignment)
{
    char *oldData = static_cast<char *>(data);
    unsigned int oldSize = size;
    char *oldBuffer = static_cast<char *>(buffer);
    if (oldSize != newSize || oldData - oldBuffer != prefix ||
        reinterpret_cast<unsigned int>(oldBuffer) % alignment != 0)
    {
        int pool;
        if (alignment)
        {
            int bits = 0;
            int remaining = alignment;
            while ((remaining >>= 1) > 0)
                ++bits;
            pool = bits;
        }
        else
        {
            pool = 0;
        }

        char *allocation = static_cast<char *>(ECMemory::AllocateSwapped(pool, newSize + prefix));
        char *payload = allocation + prefix;
        memset(allocation, 0xff, newSize + prefix);
        memmove(payload, oldData, oldSize < newSize ? oldSize : newSize);
        data = payload;
        size = newSize;
        buffer = allocation;
        ::operator delete(oldBuffer);

        if (oldSize > newSize && children)
        {
            BlockChildMap::Iterator i = static_cast<BlockChildMap *>(children)->Begin();
            while (i.valid)
            {
                if (static_cast<BlockChildMap *>(children)->Key(i) >= newSize)
                {
                    Block *child = static_cast<BlockChildMap *>(children)->Value(i);
                    if (child)
                    {
                        child->Clear();
                        delete child;
                    }
                    BlockChildMap *map = static_cast<BlockChildMap *>(children);
                    AssignBlockMapIterator(i, map->FUN_004DB5C0(i));
                }
                else
                {
                    static_cast<BlockChildMap *>(children)->Next(i);
                }
            }
            if (static_cast<BlockChildMap *>(children)->entries.empty())
            {
                delete static_cast<BlockChildMap *>(children);
                children = 0;
            }
        }
    }
    return true;
}

// Moves the data from pos by delta (negative: down), fills the vacated bytes with 0xff and renumbers the child
// blocks: those inside the moved range keep their data and shift, those the move overwrites are deleted.
// NONMATCHING: 460 bytes differ; register allocation (the exe keeps this in ebx and pos on the stack, we keep pos in ebx), so the memmove/memset argument cleanup and the iterator registers of the rebuild loop differ
// FUNCTION: 0x004DC930
bool Gff4::Block::FUN_004DC930(unsigned int pos, int delta)
{
    if (!(pos < size))
        return false;
    unsigned int to = pos + delta;
    if ((int)to < 0 || to >= size)
        return false;
    char *src = static_cast<char *>(data) + pos;
    char *dst = src + delta;
    unsigned int count = abs(delta);
    unsigned int moved;
    if (dst > src)
    {
        moved = size - count - pos;
        memmove(dst, src, moved);
    }
    else
    {
        moved = size - pos;
        memmove(dst, src, moved);
        src = dst + moved;
    }
    memset(src, 0xff, count);
    if (children)
    {
        BlockChildMap *shifted = new BlockChildMap(0);
        BlockChildMap::Iterator i;
        BlockChildMap *old = static_cast<BlockChildMap *>(children);
        old->FUN_004D9840(i);
        while (i.valid)
        {
            unsigned int offset = i.it->first;
            bool keep;
            if (offset >= pos)
            {
                keep = offset < pos + moved;
                offset += delta;
            }
            else
            {
                keep = offset < to;
            }
            if (keep)
            {
                shifted->FUN_004DB9D0(offset, old->ValueOrDefault(i));
            }
            else
            {
                Block *child = old->ValueOrDefault(i);
                if (child)
                {
                    child->Clear();
                    delete child;
                }
            }
            old = static_cast<BlockChildMap *>(children);
            old->Next(i);
        }
        delete static_cast<BlockChildMap *>(children);
        children = shifted;
        if (shifted->entries.empty())
        {
            delete shifted;
            children = 0;
        }
    }
    return true;
}
