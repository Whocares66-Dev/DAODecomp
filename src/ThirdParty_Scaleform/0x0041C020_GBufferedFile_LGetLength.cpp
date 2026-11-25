#include "GFile.h"  // verified class header (tools/adopt.py)

// FUNCTION: 0x0041C020
SInt64 GBufferedFile::LGetLength()
{
    SInt64 length = pFile->LGetLength();
    if (length != -1 && BufferMode == WriteBuffer) {
        SInt64 buffered = pFile->LTell() + Pos;
        if (buffered > length)
            length = buffered;
    }
    return length;
}
