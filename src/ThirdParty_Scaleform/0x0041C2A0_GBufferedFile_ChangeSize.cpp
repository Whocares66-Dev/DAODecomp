#include "GFile.h"  // verified class header (tools/adopt.py)

// FUNCTION: 0x0041C2A0
bool GBufferedFile::ChangeSize(SInt newSize)
{
    FlushBuffer();
    return pFile->ChangeSize(newSize);
}
