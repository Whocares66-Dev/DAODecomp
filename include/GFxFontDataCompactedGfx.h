#pragma once
#include "gfx/GRefCount.h"
#include "GFxFont.h"
struct UnknownObject;
struct UnknownInterface
{
    void *unused;
    void(__fastcall *destroy)(UnknownObject *, int);
};
struct UnknownObject
{
    int pad[2];
    UnknownInterface *iface;
};
struct ObjectRef
{
    UnknownObject *ptr;
    ~ObjectRef() throw()
    {
        if (ptr)
            ptr->iface->destroy(ptr, 0);
    }
};
struct Buffer
{
    void *ptr;
    ~Buffer() throw()
    {
        if (ptr)
            GMemory::Free(ptr);
    }
};
struct FontBytes
{
    int pad[2];
    unsigned char *volatile bytes;
};
struct GFxFont_data : GRefCountBaseImpl
{
    FontBytes *unk40;
    int unk44;
    volatile unsigned unk48;
    int pad4c[4];
    Buffer unk2C;
    float FUN_0095EEF0(unsigned, unsigned);
    float FUN_009607E0(int);
    void FUN_00960B20(unsigned, Rect *);
};
class GFxFontDataCompactedGfx : public GFxFont
{
  public:
    virtual ~GFxFontDataCompactedGfx() throw();
    virtual GFxFont *GetTechnique();
    virtual void vf08(void *);
    virtual int vf0C(unsigned short);
    virtual void vf10();
    virtual void vf14();
    virtual GRefCountedObject *Get(unsigned, unsigned);
    virtual void vf1C();
    virtual float vfunction9(unsigned);
    virtual float vfunction10(unsigned, unsigned);
    virtual float vfunction11(unsigned);
    virtual float vfunction12(unsigned);
    virtual Rect *vf30(unsigned, Rect *);
    virtual int GetColumnCount();
    virtual const char *vf38() const;
    virtual bool vf3C();
    virtual void *GetCharRanges(void *);

    ObjectRef unk20;
    int pad24[2];
    Buffer unk2C;
    GFxFont_data data;
    int pad60;
    union {
        unsigned unk64;
        int field_0x64;
    };
    // +0x68, +0x6C, +0x70: read as floats by FUN_00961A10 0x00961A10 (copied to
    // unk10, unk14, unk18). The constructor 0x00961010 does not write them; the
    // allocation 0x00910AD5 pushes 0x74.
    float unk68;
    float unk6c;
    float unk70;
};

typedef char GFxFontDataCompactedGfx_size[sizeof(GFxFontDataCompactedGfx) == 0x74 ? 1 : -1];
