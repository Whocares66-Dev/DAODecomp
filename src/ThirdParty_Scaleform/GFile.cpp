#define GFILE_OUT_OF_LINE
#include "GFile.h"
#include <new>

// FUNCTION: 0x0041B8F0
inline __declspec(noinline) GFile::GFile() throw()
{
    SetRefCountMode(GFC_REFCOUNT_THREADSAFE);
}

GDelegatedFile *EmitGFileCtor(void *mem, GFile *pfile)
{
    return ::new (mem) GDelegatedFile(pfile);
}
