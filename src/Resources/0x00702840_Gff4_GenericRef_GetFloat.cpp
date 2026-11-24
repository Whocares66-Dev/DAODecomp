#include "Gff4/Block.h"  // verified class header (tools/adopt.py)
namespace Gff4 {



class GenericRef {
public:
    Block *block;
    int offset;
    float GetFloat();
};

// FUNCTION: 0x00702840
float GenericRef::GetFloat()
{
    Gff4::Block* local = 0;
    if (block->FindChild(offset + 4, &local)) {
        return **(float **)((char *)local + 8);
    }
    return 0.0f;
}

}
