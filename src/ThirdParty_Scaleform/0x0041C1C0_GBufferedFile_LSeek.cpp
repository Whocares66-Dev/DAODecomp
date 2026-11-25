#include "GFile.h"  // verified class header (tools/adopt.py)

// FUNCTION: 0x0041C1C0
SInt64 GBufferedFile::LSeek(SInt64 offset, SInt origin)
{
    if (origin == Seek_Cur) {
        if (offset + Pos < DataSize) {
            Pos += (UInt)offset;
            return FilePos + Pos - DataSize;
        }
    } else if (origin == Seek_Set) {
        if (offset >= FilePos - DataSize && offset < FilePos) {
            Pos = DataSize + (UInt)offset - (UInt)FilePos;
            return FilePos + Pos - DataSize;
        }
    }
    FlushBuffer();
    return FilePos = pFile->LSeek(offset, origin);
}
