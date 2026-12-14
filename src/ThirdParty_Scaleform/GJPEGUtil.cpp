// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "GJPEGSystem_jpeglib.h"
#include "GJPEGImpl_jpeglib.h"
#include <string.h>

enum
{
    JPEG_BufferSize = 4096
};

// A jpeglib source manager reading from a GFile (or a memory buffer: pInStream 0).
struct GJPEGRwSource : public GNewOverrideBase, public jpeg_source_mgr
{
    GPtr<GFile> pInStream;
    bool StartOfFile;
    UByte Buffer[JPEG_BufferSize];

    GJPEGRwSource(GFile *pin) throw(); // 0x0090AB80
    GJPEGRwSource(const jpeg_source_mgr &src)
    {
        pInStream = 0;
        StartOfFile = true;
        jpeg_source_mgr::operator=(src);
    }
};

// A jpeglib destination manager writing to a GFile.
struct GJPEGRwDest : public GNewOverrideBase, public jpeg_destination_mgr
{
    GPtr<GFile> pOutStream;
    UByte Buffer[JPEG_BufferSize];

    GJPEGRwDest(GFile *pout) throw(); // 0x0090AE50
};

void error_exit(j_common_ptr cinfo);

int JpegReadHeader(j_decompress_ptr cinfo, GJPEGErrorMgr *jerr, int require_image);

void setup_rw_source(j_decompress_ptr cinfo, GFile *pin);

void setup_rw_dest(j_compress_ptr cinfo, GFile *pout);

// FUNCTION: 0x0090A570
void init_source(j_decompress_ptr cinfo)
{
    static_cast<GJPEGRwSource *>(cinfo->src)->StartOfFile = true;
}

// FUNCTION: 0x0090A580
void init_destination(j_compress_ptr cinfo)
{
    GJPEGRwDest *pdest = static_cast<GJPEGRwDest *>(cinfo->dest);
    pdest->next_output_byte = pdest->Buffer;
    pdest->free_in_buffer = JPEG_BufferSize;
}

// FUNCTION: 0x0090A5A0
int JpegCreateDecompress(j_decompress_ptr cinfo, GJPEGErrorMgr *jerr)
{
    if (setjmp(*jerr->pjmp_buf))
    {
        jpeg_destroy_decompress(cinfo);
        return 0;
    }
    jpeg_create_decompress(cinfo);
    return 1;
}

// FUNCTION: 0x0090A5F0
int JpegReadHeader(j_decompress_ptr cinfo, GJPEGErrorMgr *jerr, int require_image)
{
    if (setjmp(*jerr->pjmp_buf))
    {
        jpeg_destroy_decompress(cinfo);
        return 0;
    }
    jpeg_read_header(cinfo, require_image);
    return 1;
}

// Called when jpeglib has a fatal error: keeps the message and returns to the setjmp point.
// FUNCTION: 0x0090A640
void error_exit(j_common_ptr cinfo)
{
    GJPEGErrorMgr *myerr = static_cast<GJPEGErrorMgr *>(cinfo->err);
    char buffer[JMSG_LENGTH_MAX];
    myerr->format_message(cinfo, buffer);
    strcpy_s(myerr->errorMessage, sizeof(myerr->errorMessage), buffer);
    longjmp(*myerr->pjmp_buf, 1);
}

// FUNCTION: 0x0090A6A0
static jpeg_error_mgr *setup_jpeg_err(GJPEGErrorMgr *jerr)
{
    jpeg_error_mgr *err = jpeg_std_error(jerr);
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
boolean fill_input_buffer(j_decompress_ptr cinfo)
{
    GJPEGRwSource *psrc = static_cast<GJPEGRwSource *>(cinfo->src);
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
    psrc->next_input_byte = buffer;
    psrc->bytes_in_buffer = bytesRead;
    psrc->StartOfFile = 0;
    return true;
}

// FUNCTION: 0x0090A7D0
void skip_input_data(j_decompress_ptr cinfo, long num_bytes)
{
    GJPEGRwSource *psrc = static_cast<GJPEGRwSource *>(cinfo->src);

    if (num_bytes > 0)
    {
        while (num_bytes > (long)psrc->bytes_in_buffer)
        {
            num_bytes -= (long)psrc->bytes_in_buffer;
            fill_input_buffer(cinfo);
        }
        psrc->next_input_byte += (size_t)num_bytes;
        psrc->bytes_in_buffer -= (size_t)num_bytes;
    }
}

// Writes the whole buffer to the stream.
// FUNCTION: 0x0090A810
boolean empty_output_buffer(j_compress_ptr cinfo)
{
    GJPEGRwDest *pdest = static_cast<GJPEGRwDest *>(cinfo->dest);
    if (pdest->pOutStream->Write(pdest->Buffer, JPEG_BufferSize) != JPEG_BufferSize)
        return false;
    pdest->next_output_byte = pdest->Buffer;
    pdest->free_in_buffer = JPEG_BufferSize;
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
static void term_source(j_decompress_ptr)
{
}

// FUNCTION: 0x0090AB50
GJPEGInput *GJPEGSystem_jpeglib::CreateSwfJpeg2HeaderOnly(const UByte *pbuffer, UPInt bufSize)
{
    return new GJPEGInputImpl_jpeglib(0, pbuffer, bufSize);
}

// FUNCTION: 0x0090AB80
GJPEGRwSource::GJPEGRwSource(GFile *pin) throw()
{
    pInStream = pin;
    StartOfFile = true;
    init_source = ::init_source;
    fill_input_buffer = ::fill_input_buffer;
    skip_input_data = ::skip_input_data;
    resync_to_restart = jpeg_resync_to_restart;
    term_source = ::term_source;
    bytes_in_buffer = 0;
    next_input_byte = 0;
}

// FUNCTION: 0x0090ABF0
void setup_rw_source(j_decompress_ptr cinfo, GFile *pin)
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

// FUNCTION: 0x0090AD00
GJPEGInput *GJPEGSystem_jpeglib::CreateInput(GFile *file)
{
    if (file && file->IsValid())
    {
        return new GJPEGInputImpl_jpeglib(file);
    }
    return 0;
}

// FUNCTION: 0x0090AD40
GJPEGInput *GJPEGSystem_jpeglib::CreateSwfJpeg2HeaderOnly(GFile *file)
{
    if (file && file->IsValid())
    {
        return new GJPEGInputImpl_jpeglib(0, file);
    }
    return 0;
}

// Writes what is left and frees the destination manager.
// FUNCTION: 0x0090AD80
void term_destination(j_compress_ptr cinfo)
{
    GJPEGRwDest *pdest = static_cast<GJPEGRwDest *>(cinfo->dest);
    SPInt datacount = JPEG_BufferSize - pdest->free_in_buffer;
    if (datacount > 0)
    {
        if (pdest->pOutStream->Write(pdest->Buffer, SInt(datacount)) != datacount)
            return;
    }
    delete pdest;
    cinfo->dest = 0;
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
    init_destination = ::init_destination;
    empty_output_buffer = ::empty_output_buffer;
    term_destination = ::term_destination;
    next_output_byte = Buffer;
    free_in_buffer = JPEG_BufferSize;
}

// FUNCTION: 0x0090AEB0
void setup_rw_dest(j_compress_ptr cinfo, GFile *pout)
{
    cinfo->dest = new GJPEGRwDest(pout);
}

// FUNCTION: 0x0090AEE0
GJPEGOutputImpl_jpeglib::GJPEGOutputImpl_jpeglib(GFile *pout, int width, int height, int quality) throw()
{
    CInfo.err = jpeg_std_error(&JErr);
    jpeg_create_compress(&CInfo);
    setup_rw_dest(&CInfo, pout);
    CInfo.image_width = width;
    CInfo.image_height = height;
    CInfo.input_components = 3;
    CInfo.in_color_space = JCS_RGB;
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
    jpeg_write_coefficients(&CInfo, (jvirt_barray_ptr *)prawData);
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
    jpeg_copy_critical_parameters(static_cast<j_decompress_ptr>(pSrcDecompressInfo), &CInfo);
}

// FUNCTION: 0x0090AFC0 GJPEGOutputImpl_jpeglib::`scalar deleting destructor'

// A compressor for raw (coefficient) output: no image parameters.
// FUNCTION: 0x0090B000
GJPEGOutputImpl_jpeglib::GJPEGOutputImpl_jpeglib(GFile *pout) throw()
{
    CInfo.err = jpeg_std_error(&JErr);
    jpeg_create_compress(&CInfo);
    setup_rw_dest(&CInfo, pout);
}

// FUNCTION: 0x0090B040
GJPEGOutput *GJPEGSystem_jpeglib::CreateOutput(GFile *file, int width, int height, int quality)
{
    if (file && file->IsWritable())
    {
        return new GJPEGOutputImpl_jpeglib(file, width, height, quality);
    }
    return 0;
}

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
