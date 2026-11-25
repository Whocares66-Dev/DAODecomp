#include "GFile.h"  // verified class header (tools/adopt.py)

// FUNCTION: 0x0041C330
bool GBufferedFile::SetBufferMode(BufferModeType mode)
{
    if (!pBuffer)
        return false;
    if (mode != BufferMode)
        FlushBuffer();
    if (mode == WriteBuffer && (!pFile || !pFile->IsWritable()))
        return false;
    BufferMode = mode;
    Pos = 0;
    DataSize = 0;
    return true;
}
