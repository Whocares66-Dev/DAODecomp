#include "GFile.h"  // verified class header (tools/adopt.py)

#include "gfx/GMemory.h"

// FUNCTION: 0x0041BDD0
GBufferedFile::GBufferedFile() throw()
{
    void* p = GMemory::AllocAligned(0x1ff8, 0x20);
    BufferMode = NoBuffer;
    FilePos = 0;
    pBuffer = (UByte*)p;
}
