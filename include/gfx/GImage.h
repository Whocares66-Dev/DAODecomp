#ifndef INC_GIMAGE_H
#define INC_GIMAGE_H

#include "GTypes.h"
#include "GRefCount.h"
#include "GTLTypes.h"
#include "GColor.h"

class GImageBase;
class GImage;

// The game's array of colours: its destructor is inline and calls the
// out-of-line Clear (0x009738F0): size to 0, then free unless the policy bits
// keep the buffer.
namespace GTL
{
template <> void garray_base<GColor, garray<GColor> >::Clear();
template <> inline garray_base<GColor, garray<GColor> >::~garray_base()
{
    Clear();
}
} // namespace GTL

class GFile;
class GJPEGInput;

class GImageBase
{

  public:
    enum ImageFormat
    {
        Image_None = 0,
        Image_ARGB_8888 = 1,
        Image_RGB_888 = 2,

        Image_L_8 = 8,
        Image_A_8 = 9,
        Image_DXT1 = 10,
        Image_DXT3 = 11,
        Image_DXT5 = 12,

        Image_P_8 = 100
    };

    ImageFormat Format;
    UInt32 Width, Height;
    UInt32 Pitch;

    UByte *pData;
    UInt DataSize;

    UInt MipMapCount;

    GTL::garray<GColor> ColorMap;

    UByte *GetScanline(UInt yArg)
    {
        GASSERT(Pitch * yArg < DataSize);
        return pData + Pitch * yArg;
    }
    const UByte *GetScanline(UInt yArg) const
    {
        GASSERT(Pitch * yArg < DataSize);
        return pData + Pitch * yArg;
    }

    static UInt GSTDCALL GetBytesPerPixel(ImageFormat fmt);
    UInt GetBytesPerPixel() const
    {
        return GetBytesPerPixel(Format);
    }

    static UInt GSTDCALL GetPitch(ImageFormat fmt, UInt width);
    UInt GetPitch() const
    {
        return Pitch;
    }

    GImageBase()
    {
    }
    GImageBase(ImageFormat formatArg, UInt32 widthArg, UInt32 heightArg, UInt32 itchArg)
    {
        Format = formatArg;
        Width = widthArg;
        Height = heightArg;
        Pitch = itchArg;
        MipMapCount = 1;
        pData = 0;
        DataSize = 0;
    }
    GImageBase(const GImageBase &src);

    void ClearImageBase()
    {
        Format = Image_None;
        Width = Height = Pitch = 0;
        pData = 0;
        DataSize = 0;
        MipMapCount = 1;
        ColorMap.clear();
    }

    void SetPixelAlpha(SInt x, SInt y, UByte alpha);
    void SetPixelLum(SInt x, SInt y, UByte lum);
    void SetPixelRGBA(SInt x, SInt y, UInt32 color);
    void SetPixelRGBA(SInt xArg, SInt yArg, UByte rArg, UByte gArg, UByte bArg, UByte aArg)
    {
        SetPixelRGBA(xArg, yArg,
                     ((UInt32)rArg) | (((UInt32)gArg) << 8) | (((UInt32)bArg) << 16) | (((UInt32)aArg) << 24));
    }

    UPInt ComputeHash() const;

    inline bool IsDataCompressed() const
    {
        return Format >= Image_DXT1 && Format <= Image_DXT5;
    }

    UByte *GetMipLevelData(UInt level, UInt *pwidth, UInt *pheight, UInt *ppitch = 0); // 0x00419A00
    static UInt GSTDCALL GetMipMapLevelSize(ImageFormat format, UInt w, UInt h);
};

class GImage : public GRefCountBase<GImage>, public GImageBase
{
  public:
    GEXPORT GImage();
    GEXPORT GImage(ImageFormat format, UInt32 width, UInt32 height);
    GEXPORT GImage(const GImageBase &src);
    GEXPORT GImage(const GImage &src);
    GEXPORT ~GImage();

    bool IsEmpty() const
    {
        GASSERT(pData != 0 || DataSize == 0);
        return pData == 0;
    }

    void Clear();

    bool operator==(const GImage &src) const;

    static GImage *GSTDCALL Create(ImageFormat format, UInt32 width, UInt32 height);

    static GImage *GSTDCALL ReadJpeg(const char *pfilename);
    static GImage *GSTDCALL ReadJpeg(GFile *in);

    static GImage *GSTDCALL ReadSwfJpeg2(GFile *pin);

    static GImage *GSTDCALL ReadSwfJpeg2WithTables(GJPEGInput *ploader);

    static GImage *GSTDCALL ReadSwfJpeg3(GFile *pin);

    bool WriteJpeg(GFile *pout, int quality);

    static GImage *GSTDCALL ReadTga(GFile *in, ImageFormat destFormat = Image_None);

    bool WriteTga(GFile *pout);

    static GImage *GSTDCALL ReadDDS(GFile *in);

    static GImage *GSTDCALL ReadDDSFromMemory(const UByte *ddsData, UPInt dataSize);

    static GImage *GSTDCALL ReadPng(const char *pfilename);
    static GImage *GSTDCALL ReadPng(GFile *in);

    GImage *ConvertImage(ImageFormat destFormat);
};

#endif
