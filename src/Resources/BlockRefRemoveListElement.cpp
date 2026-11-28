#include "Gff4/BlockRef.h"
#include "Gff4/Block.h"
#include "Gff4/File.h"
#include "Gff4/TypeWord.h"
#include "Map.h"

// SAMEUNIT: the original translation unit (0x004D9450..0x004DD9xx) also holds
// these bodies. VC8 reads from them that the out pointers do not escape, which
// packs the locals into the child and index slots and lets the three zero
// stores sink below the block->file load.

// SAMEUNIT: 0x004D9DB0
inline __declspec(noinline) bool Gff4::Block::FindChild(unsigned int offset, Block **child)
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

// SAMEUNIT: 0x00474E10
inline __declspec(noinline) void Gff4::Block::WriteUint32(unsigned int offset, const unsigned int *value)
{
    *(unsigned int *)((unsigned char *)this->data + offset) = *value;
}

// SAMEUNIT: 0x004DA8E0
inline __declspec(noinline) bool Gff4::File::GetTypeLayout(File *file, TypeWord typeWord, unsigned int count,
                                                           unsigned int offset, unsigned int *outSize,
                                                           unsigned int *outPadded, unsigned int *outAlign)
{
    unsigned int pad = 0;
    unsigned int align = 0;
    unsigned int base = pad;
    unsigned int size;
    unsigned char flag = (unsigned char)(typeWord.value >> 31);
    if (typeWord.value != 0xe && !(flag & 1))
    {
        size = file->GetTypeSize(typeWord);
        align = file->GetTypeAlignment(typeWord);
    }
    else
    {
        unsigned int elementSize = 0;
        base = 4;
        if (typeWord.value == 0xe)
        {
            elementSize = 2;
            align = 2;
        }
        else if (((unsigned char)(typeWord.value >> 31)) & 1)
        {
            elementSize = file->GetTypeSize(TypeWord(typeWord.value & 0x7fffffff));
            align = file->GetTypeAlignment(TypeWord(typeWord.value & 0x7fffffff));
        }
        size = elementSize * count + base;
        pad = -(int)offset & 3;
    }
    *outSize = size;
    *outPadded = (align - (pad + base + offset) % align) % align + pad;
    *outAlign = align;
    return true;
}

// SAMEUNIT: 0x004DB0B0
inline __declspec(noinline) bool Gff4::File::GetTypeLayoutFwd(TypeWord typeWord, unsigned int count,
                                                              unsigned int offset, unsigned int *outSize,
                                                              unsigned int *outPadded, unsigned int *outAlign)
{
    return GetTypeLayout(this, typeWord, count, offset, outSize, outPadded, outAlign);
}

static __forceinline Gff4::TypeWord ElementType(const unsigned int &bits)
{
    return Gff4::TypeWord(bits);
}

// FUNCTION: 0x004DD810
bool Gff4::BlockRef::RemoveListElement(unsigned int index)
{
    Block *child = 0;
    if (block->FindChild(blockOffset, &child))
    {
        unsigned int count = child->ReadUint32Checked(0, TypeWord(4));
        if (index < count)
        {
            unsigned int elemSize = child->file->GetTypeSizeFwd(ElementType(offset));
            unsigned int pos = elemSize * index;
            unsigned int newCount = count - 1;
            pos += 4;
            if (index != newCount && !child->FUN_004DC930(pos + elemSize, static_cast<int>(0u - elemSize)))
                return false;
            TypeWord type(offset | 0x80000000u);
            unsigned int outSize = 0, outPadded = 0, outAlign = 0;
            block->file->GetTypeLayoutFwd(type, newCount, 0, &outSize, &outPadded, &outAlign);
            child->WriteUint32(0, &newCount);
            return child->ResizeData(outSize, outPadded, outAlign);
        }
    }
    return false;
}
