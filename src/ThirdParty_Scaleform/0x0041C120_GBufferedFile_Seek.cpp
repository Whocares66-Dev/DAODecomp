#include "GFile.h"  // verified class header (tools/adopt.py)

// FUNCTION: 0x0041C120
SInt GBufferedFile::Seek(SInt offset, SInt origin)
{
    if (origin == Seek_Cur) {
        UInt pos = Pos;
        if (pos + offset < DataSize) {
            Pos = pos + offset;
            return Pos + (UInt)FilePos - DataSize;
        }
    } else if (origin == Seek_Set) {
        if ((UInt64)(UInt)offset >= FilePos - DataSize && (UInt64)(UInt)offset < FilePos) {
            Pos = DataSize - (UInt)FilePos + offset;
            return Pos - DataSize + (UInt)FilePos;
        }
    }
    FlushBuffer();
    return (SInt)(FilePos = pFile->Seek(offset, origin));
}
