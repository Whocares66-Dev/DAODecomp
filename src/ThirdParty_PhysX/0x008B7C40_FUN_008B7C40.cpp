#include "NXU/SchemaStream.h"

// FUNCTION: 0x008B7C40
void NXU::SchemaStream::write(const unsigned int *param, unsigned int count)
{
    if (swapBytes)
    {
        for (; count > 0; count = count - 1)
        {
            FUN_008B7AB0(const_cast<unsigned int *>(param));
            param = param + 1;
        }
    }
    else
    {
        readMem(param, count * 4);
    }
}
