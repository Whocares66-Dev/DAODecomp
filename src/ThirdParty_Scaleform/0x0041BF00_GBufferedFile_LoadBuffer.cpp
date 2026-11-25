#include "GFile.h"  // verified class header (tools/adopt.py)

// FUNCTION: 0x0041BF00
void GBufferedFile::LoadBuffer()
{
    if (BufferMode == ReadBuffer) {
        SInt n = pFile->Read(pBuffer, 0x1ff8);
        Pos = 0;
        n &= (n < 0) - 1;
        FilePos += (UInt)n;
        DataSize = n;
    }
}
