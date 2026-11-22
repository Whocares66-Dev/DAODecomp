#include "NXU/SchemaStream.h"  // verified class header (tools/adopt.py)

// FUNCTION: 0x008B78F0
void NXU::SchemaStream::write(const NxVec3* data, unsigned int count)
{
    if (swapBytes) {
        if (count > 0) {
            do {
                write(const_cast<NxVec3*>(data));
                data = data + 1;
            } while (--count != 0);
        }
    } else {
        writeMem(data, count * 12);
    }
}
