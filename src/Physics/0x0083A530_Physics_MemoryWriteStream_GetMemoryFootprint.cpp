#include "Graphics/IMemoryFootprint.h"  // verified class header (tools/adopt.py)
namespace Graphics {

}

namespace Physics {
class MemoryWriteStream : public Graphics::IMemoryFootprint {
public:
    virtual ~MemoryWriteStream();
    virtual void GetMemoryFootprint(unsigned int* size, unsigned int* extra);
    int unk4;
    unsigned int footprintField;
};
}

// FUNCTION: 0x0083A530
void Physics::MemoryWriteStream::GetMemoryFootprint(unsigned int* size, unsigned int* extra)
{
    *size = 0;
    *extra = 0;
    *size += 0x18;
    *size += footprintField;
}
