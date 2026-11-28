#include "NXU/SchemaStream.h"

namespace NXU
{
// FUNCTION: 0x008B7CA0
void NXU::SchemaStream::write(const NxVec3 *param, unsigned int count)
{
    if (swapBytes != 0)
    {
        for (; count > 0; count = count - 1)
        {
            read(const_cast<NxVec3 *>(param));
            param = (const NxVec3 *)((const char *)param + 12);
        }
        return;
    }
    readMem(param, count * 12);
}
} // namespace NXU
