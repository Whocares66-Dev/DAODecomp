#pragma once
// The jpeg reader and writer of GJPEGSystem_jpeglib over libjpeg 6b (defined in GJPEGUtil.cpp).
#include "gfx/GRefCount.h"
#include "gfx/GJPEGUtil.h"
#include "GFile.h"
#include <setjmp.h>
#include <stdio.h>
extern "C"
{
#include <jpeglib.h>
}

// libjpeg's error manager (0x84 bytes) plus the message and the setjmp target error_exit returns to.
struct GJPEGErrorMgr : public jpeg_error_mgr
{
    char errorMessage[JMSG_LENGTH_MAX]; // +0x84
    jmp_buf *pjmp_buf;                  // +0x14C
    GJPEGErrorMgr()
    {
        pjmp_buf = (jmp_buf *)GALLOC_ALIGN(sizeof(jmp_buf), 32);
    }
};

class GJPEGInputImpl_jpeglib : public GJPEGInput
{
  public:
    jpeg_decompress_struct CInfo; // +0x08 (0x1B0)
    GJPEGErrorMgr JErr;           // +0x1B8 (0x150, pjmp_buf at +0x304)
    bool CompressorOpened;        // +0x308
    bool ErrorOccurred;           // +0x309

    GJPEGInputImpl_jpeglib(int, const UByte *pbuffer, UPInt bufSize) throw(); // 0x0090A850
    GJPEGInputImpl_jpeglib(GFile *) throw();                                  // 0x0090AC20
    GJPEGInputImpl_jpeglib(int, GFile *) throw();                             // 0x0090AC90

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

class GJPEGOutputImpl_jpeglib : public GJPEGOutput
{
  public:
    jpeg_compress_struct CInfo; // +0x08 (0x168)
    jpeg_error_mgr JErr;        // +0x170 (0x84)

    GJPEGOutputImpl_jpeglib(GFile *pout, int width, int height, int quality) throw(); // 0x0090AEE0
    GJPEGOutputImpl_jpeglib(GFile *pout) throw();                                     // 0x0090B000

    __forceinline void *operator new(unsigned int size)
    {
        return GMemory::Alloc(size);
    }

    // inlined into the scalar deleting destructor 0x0090AFC0
    virtual ~GJPEGOutputImpl_jpeglib()
    {
        jpeg_finish_compress(&CInfo);
        jpeg_destroy_compress(&CInfo);
    }
    virtual void WriteScanline(unsigned char *prgbData);       // 0x0090AF60
    virtual void WriteRawData(const void *prawData);           // 0x0090AF80
    virtual void CopyCriticalParams(void *pSrcDecompressInfo); // 0x0090AFA0
    virtual void *GetCInfo();
};
