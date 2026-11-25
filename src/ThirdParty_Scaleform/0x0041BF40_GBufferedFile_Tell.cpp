#include "GFile.h"  // verified class header (tools/adopt.py)

// FUNCTION: 0x0041BF40
SInt GBufferedFile::Tell()
{
    if (BufferMode == ReadBuffer)
        return (SInt)FilePos - DataSize + Pos;
    SInt pos = pFile->Tell();
    if (pos != -1) {
        switch (BufferMode) {
        case ReadBuffer: pos += Pos - DataSize; break;
        case WriteBuffer: pos += Pos; break;
        }
    }
    return pos;
}
