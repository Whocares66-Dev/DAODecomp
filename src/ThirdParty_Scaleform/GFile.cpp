// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "GFile.h"
#include <new>

// FUNCTION: 0x0041B8F0 GFile::GFile

GDelegatedFile *EmitGFileCtor(void *mem, GFile *pfile)
{
    return ::new (mem) GDelegatedFile(pfile);
}
