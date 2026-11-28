#include "Gff4/BlockRef.h"
#include "Gff4/TypeWord.h" // verified class header (tools/adopt.py)
namespace Gff4
{

struct TypeWordArg
{
    unsigned int v;
    TypeWordArg(unsigned int x)
    {
        v = x;
    }
    TypeWordArg(const TypeWordArg &o)
    {
        v = o.v;
    }
    ~TypeWordArg() throw()
    {
    }
};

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
    void *ReadQuaternionChecked(void *out, unsigned int offset, TypeWordArg typeWord);
};

} // namespace Gff4

static __forceinline unsigned int ElemSize(Gff4::BlockRef *r)
{
    return r->block->file->GetTypeSizeFwd(Gff4::TypeWord(r->offset));
}

// FUNCTION: 0x00A5B330
void *Gff4::BlockRef::GetListElementQuaternion(void *out, unsigned int index)
{
    Gff4::Block *child = 0;
    if (block->FindChild(blockOffset, &child))
    {
        index = ElemSize(this) * index + 4;
        child->ReadQuaternionChecked(out, index, TypeWordArg(offset));
        return out;
    }
    float *f = (float *)out;
    f[0] = 0.0f;
    f[1] = 0.0f;
    f[2] = 0.0f;
    f[3] = 1.0f;
    return out;
}
