#pragma once
#include "GRefCountBase.h"
#include "GASObjectInterface.h"

struct Loader;
struct Context;
struct GASStyleSheetObject;
class GFxASCSSFileLoader : public GRefCountBase<GFxASCSSFileLoader>
{
  public:
    virtual ~GFxASCSSFileLoader() throw()
    {
    }
    virtual void FUN_009AC640(void *, Loader *) = 0;
    virtual void FUN_009ADFE0(Context *, GASStyleSheetObject *) = 0;
    int unk10;
    unsigned short *unk14;
    int unk18;
    __forceinline GFxASCSSFileLoader() throw()
    {
        SetRefCountMode(1);
        unk10 = 0;
        unk14 = 0;
        unk18 = 0;
    }
};
struct File;
struct FileVtable2
{
    void *unk0;
    void(__fastcall *release)(File *, int);
};
struct File
{
    virtual void vf0();
    virtual void vf4();
    virtual bool vf8();
    virtual void vfC();
    virtual void vf10();
    virtual void vf14();
    virtual unsigned vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28(void *, unsigned);
    int unk4;
    FileVtable2 *unk8;
};
struct Loader
{
    virtual void vf0();
    virtual File *vf4(void *);
};
struct Context;
struct StyleSheetField
{
    bool FUN_009AC050(void *, int);
    bool FUN_009AC060(void *, int);
};

class GASObject : public GRefCountBase<GASObject>, public GASObjectInterface
{
  public:
    int unk18[6];
    void FUN_009ADF20(Context *, bool);
};
struct GASStyleSheetObject : GASObject
{
    StyleSheetField styles;
};
class GFxCSSFileLoaderAndParserImpl : public GFxASCSSFileLoader
{
  public:
    virtual ~GFxCSSFileLoaderAndParserImpl() throw();
    GFxCSSFileLoaderAndParserImpl() throw();
    virtual void FUN_009AC640(void *, Loader *);
    virtual void FUN_009ADFE0(Context *, GASStyleSheetObject *);
};
