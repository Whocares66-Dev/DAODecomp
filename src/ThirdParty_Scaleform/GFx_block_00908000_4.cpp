#include "gfx/GMemory.h"
#include "GJPEGSystem_jpeglib.h"
#include <setjmp.h>
#include <windows.h>

extern void __cdecl jpeg_copy_critical_parameters(void *, void *);

struct RefObj
{
    int unk0;
    int unk4;
    volatile LONG refCount;
};

struct RefPtr
{
    RefObj *p;
    // Releases the reference-counted object; frees it when the count hits zero.
    void Release();
};

// From src/ThirdParty_Scaleform/0x0090AFA0_FUN_0090AFA0.cpp
// FUNCTION: 0x0090AFA0
void GJPEGOutputImpl_jpeglib::CopyCriticalParams(void *pSrcDecompressInfo)
{
    jpeg_copy_critical_parameters(pSrcDecompressInfo, &CInfo);
}

// From src/ThirdParty_Scaleform/0x0090B310_FUN_0090B310.cpp
// FUNCTION: 0x0090B310
void RefPtr::Release()
{
    RefObj *obj = p;
    if (InterlockedExchangeAdd(&obj->refCount, -1) - 1 == 0)
        GMemory::Free(obj);
}
