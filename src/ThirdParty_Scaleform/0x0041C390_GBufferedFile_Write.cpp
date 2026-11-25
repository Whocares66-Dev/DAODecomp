#include "GFile.h"  // verified class header (tools/adopt.py)

#include <string.h>

// FUNCTION: 0x0041C390
SInt GBufferedFile::Write(const UByte* data, SInt count)
{
    if (BufferMode != WriteBuffer && !SetBufferMode(WriteBuffer)) {
        SInt result = pFile->Write(data, count);
        if (result > 0)
            FilePos += result;
        return result;
    }
    if ((SInt)(0x1ff8 - Pos) < count) {
        FlushBuffer();
        if (count > 0x1000) {
            SInt result = pFile->Write(data, count);
            if (result > 0)
                FilePos += result;
            return result;
        }
    }
    memcpy(pBuffer + Pos, data, count);
    Pos += count;
    return count;
}
