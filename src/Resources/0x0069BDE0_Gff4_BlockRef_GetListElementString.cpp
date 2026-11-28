#include "Gff4/BlockRef.h"
#include "Gff4/TypeWord.h" // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"

namespace Gff4
{

class File
{
  public:
    unsigned int GetTypeSizeFwd(TypeWord typeWord);
};

class Block
{
  public:
    File *file; // +0
    bool FindChild(unsigned int offset, Block **child);
    ECBase::ECString ReadStringChecked(unsigned int offset, TypeWord typeWord);
};

__forceinline unsigned int GetSize(unsigned int v, Block **b)
{
    return (*b)->file->GetTypeSizeFwd(TypeWord(v));
}

__forceinline ECBase::ECString ReadElement(Block *child, int n, unsigned int size, unsigned int word)
{
    return child->ReadStringChecked(size * n + 4, TypeWord(word));
}

} // namespace Gff4

// FUNCTION: 0x0069BDE0
ECBase::ECString Gff4::BlockRef::GetListElementString(int index)
{
    Gff4::Block *child = 0;
    if (block->FindChild(unk4, &child))
    {
        unsigned int size = GetSize(offset, &block);
        index = index * size + 4;
        return child->ReadStringChecked(index, TypeWord(offset));
    }
    return ECBase::ECString();
}
