#pragma once
#include <setjmp.h>
#include "gfx/GRefCount.h"
#include "gfx/GJPEGUtil.h"
#include "GFile.h"
#include "GJPEGSystem.h"
struct GJPEGRwDest;

extern "C" void jpeg_finish_compress(void *);
extern "C" void jpeg_destroy_compress(void *);

struct GJPEGErrorMgr
{
    void (*error_exit)(void *);             // +0x00 libjpeg's jpeg_error_mgr (0x84 bytes)
    void (*emit_message)(void *, int);      // +0x04
    void (*output_message)(void *);         // +0x08
    void (*format_message)(void *, char *); // +0x0C
    char pad10[0x74];                       // rest of jpeg_error_mgr
    char errorMessage[200];                 // +0x84 JMSG_LENGTH_MAX
    jmp_buf *pjmp_buf;                      // +0x14C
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
typedef char GJPEGInputImpl_jpeglib_size_check[sizeof(GJPEGInputImpl_jpeglib) == 0x310 ? 1 : -1];

// libjpeg's compressor state (jpeg_CreateCompress is passed size 0x168); 8-aligned like the decompressor's.
struct __declspec(align(8)) GJPEGCompressStruct
{
    void *err;
    char pad4[0x14];
    GJPEGRwDest *dest;           // +0x18
    UInt image_width;     // +0x1C
    UInt image_height;    // +0x20
    int input_components; // +0x24
    int in_color_space;   // +0x28
    char pad2C[0x13C];
};

// libjpeg's error manager for the compressor (0x84 bytes).
struct GJPEGCompressErrorMgr
{
    void (*error_exit)(void *);
    char pad4[0x80];
};

class GJPEGOutputImpl_jpeglib : public GJPEGOutput
{
  public:
    GJPEGCompressStruct CInfo;  // +0x08 (0x168)
    GJPEGCompressErrorMgr JErr; // +0x170 (0x84)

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
typedef char GJPEGOutputImpl_jpeglib_size_check[sizeof(GJPEGOutputImpl_jpeglib) == 0x1F8 ? 1 : -1];

class GJPEGSystem_jpeglib : public GJPEGSystem
{
  public:
    virtual ~GJPEGSystem_jpeglib()
    {
    }
    virtual GJPEGInput *CreateInput(GFile *pin);                                        // 0x0090AD00
    virtual GJPEGInput *CreateSwfJpeg2HeaderOnly(GFile *pin);                           // 0x0090AD40
    virtual GJPEGInput *CreateSwfJpeg2HeaderOnly(const UByte *pbuffer, UPInt bufSize);  // 0x0090AB50
    virtual GJPEGOutput *CreateOutput(GFile *pout, int width, int height, int quality); // 0x0090B040
    virtual GJPEGOutput *CreateOutput(GFile *pout);                                     // 0x0090B090
};
