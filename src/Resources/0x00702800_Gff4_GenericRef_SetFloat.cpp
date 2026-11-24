#include "Gff4/Block.h"
#include "Gff4/File.h"
namespace Gff4 {





class GenericRef {
public:
    Block *block;
    unsigned int offset;
    void SetFloat(float value);
};

// FUNCTION: 0x00702800
void GenericRef::SetFloat(float value)
{
    void *pvVar1;
    {
        File *f = block->file;
        float *pv = &value;
        pvVar1 = f->NewFloatValue(pv);
    }
    block->SetChild(offset + 4, pvVar1);
    *(unsigned int *)&value = 8;
    block->WriteUint32(offset, (unsigned int *)&value);
}

}
