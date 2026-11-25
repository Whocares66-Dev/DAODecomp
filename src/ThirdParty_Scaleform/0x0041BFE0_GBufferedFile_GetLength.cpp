#include "GFile.h"  // verified class header (tools/adopt.py)

// FUNCTION: 0x0041BFE0
SInt GBufferedFile::GetLength()
{
    SInt length = pFile->GetLength();
    if (length != -1 && BufferMode == WriteBuffer) {
        SInt end = pFile->Tell() + Pos;
        if (end <= length)
            end = length;
        return end;
    }
    return length;
}
