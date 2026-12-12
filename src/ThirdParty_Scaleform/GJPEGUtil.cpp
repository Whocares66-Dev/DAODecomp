// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "GJPEGSystem_jpeglib.h"
#include <string.h>
#include "gfx/GRefCount.h"

// libjpeg's data source manager (jpeglib.h); include/ has no libjpeg header.

extern "C"
{
    struct jpeg_source_mgr
    {
        const unsigned char *next_input_byte;
        size_t bytes_in_buffer;
        void (*init_source)(void *cinfo);
        unsigned char (*fill_input_buffer)(void *cinfo); // boolean
        void (*skip_input_data)(void *cinfo, long num_bytes);
        unsigned char (*resync_to_restart)(void *cinfo, int desired);
        void (*term_source)(void *cinfo);
    };

    // libjpeg's data destination manager
    struct jpeg_destination_mgr
    {
        unsigned char *next_output_byte;
        size_t free_in_buffer;
        void (*init_destination)(void *cinfo);
        unsigned char (*empty_output_buffer)(void *cinfo);
        void (*term_destination)(void *cinfo);
    };

    void *jpeg_std_error(void *err);

    unsigned char jpeg_resync_to_restart(void *cinfo, int desired);

    void jpeg_CreateCompress(GJPEGCompressStruct *, int, size_t);

    void jpeg_set_defaults(GJPEGCompressStruct *);

    void jpeg_set_quality(GJPEGCompressStruct *, int quality, int force_baseline);

    void jpeg_start_compress(GJPEGCompressStruct *, int write_all_tables);

    unsigned jpeg_write_scanlines(GJPEGCompressStruct *, unsigned char **, unsigned);

    void jpeg_write_coefficients(GJPEGCompressStruct *, const void *coef_arrays);

    void jpeg_copy_critical_parameters(void *srcinfo, GJPEGCompressStruct *dstinfo);
}
enum
{
    JPEG_BufferSize = 4096
};

// A jpeglib source manager reading from a GFile (or a memory buffer: pInStream 0).
struct GJPEGRwSource : public GNewOverrideBase
{
    jpeg_source_mgr pub;
    GPtr<GFile> pInStream;
    bool StartOfFile;
    UByte Buffer[JPEG_BufferSize];

    GJPEGRwSource(GFile *pin) throw(); // 0x0090AB80
    GJPEGRwSource(const jpeg_source_mgr &src)
    {
        pInStream = 0;
        StartOfFile = true;
        pub = src;
    }
};

// A jpeglib destination manager writing to a GFile.
struct GJPEGRwDest : public GNewOverrideBase
{
    jpeg_destination_mgr pub;
    GPtr<GFile> pOutStream;
    UByte Buffer[JPEG_BufferSize];

    GJPEGRwDest(GFile *pout) throw(); // 0x0090AE50
};

void error_exit(void *cinfo);

int JpegReadHeader(GJPEGDecompressStruct *cinfo, GJPEGErrorMgr *jerr, int require_image);

void setup_rw_source(GJPEGDecompressStruct *cinfo, GFile *pin);

void setup_rw_dest(GJPEGCompressStruct *cinfo, GFile *pout);

// FUNCTION: 0x0090A570
void init_source(void *cinfo)
{
    static_cast<GJPEGRwSource *>(static_cast<GJPEGDecompressStruct *>(cinfo)->src)->StartOfFile = true;
}

// FUNCTION: 0x0090A580
void init_destination(void *cinfo)
{
    GJPEGRwDest *pdest = static_cast<GJPEGRwDest *>(static_cast<GJPEGCompressStruct *>(cinfo)->dest);
    pdest->pub.next_output_byte = pdest->Buffer;
    pdest->pub.free_in_buffer = JPEG_BufferSize;
}

extern "C" int __cdecl _setjmp3(void *, int, ...);

extern "C" void jpeg_destroy_decompress(GJPEGDecompressStruct *);

extern "C" int jpeg_read_header(GJPEGDecompressStruct *, int);

extern "C" int jpeg_start_decompress(GJPEGDecompressStruct *);

extern "C" void jpeg_CreateDecompress(GJPEGDecompressStruct *, int, size_t);

extern "C" int jpeg_finish_decompress(GJPEGDecompressStruct *);

extern "C" unsigned jpeg_read_scanlines(GJPEGDecompressStruct *, unsigned char **, unsigned);

extern "C" void *jpeg_read_coefficients(GJPEGDecompressStruct *);

#pragma optimize("y", off)
// FUNCTION: 0x0090A5A0
__declspec(noinline) int JpegCreateDecompress(GJPEGDecompressStruct *cinfo, GJPEGErrorMgr *jerr)
{
    if (_setjmp3(*jerr->pjmp_buf, 0) != 0)
    {
        jpeg_destroy_decompress(cinfo);
        return 0;
    }
    jpeg_CreateDecompress(cinfo, 62, sizeof(*cinfo));
    return 1;
}

// FUNCTION: 0x0090A5F0
__declspec(noinline) int JpegReadHeader(GJPEGDecompressStruct *cinfo, GJPEGErrorMgr *jerr, int require_image)
{
    if (_setjmp3(*jerr->pjmp_buf, 0) != 0)
    {
        jpeg_destroy_decompress(cinfo);
        return 0;
    }
    jpeg_read_header(cinfo, require_image);
    return 1;
}

#pragma optimize("", on)
// Called when jpeglib has a fatal error: keeps the message and returns to the setjmp point.
// FUNCTION: 0x0090A640
void error_exit(void *cinfo)
{
    GJPEGErrorMgr *myerr = static_cast<GJPEGErrorMgr *>(static_cast<GJPEGDecompressStruct *>(cinfo)->err);
    char buffer[200];
    myerr->format_message(cinfo, buffer);
    strcpy_s(myerr->errorMessage, sizeof(myerr->errorMessage), buffer);
    longjmp(*myerr->pjmp_buf, 1);
}

// FUNCTION: 0x0090A6A0
static __declspec(noinline) void *setup_jpeg_err(GJPEGErrorMgr *jerr)
{
    void *err = jpeg_std_error(jerr);
    jerr->error_exit = error_exit;
    return err;
}

// FUNCTION: 0x0090A6B0
int GJPEGInputImpl_jpeglib::StartImage()
{
    if (!ErrorOccurred)
    {
        if (setjmp(*JErr.pjmp_buf))
        {
            jpeg_destroy_decompress(&CInfo);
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
// Reads the next block from the stream; inserts a fake EOI at the end, and swaps the SWF-style FFD9FFD8 start.
// FUNCTION: 0x0090A760
unsigned char fill_input_buffer(void *cinfo)
{
    GJPEGRwSource *psrc = static_cast<GJPEGRwSource *>(static_cast<GJPEGDecompressStruct *>(cinfo)->src);
    UByte *buffer = psrc->Buffer;
    UInt bytesRead = psrc->pInStream->Read(buffer, JPEG_BufferSize);
    if (bytesRead <= 0)
    {
        if (psrc->StartOfFile)
            return false;
        buffer[0] = 0xff;
        psrc->Buffer[1] = 0xd9;
        bytesRead = 2;
    }
    if (psrc->StartOfFile && bytesRead >= 4 && buffer[0] == 0xff && psrc->Buffer[1] == 0xd9 &&
        psrc->Buffer[2] == 0xff && psrc->Buffer[3] == 0xd8)
    {
        psrc->Buffer[1] = 0xd8;
        psrc->Buffer[3] = 0xd9;
    }
    psrc->pub.next_input_byte = buffer;
    psrc->pub.bytes_in_buffer = bytesRead;
    psrc->StartOfFile = 0;
    return true;
}

// FUNCTION: 0x0090A7D0
void skip_input_data(void *cinfo, long num_bytes)
{
    GJPEGRwSource *psrc = static_cast<GJPEGRwSource *>(static_cast<GJPEGDecompressStruct *>(cinfo)->src);

    if (num_bytes > 0)
    {
        while (num_bytes > (long)psrc->pub.bytes_in_buffer)
        {
            num_bytes -= (long)psrc->pub.bytes_in_buffer;
            fill_input_buffer(cinfo);
        }
        psrc->pub.next_input_byte += (size_t)num_bytes;
        psrc->pub.bytes_in_buffer -= (size_t)num_bytes;
    }
}

// Writes the whole buffer to the stream.
// FUNCTION: 0x0090A810
unsigned char empty_output_buffer(void *cinfo)
{
    GJPEGRwDest *pdest = static_cast<GJPEGRwDest *>(static_cast<GJPEGCompressStruct *>(cinfo)->dest);
    if (pdest->pOutStream->Write(pdest->Buffer, JPEG_BufferSize) != JPEG_BufferSize)
        return false;
    pdest->pub.next_output_byte = pdest->Buffer;
    pdest->pub.free_in_buffer = JPEG_BufferSize;
    return true;
}

// FUNCTION: 0x0090A850
GJPEGInputImpl_jpeglib::GJPEGInputImpl_jpeglib(int, const UByte *pbuffer, UPInt bufSize) throw()
{
    jpeg_source_mgr src;
    memset(&src, 0, sizeof(src));
    src.bytes_in_buffer = bufSize;
    src.next_input_byte = pbuffer;
    ErrorOccurred = false;
    CompressorOpened = false;

    CInfo.err = setup_jpeg_err(&JErr);
    if (JpegCreateDecompress(&CInfo, &JErr))
    {
        CInfo.src = new GJPEGRwSource(src);
        JpegReadHeader(&CInfo, &JErr, 0);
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
    GJPEGRwSource *source = static_cast<GJPEGRwSource *>(CInfo.src);
    if (source)
    {
        source->pub.bytes_in_buffer = 0;
        source->pub.next_input_byte = 0;
    }
}

// FUNCTION: 0x0090A960
int GJPEGInputImpl_jpeglib::StartRawImage()
{
    if (!ErrorOccurred)
    {
        if (setjmp(*JErr.pjmp_buf))
        {
            jpeg_destroy_decompress(&CInfo);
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
            jpeg_destroy_decompress(&CInfo);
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
            jpeg_destroy_decompress(&CInfo);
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
            jpeg_destroy_decompress(&CInfo);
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

// Nothing to release (the reader owns the source manager).
static void term_source(void *)
{
}

// From src/ThirdParty_Scaleform/0x0090AB50_FUN_0090AB50.cpp
// FUNCTION: 0x0090AB50
GJPEGInput *GJPEGSystem_jpeglib::CreateSwfJpeg2HeaderOnly(const UByte *pbuffer, UPInt bufSize)
{
    GJPEGInputImpl_jpeglib *p = (GJPEGInputImpl_jpeglib *)GMemory::Alloc(0x310);
    if (p)
    {
        return new (p) GJPEGInputImpl_jpeglib(0, pbuffer, bufSize);
    }
    return 0;
}

// FUNCTION: 0x0090AB80
GJPEGRwSource::GJPEGRwSource(GFile *pin) throw()
{
    pInStream = pin;
    StartOfFile = true;
    pub.init_source = init_source;
    pub.fill_input_buffer = fill_input_buffer;
    pub.skip_input_data = skip_input_data;
    pub.resync_to_restart = jpeg_resync_to_restart;
    pub.term_source = term_source;
    pub.bytes_in_buffer = 0;
    pub.next_input_byte = 0;
}

// FUNCTION: 0x0090ABF0
void setup_rw_source(GJPEGDecompressStruct *cinfo, GFile *pin)
{
    cinfo->src = new GJPEGRwSource(pin);
}

// FUNCTION: 0x0090AC20
GJPEGInputImpl_jpeglib::GJPEGInputImpl_jpeglib(GFile *pin) throw()
{
    ErrorOccurred = false;
    CompressorOpened = false;

    CInfo.err = setup_jpeg_err(&JErr);
    if (JpegCreateDecompress(&CInfo, &JErr))
    {
        setup_rw_source(&CInfo, pin);
        StartImage();
    }
}

// FUNCTION: 0x0090AC90
GJPEGInputImpl_jpeglib::GJPEGInputImpl_jpeglib(int, GFile *pin) throw()
{
    ErrorOccurred = false;
    CompressorOpened = false;

    CInfo.err = setup_jpeg_err(&JErr);
    if (JpegCreateDecompress(&CInfo, &JErr))
    {
        setup_rw_source(&CInfo, pin);
        JpegReadHeader(&CInfo, &JErr, 0);
    }
}

// From src/ThirdParty_Scaleform/0x0090AD00_FUN_0090AD00.cpp
// FUNCTION: 0x0090AD00
GJPEGInput *GJPEGSystem_jpeglib::CreateInput(GFile *file)
{
    if (file && (unsigned char)file->IsValid())
    {
        void *p = GMemory::Alloc(0x310);
        if (p)
            return new (p) GJPEGInputImpl_jpeglib(file);
    }
    return 0;
}

// From src/ThirdParty_Scaleform/0x0090AD40_FUN_0090AD40.cpp
// FUNCTION: 0x0090AD40
GJPEGInput *GJPEGSystem_jpeglib::CreateSwfJpeg2HeaderOnly(GFile *file)
{
    if (file && (unsigned char)file->IsValid())
    {
        void *p = GMemory::Alloc(0x310);
        if (p)
            return new (p) GJPEGInputImpl_jpeglib(0, file);
    }
    return 0;
}

// Writes what is left and frees the destination manager.
// FUNCTION: 0x0090AD80
void term_destination(void *cinfo)
{
    GJPEGRwDest *pdest = static_cast<GJPEGRwDest *>(static_cast<GJPEGCompressStruct *>(cinfo)->dest);
    SPInt datacount = JPEG_BufferSize - pdest->pub.free_in_buffer;
    if (datacount > 0)
    {
        if (pdest->pOutStream->Write(pdest->Buffer, SInt(datacount)) != datacount)
            return;
    }
    delete pdest;
    static_cast<GJPEGCompressStruct *>(cinfo)->dest = 0;
}

// FUNCTION: 0x0090ADD0
GJPEGInputImpl_jpeglib::~GJPEGInputImpl_jpeglib()
{
    GJPEGInputImpl_jpeglib::FinishImage();
    delete static_cast<GJPEGRwSource *>(CInfo.src);
    CInfo.src = 0;
    jpeg_destroy_decompress(&CInfo);
    GMemory::FreeAligned(JErr.pjmp_buf);
}

// FUNCTION: 0x0090AE30 GJPEGInputImpl_jpeglib::`scalar deleting destructor'

// FUNCTION: 0x0090AE50
GJPEGRwDest::GJPEGRwDest(GFile *pout) throw()
{
    pOutStream = pout;
    pub.init_destination = init_destination;
    pub.empty_output_buffer = empty_output_buffer;
    pub.term_destination = term_destination;
    pub.next_output_byte = Buffer;
    pub.free_in_buffer = JPEG_BufferSize;
}

// FUNCTION: 0x0090AEB0
void setup_rw_dest(GJPEGCompressStruct *cinfo, GFile *pout)
{
    cinfo->dest = new GJPEGRwDest(pout);
}

// FUNCTION: 0x0090AEE0
GJPEGOutputImpl_jpeglib::GJPEGOutputImpl_jpeglib(GFile *pout, int width, int height, int quality) throw()
{
    CInfo.err = jpeg_std_error(&JErr);
    jpeg_CreateCompress(&CInfo, 62, sizeof(CInfo));
    setup_rw_dest(&CInfo, pout);
    CInfo.image_width = width;
    CInfo.image_height = height;
    CInfo.input_components = 3;
    CInfo.in_color_space = 2;
    jpeg_set_defaults(&CInfo);
    jpeg_set_quality(&CInfo, quality, 1);
    jpeg_start_compress(&CInfo, 1);
}

// FUNCTION: 0x0090AF60
void GJPEGOutputImpl_jpeglib::WriteScanline(unsigned char *prgbData)
{
    jpeg_write_scanlines(&CInfo, &prgbData, 1);
}

// FUNCTION: 0x0090AF80
void GJPEGOutputImpl_jpeglib::WriteRawData(const void *prawData)
{
    jpeg_write_coefficients(&CInfo, prawData);
}

// Shared ICF stubs (0x004F9390).
void *GJPEGInputImpl_jpeglib::GetCInfo()
{
    return &CInfo;
}

void *GJPEGOutputImpl_jpeglib::GetCInfo()
{
    return &CInfo;
}

// FUNCTION: 0x0090AFA0
void GJPEGOutputImpl_jpeglib::CopyCriticalParams(void *pSrcDecompressInfo)
{
    jpeg_copy_critical_parameters(pSrcDecompressInfo, &CInfo);
}

// FUNCTION: 0x0090AFC0 GJPEGOutputImpl_jpeglib::`scalar deleting destructor'

// A compressor for raw (coefficient) output: no image parameters.
// FUNCTION: 0x0090B000
GJPEGOutputImpl_jpeglib::GJPEGOutputImpl_jpeglib(GFile *pout) throw()
{
    CInfo.err = jpeg_std_error(&JErr);
    jpeg_CreateCompress(&CInfo, 62, sizeof(CInfo));
    setup_rw_dest(&CInfo, pout);
}

// From src/ThirdParty_Scaleform/0x0090B040_FUN_0090B040.cpp
// FUNCTION: 0x0090B040
GJPEGOutput *GJPEGSystem_jpeglib::CreateOutput(GFile *file, int width, int height, int quality)
{
    if (file && file->IsWritable())
    {
        void *p = GMemory::Alloc(0x1f8);
        if (p)
            return ::new (p) GJPEGOutputImpl_jpeglib(file, width, height, quality);
    }
    return 0;
}

// From src/ThirdParty_Scaleform/0x0090B090_FUN_0090B090.cpp
// FUNCTION: 0x0090B090
GJPEGOutput *GJPEGSystem_jpeglib::CreateOutput(GFile *stream)
{
    if (stream && stream->IsWritable())
        return new GJPEGOutputImpl_jpeglib(stream);
    return 0;
}

// The jpeglib-based system installed by GFxJpegSupport::GFxJpegSupport.
// FUNCTION: 0x00AD44F0 `dynamic initializer for 'g_jpegSystemInstance''
// FUNCTION: 0x00AD9020 `dynamic atexit destructor for 'g_jpegSystemInstance''
GJPEGSystem_jpeglib g_jpegSystemInstance;
