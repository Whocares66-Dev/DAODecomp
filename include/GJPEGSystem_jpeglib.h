#pragma once
#include <setjmp.h>
#include "gfx/GRefCount.h"
#include "gfx/GJPEGUtil.h"
#include "GFile.h"
#include "GJPEGSystem.h"
#include <new>

struct GJPEGErrorMgr
{
    void (*error_exit)(void *);
    char pad[0x148];
    jmp_buf *pjmp_buf;
    GJPEGErrorMgr()
    {
        pjmp_buf = (jmp_buf *)GALLOC_ALIGN(sizeof(jmp_buf), 32);
    }
};

struct __declspec(align(8)) GJPEGDecompressStruct
{
    void *err;
    char pad4[0x10];
    int global_state; // +0x14, read by StartImage and StartRawImage
    void *src;
    char pad1C[0x40];
    UInt output_width;  // +0x5C (+0x64 in GJPEGInputImpl_jpeglib)
    UInt output_height; // +0x60 (+0x68 in GJPEGInputImpl_jpeglib)
    char pad64[0x14C];
};

class GJPEGInputImpl_jpeglib : public GJPEGInput
{
  public:
    GJPEGDecompressStruct CInfo; // +0x08 (0x1B0)
    GJPEGErrorMgr JErr;          // +0x1B8 (0x150, pjmp_buf at +0x304)
    bool CompressorOpened;       // +0x308
    bool ErrorOccurred;          // +0x309

    GJPEGInputImpl_jpeglib(int, int, int) throw(); // 0x0090A850
    GJPEGInputImpl_jpeglib(GFile *) throw();       // 0x0090AC20
    GJPEGInputImpl_jpeglib(int, GFile *) throw();  // 0x0090AC90

    using GNewOverrideBase::operator new;
    inline void *operator new(size_t, void *p)
    {
        return p;
    }

    virtual ~GJPEGInputImpl_jpeglib();
    virtual void DiscardPartialBuffer();               // 0x0090A940
    virtual int StartImage();                          // 0x0090A6B0
    virtual int StartRawImage();                       // 0x0090A960
    virtual int FinishImage();                         // 0x0090A9E0
    virtual UInt GetHeight() const;                    // 0x0090AA50
    virtual UInt GetWidth() const;                     // 0x0090AA60
    virtual int ReadScanline(unsigned char *prgbData); // 0x0090AA70
    virtual int ReadRawData(void **pprawData);         // 0x0090AAE0
    virtual void *GetCInfo();                          // 0x004F9390
    virtual bool IsErrorOccurred() const;              // 0x0090A930
};
typedef char GJPEGInputImpl_jpeglib_size_check[sizeof(GJPEGInputImpl_jpeglib) == 0x310 ? 1 : -1];

class GJPEGOutputImpl_jpeglib
{
    int pad[0x1f8 / 4];

  public:
    __forceinline void *operator new(unsigned int size)
    {
        return GMemory::Alloc(size);
    }
    GJPEGOutputImpl_jpeglib(int, int, int, int) throw();
    GJPEGOutputImpl_jpeglib(void *) throw();
};
class GJPEGSystem_jpeglib : public GJPEGSystem
{
  public:
    virtual ~GJPEGSystem_jpeglib()
    {
    }
    virtual GJPEGInputImpl_jpeglib *FUN_0090AD00(GFile *);
    virtual GJPEGInputImpl_jpeglib *FUN_0090AD40(GFile *);
    virtual GJPEGInputImpl_jpeglib *vfunction3(int a, int b);
    virtual GJPEGOutputImpl_jpeglib *FUN_0090B040(GFile *, int, int, int);
    virtual GJPEGOutputImpl_jpeglib *FUN_0090B090(void *);
};
