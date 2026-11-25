// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "GFile.h"  // verified class header (tools/adopt.py)
#include "gfx/GMemory.h"

// FUNCTION: 0x0041C2F0
GBufferedFile::~GBufferedFile() throw()
{
    if (pFile)
        FlushBuffer();
    if (pBuffer)
        GFREE_ALIGN(pBuffer);
}

// FUNCTION: 0x0041C530 GBufferedFile::`vector deleting destructor'
