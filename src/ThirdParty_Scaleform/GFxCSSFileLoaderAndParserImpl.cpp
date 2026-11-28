#include "gfx/GRefCount.h"
#include "GFxCSSFileLoaderAndParserImpl.h"

// From src/ThirdParty_Scaleform/0x009AC5E0_FUN_009AC5E0.cpp
// FUNCTION: 0x009AC5E0
GFxCSSFileLoaderAndParserImpl::GFxCSSFileLoaderAndParserImpl() throw()
{
}

// From src/ThirdParty_Scaleform/0x009AC610_FUN_009AC610.cpp
// FUNCTION: 0x009AC610
GFxCSSFileLoaderAndParserImpl::~GFxCSSFileLoaderAndParserImpl() throw()
{
    if (unk14)
        GMemory::Free(unk14);
}

// From src/ThirdParty_Scaleform/0x009AC640_FUN_009AC640.cpp
// FUNCTION: 0x009AC640
void GFxCSSFileLoaderAndParserImpl::FUN_009AC640(void *name, Loader *loader)
{
    File *file = loader->vf4(name);
    if (file)
    {
        if (file->vf8())
        {
            unk18 = file->vf18();
            if (unk18)
            {
                unk14 = (unsigned short *)GMemory::Alloc(unk18);
                file->vf28(unk14, unk18);
            }
        }
        file->unk8->release(file, 0);
    }
}

// From src/ThirdParty_Scaleform/0x009ADFE0_FUN_009ADFE0.cpp
// FUNCTION: 0x009ADFE0
void GFxCSSFileLoaderAndParserImpl::FUN_009ADFE0(Context *ctx, GASStyleSheetObject *obj)
{
    unsigned short *data = unk14;
    if (!data)
    {
        obj->FUN_009ADF20(ctx, false);
        return;
    }
    int n = unk18;
    void *p = (void *)unk14;
    unsigned short *native = unk14;
    if (*native == 0xfeff)
    {
        unsigned short *wide = ++native;
        p = wide;
        n = n / 2 - 1;
        unk10 = 1;
        for (int i = 0; i < n; ++i)
            native[i] = native[i];
    }
    else if (*native == 0xfffe)
    {
        unsigned short *wide = ++data;
        n = n / 2 - 1;
        p = wide;
        unk10 = 1;
        for (int i = 0; i < n; ++i)
            data[i] = (data[i] << 8) | (data[i] >> 8);
    }
    else if (n > 2 && ((unsigned char *)data)[0] == 0xef && ((unsigned char *)data)[1] == 0xbb &&
             ((unsigned char *)data)[2] == 0xbf)
    {
        p = (char *)p + 3;
        n -= 3;
    }
    bool ok;
    switch (unk10)
    {
    case 1:
        ok = obj->styles.FUN_009AC060(p, n);
        break;
    default:
        ok = obj->styles.FUN_009AC050(p, n);
    }
    GMemory::Free(unk14);
    unk14 = 0;
    obj->FUN_009ADF20(ctx, ok);
}
