#include "Gff4/Block.h"
#include "Gff4/File.h"
namespace Gff4 {





class GenericRef {
public:
    Block *block;
    unsigned int offset;
    void SetUInt32(unsigned int value);
};

// FUNCTION: 0x00702B80
void GenericRef::SetUInt32(unsigned int value)
{
    File *f = block->file;
    void *p = f->NewUInt32Value(&value);
    block->SetChild(offset + 4, p);
    value = 4;
    block->WriteUint32(offset, &value);
}

}
