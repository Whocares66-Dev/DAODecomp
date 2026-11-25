#include "GFile.h"  // verified class header (tools/adopt.py)

#include <string.h>

// FUNCTION: 0x0041C430
SInt GBufferedFile::Read(UByte* data, SInt count)
{
    if (BufferMode != ReadBuffer && !SetBufferMode(ReadBuffer)) {
        SInt bytesRead = pFile->Read(data, count);
        if (bytesRead > 0)
            FilePos += bytesRead;
        return bytesRead;
    }
    SInt available = DataSize - Pos;
    if (available >= count) {
        memcpy(data, pBuffer + Pos, count);
        Pos += count;
        return count;
    }
    memcpy(data, pBuffer + Pos, available);
    count -= available;
    data += available;
    Pos = DataSize;
    if (count > 0x1000) {
        SInt bytesRead = pFile->Read(data, count);
        if (bytesRead > 0) {
            FilePos += bytesRead;
            DataSize = 0;
            Pos = 0;
        }
        return available + (bytesRead == -1 ? 0 : bytesRead);
    }
    LoadBuffer();
    SInt refilled = DataSize - Pos;
    if (refilled < count)
        count = refilled;
    memcpy(data, pBuffer + Pos, count);
    Pos += count;
    return available + count;
}
