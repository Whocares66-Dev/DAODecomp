// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#define _interlockedbittestandset win_interlockedbittestandset
#define _interlockedbittestandreset win_interlockedbittestandreset
#include <GRenderer/EventHandler.h>
#undef _interlockedbittestandset
#undef _interlockedbittestandreset
#include <intrin.h>
#include <math.h>

#pragma intrinsic(_ReadWriteBarrier)

class GFxGlyphRasterCache
{
  public:
    class TextureEventHandler
    {
      public:
        TextureEventHandler() throw();
    };
};

struct ScaleformSettings00947160
{
    unsigned storage[0x50 / sizeof(unsigned)];
};

ScaleformSettings00947160 *__fastcall FUN_00947160(ScaleformSettings00947160 *) throw();
extern unsigned DAT_00C1965C[];

class GFxFontResource
{
  public:
    class DisposeHandler
    {
      public:
        virtual ~DisposeHandler() throw()
        {
        }
        virtual void vf04();
    };
};

class GFxFontCacheManagerImpl
{
  public:
    class FontDisposeHandler : public GFxFontResource::DisposeHandler
    {
      public:
        virtual ~FontDisposeHandler() throw()
        {
        }
        GFxFontCacheManagerImpl *owner;
    };

    class RenEventHandler : public GRenderer::EventHandler
    {
      public:
        virtual ~RenEventHandler() throw()
        {
        }
        GFxFontCacheManagerImpl *owner;
    };

    int unk00;
    FontDisposeHandler disposeHandler;
    RenEventHandler renHandler;
    volatile unsigned char unk14, unk15, unk16;
    volatile int unk18, unk1C;
    int unk20, unk24, unk28, unk2C;
    void *unk30[2];
    unsigned char pad38[0x7e8 - 0x38];
    unsigned char lookup[256];
    volatile int unk8E8, unk8EC, unk8F0, unk8F4, unk8F8;
    void *unk8FC[2];
    volatile int unk904;
    volatile float unk908, unk90C;
    int unk910, unk914, unk918;
    float unk91C;
    int unk920, unk924, unk928, unk92C, unk930;
    bool unk934;
    ScaleformSettings00947160 settings[2];
    int unk9D8;
    float unk9DC, unk9E0;
    float matrix[6];
    unsigned lockStorage[sizeof(GLock) / sizeof(unsigned)];

    GFxFontCacheManagerImpl();
};

// Initializes the font cache handlers, default settings, skew matrix, and size
// lookup table.
// FUNCTION: 0x00973FC0
GFxFontCacheManagerImpl::GFxFontCacheManagerImpl() : unk00(0)
{
    unk14 = 0;
    unk15 = 1;
    unk16 = 1;
    unk18 = 1;
    unk1C = 1;
    void **list = unk30;
    unk20 = 0;
    unk24 = 0;
    _ReadWriteBarrier();
    unk28 = 127;
    unk2C = 0;
    list[1] = list[0] = list;
    reinterpret_cast<GFxGlyphRasterCache::TextureEventHandler *>(pad38)
        ->GFxGlyphRasterCache::TextureEventHandler::TextureEventHandler();

    unk8E8 = 0;
    unk8EC = 0;
    unk8F0 = 0;
    unk8F4 = 127;
    unk8F8 = 0;
    void **list2 = unk8FC;
    list2[0] = list2;
    list2[1] = list2;
    unk904 = 0;
    unk908 = 1.0f;
    unk90C = 1.0f;
    _ReadWriteBarrier();
    unk910 = 3;
    _ReadWriteBarrier();
    unk91C = 4.0f;
    unk914 = 2;
    unk918 = 2;
    _ReadWriteBarrier();

    unk920 = 0;
    unk924 = 0;
    unk928 = 0;
    unk92C = 0;
    unk930 = 64;
    unk934 = false;
    FUN_00947160(&settings[0]);
    FUN_00947160(&settings[1]);

    unk9DC = 0.3f;
    unk9E0 = 0.055f;
    unk9D8 = 512;
    reinterpret_cast<GMatrix2D *>(matrix)->SetIdentity();
    reinterpret_cast<GLock *>(lockStorage)->GLock::GLock(0);

    float tmp[6];
    tmp[0] = 1.0f;
    tmp[1] = tanf(-unk9DC);
    tmp[2] = 0.0f;
    tmp[3] = tanf(0.0f);
    tmp[4] = 1.0f;
    tmp[5] = 0.0f;

    float *dest = matrix;
    float *source = tmp;
    dest[0] = source[0];
    dest[1] = source[1];
    dest[2] = source[2];
    double shear = static_cast<volatile float *>(source)[3];
    _ReadWriteBarrier();
    dest[3] = static_cast<float>(shear);
    dest[4] = source[4];
    dest[5] = source[5];

    disposeHandler.owner = this;
    renHandler.owner = this;
    unsigned n = 0;
    unsigned i = 0;
    do
    {
        if (i > DAT_00C1965C[n])
            ++n;
        lookup[i] = static_cast<unsigned char>(n);
        ++i;
    } while (i < 256);
}
