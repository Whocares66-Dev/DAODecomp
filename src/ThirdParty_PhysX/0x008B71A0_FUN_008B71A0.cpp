#include "NXU/SchemaStream.h" // verified class header (tools/adopt.py)
namespace NXU
{
// FUNCTION: 0x008B71A0
void SchemaStream::read(unsigned int *param_1)
{
    if (swapBytes)
    {
        readMem(reinterpret_cast<unsigned char *>(param_1) + 3, 1);
        readMem(reinterpret_cast<unsigned char *>(param_1) + 2, 1);
        readMem(reinterpret_cast<unsigned char *>(param_1) + 1, 1);
        readMem(param_1, 1);
    }
    else
    {
        readMem(param_1, 4);
    }
}
} // namespace NXU
