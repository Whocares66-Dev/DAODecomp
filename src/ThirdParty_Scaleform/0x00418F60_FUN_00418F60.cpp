#include "gfx/GRefCount.h"

// Non-thread-safe AddRef callback for GRefCountBaseImpl's normal GRefCountImpl table (0x00BF0DCC).
// FUNCTION: 0x00418F60
void GFASTCALL GRefCountBaseImpl_AddRefNormal(GRefCountBaseImpl* pbase)
{
    pbase->RefCount++;
}
