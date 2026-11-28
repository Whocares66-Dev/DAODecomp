// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "GJPEGSystem_jpeglib.h"
#include <string.h>

// libjpeg's data source manager (jpeglib.h); include/ has no libjpeg header.
extern "C"
{
    struct jpeg_source_mgr
    {
        const unsigned char *next_input_byte;
        size_t bytes_in_buffer;
        void (*init_source)(void *cinfo);
        int (*fill_input_buffer)(void *cinfo);
        void (*skip_input_data)(void *cinfo, long num_bytes);
        int (*resync_to_restart)(void *cinfo, int desired);
        void (*term_source)(void *cinfo);
    };
    void *jpeg_std_error(void *err);
}

void FUN_0090A640(void *context);
int FUN_0090A5F0(GJPEGDecompressStruct *cinfo, GJPEGErrorMgr *jerr, int require_image);
void FUN_0090ABF0(GJPEGDecompressStruct *cinfo, GFile *input);

extern "C" int __cdecl _setjmp3(void *, int, ...);
extern "C" void jpeg_destroy(GJPEGDecompressStruct *);
extern "C" int jpeg_read_header(GJPEGDecompressStruct *, int);
extern "C" int jpeg_start_decompress(GJPEGDecompressStruct *);
extern "C" void jpeg_CreateDecompress(GJPEGDecompressStruct *, int, size_t);
extern "C" int jpeg_finish_decompress(GJPEGDecompressStruct *);
extern "C" unsigned jpeg_read_scanlines(GJPEGDecompressStruct *, unsigned char **, unsigned);
extern "C" void *jpeg_read_coefficients(GJPEGDecompressStruct *);

// Initialize the decompressor under libjpeg's error handler.
#pragma optimize("y", off)
// FUNCTION: 0x0090A5A0
__declspec(noinline) int FUN_0090A5A0(GJPEGDecompressStruct *cinfo, GJPEGErrorMgr *jerr)
{
    if (_setjmp3(*jerr->pjmp_buf, 0) != 0)
    {
        jpeg_destroy(cinfo);
        return 0;
    }
    jpeg_CreateDecompress(cinfo, 62, sizeof(*cinfo));
    return 1;
}
#pragma optimize("y", on)

// FUNCTION: 0x0090A6A0
static __declspec(noinline) void *setup_jpeg_err(GJPEGErrorMgr *jerr)
{
    void *err = jpeg_std_error(jerr);
    jerr->error_exit = FUN_0090A640;
    return err;
}

// Memory source: the source manager plus the stream and a read buffer.
struct rw_source_memory : public GNewOverrideBase
{
    jpeg_source_mgr pub;
    GPtr<GFile> pInStream;
    bool StartOfFile;
    UByte Buffer[4096];

    rw_source_memory(const jpeg_source_mgr &src)
    {
        pInStream = 0;
        StartOfFile = true;
        pub = src;
    }
};

// FUNCTION: 0x0090A6B0
int GJPEGInputImpl_jpeglib::StartImage()
{
    if (!ErrorOccurred)
    {
        if (setjmp(*JErr.pjmp_buf))
        {
            jpeg_destroy(&CInfo);
            CompressorOpened = false;
            ErrorOccurred = true;
            return 0;
        }

        if (CInfo.global_state != 202)
            jpeg_read_header(&CInfo, 1);
        jpeg_start_decompress(&CInfo);
        CompressorOpened = true;
        return 1;
    }
    return 0;
}

// Opens a decompressor over an in-memory buffer.
// FUNCTION: 0x0090A850
GJPEGInputImpl_jpeglib::GJPEGInputImpl_jpeglib(int, int pbuffer, int bufSize) throw()
{
    jpeg_source_mgr src;
    memset(&src, 0, sizeof(src));
    src.bytes_in_buffer = (size_t)bufSize;
    src.next_input_byte = (const unsigned char *)pbuffer;
    ErrorOccurred = false;
    CompressorOpened = false;

    CInfo.err = setup_jpeg_err(&JErr);
    if (FUN_0090A5A0(&CInfo, &JErr))
    {
        CInfo.src = (jpeg_source_mgr *)new rw_source_memory(src);
        FUN_0090A5F0(&CInfo, &JErr, 0);
    }
}

// FUNCTION: 0x0090A930
bool GJPEGInputImpl_jpeglib::IsErrorOccurred() const
{
    return ErrorOccurred;
}

// FUNCTION: 0x0090A940
void GJPEGInputImpl_jpeglib::DiscardPartialBuffer()
{
    jpeg_source_mgr *source = static_cast<jpeg_source_mgr *>(CInfo.src);
    if (source)
    {
        source->bytes_in_buffer = 0;
        source->next_input_byte = 0;
    }
}

// FUNCTION: 0x0090A960
int GJPEGInputImpl_jpeglib::StartRawImage()
{
    if (!ErrorOccurred)
    {
        if (setjmp(*JErr.pjmp_buf))
        {
            jpeg_destroy(&CInfo);
            CompressorOpened = false;
            ErrorOccurred = true;
            return 0;
        }

        if (CInfo.global_state != 202)
            jpeg_read_header(&CInfo, 1);
        CompressorOpened = true;
        return 1;
    }
    return 0;
}

// FUNCTION: 0x0090A9E0
int GJPEGInputImpl_jpeglib::FinishImage()
{
    if (ErrorOccurred)
        return 0;
    if (CompressorOpened)
    {
        if (setjmp(*JErr.pjmp_buf))
        {
            jpeg_destroy(&CInfo);
            CompressorOpened = 0;
            ErrorOccurred = 1;
            return 0;
        }
        jpeg_finish_decompress(&CInfo);
        CompressorOpened = 0;
    }
    return 1;
}

// FUNCTION: 0x0090AA50
UInt GJPEGInputImpl_jpeglib::GetHeight() const
{
    return CInfo.output_height;
}

// FUNCTION: 0x0090AA60
UInt GJPEGInputImpl_jpeglib::GetWidth() const
{
    return CInfo.output_width;
}

// FUNCTION: 0x0090AA70
int GJPEGInputImpl_jpeglib::ReadScanline(unsigned char *row)
{
    if (!ErrorOccurred)
    {
        if (setjmp(*JErr.pjmp_buf))
        {
            jpeg_destroy(&CInfo);
            CompressorOpened = 0;
            ErrorOccurred = 1;
        }
        else
        {
            jpeg_read_scanlines(&CInfo, &row, 1);
            return 1;
        }
    }
    return 0;
}

// FUNCTION: 0x0090AAE0
int GJPEGInputImpl_jpeglib::ReadRawData(void **out)
{
    if (!ErrorOccurred)
    {
        if (setjmp(*JErr.pjmp_buf))
        {
            jpeg_destroy(&CInfo);
            CompressorOpened = 0;
            ErrorOccurred = 1;
        }
        else
        {
            *out = jpeg_read_coefficients(&CInfo);
            return 1;
        }
    }
    return 0;
}

// FUNCTION: 0x0090AC20
GJPEGInputImpl_jpeglib::GJPEGInputImpl_jpeglib(GFile *pin) throw()
{
    ErrorOccurred = false;
    CompressorOpened = false;

    CInfo.err = setup_jpeg_err(&JErr);
    if (FUN_0090A5A0(&CInfo, &JErr))
    {
        FUN_0090ABF0(&CInfo, pin);
        StartImage();
    }
}

// FUNCTION: 0x0090AC90
GJPEGInputImpl_jpeglib::GJPEGInputImpl_jpeglib(int, GFile *pin) throw()
{
    ErrorOccurred = false;
    CompressorOpened = false;

    CInfo.err = setup_jpeg_err(&JErr);
    if (FUN_0090A5A0(&CInfo, &JErr))
    {
        FUN_0090ABF0(&CInfo, pin);
        FUN_0090A5F0(&CInfo, &JErr, 0);
    }
}

// FUNCTION: 0x0090ADD0
GJPEGInputImpl_jpeglib::~GJPEGInputImpl_jpeglib()
{
    GJPEGInputImpl_jpeglib::FinishImage();
    delete static_cast<rw_source_memory *>(CInfo.src);
    CInfo.src = 0;
    jpeg_destroy(&CInfo);
    GMemory::FreeAligned(JErr.pjmp_buf);
}

// FUNCTION: 0x0090AE30 GJPEGInputImpl_jpeglib::`scalar deleting destructor'
