#include "Gff4/Block.h"
#include "Gff4/File.h"
namespace Gff4 {





class GenericRef {
public:
    Block *block;
    unsigned int offset;
    void SetInt32(int value);
};

}

// FUNCTION: 0x007027C0
void Gff4::GenericRef::SetInt32(int value)
{
    File *f = block->file;
    void *pvVar1 = f->NewInt32Value(&value);
    block->SetChild(offset + 4, pvVar1);
    value = 5;
    block->WriteUint32(offset, (unsigned int *)&value);
}
