// Writes a 32-bit value: byte by byte, most significant first, when the
// stream's flag at +0x9f is set; otherwise the raw 4 bytes via writeMem.
#include "NXU/SchemaStream.h" // verified class header (tools/adopt.py)
namespace NXU
{
}

// FUNCTION: 0x008B7790
void NXU::SchemaStream::FUN_008B7790(unsigned int value)
{
    if (swapBytes)
    {
        unsigned char *b = (unsigned char *)&value;
        write(b[3]);
        write(b[2]);
        write(b[1]);
        write(b[0]);
        return;
        return;
    }
    writeMem(&value, 4);
}
