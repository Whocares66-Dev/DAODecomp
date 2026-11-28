#pragma once
#include "gfx/GRefCount.h"
#include "GFxFont.h"
template <class T, int N> class GPodBVector
{
  public:
    int data[5];
    ~GPodBVector() throw();
};
template <class T> class GFxCompactedFont
{
  public:
    GRefCountBaseImpl base;
    int pad10;
    unsigned int glyphCount;
    int pad18[5];
    void *unk2C;
    int pad30;
    unsigned int field_0x6c;
    int pad38[3];
    int flag7C;
    float FUN_0095ECE0(int);
    double FUN_0095ED40(unsigned, unsigned);
    void FUN_00960960(unsigned, Rect *);
    ~GFxCompactedFont() throw()
    {
        if (unk2C)
            GMemory::Free(unk2C);
    }
};
class GFxFontDataCompactedSwf : public GFxFont
{
  public:
    virtual ~GFxFontDataCompactedSwf() throw();
    virtual GFxFont *GetTechnique();
    virtual void vf08(void *);
    virtual int vf0C(unsigned short);
    virtual void vf10();
    virtual void vf14();
    virtual GRefCountedObject *Get(unsigned, unsigned);
    virtual void vf1C();
    virtual float vfunction9(unsigned int index);
    virtual float vfunction10(unsigned a, unsigned b);
    virtual float vfunction11(unsigned index);
    virtual float vfunction12(unsigned index);
    virtual Rect *vf30(unsigned, Rect *);
    virtual int GetColumnCount();
    virtual const char *vf38() const;
    virtual bool vf3C();
    virtual void *GetCharRanges(void *);
    float FUN_009606C0(unsigned index);
    float FUN_00960770(unsigned index);
    GPtr<GRefCountBaseImpl> unk20;
    GPodBVector<unsigned char, 12> unk24;
    GFxCompactedFont<GPodBVector<unsigned char, 12> > unk38;
};
#define decoder unk38
#define GFxFont_data unk38

#define unk4C unk38.glyphCount
#define unk6C unk38.field_0x6c
#define unk7C unk38.flag7C
