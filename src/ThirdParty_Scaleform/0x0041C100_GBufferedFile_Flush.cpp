#include "GFile.h"  // verified class header (tools/adopt.py)

// FUNCTION: 0x0041C100
bool GBufferedFile::Flush()
{
    FlushBuffer();
    return pFile->Flush();
}
