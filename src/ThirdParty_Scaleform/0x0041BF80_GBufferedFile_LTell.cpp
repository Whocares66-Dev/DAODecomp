#include "GFile.h"  // verified class header (tools/adopt.py)

// FUNCTION: 0x0041BF80
SInt64 GBufferedFile::LTell()
{
    if (BufferMode == ReadBuffer)
        return FilePos + ((UInt64)Pos - DataSize);
    SInt64 pos = pFile->LTell();
    if (pos != -1) {
        switch (BufferMode) {
        case ReadBuffer: pos -= (UInt)(DataSize - Pos); break;
        case WriteBuffer: pos += Pos; break;
        }
    }
    return pos;
}
