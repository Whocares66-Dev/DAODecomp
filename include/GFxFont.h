#pragma once
#include "GRefCountBase.h"

struct Rect;
class GRefCountedObject;

// The executable has 17 virtual slots and a 0x20-byte base layout.
class GFxFont : public GRefCountBase<GFxFont>
{
  public:
    GFxFont();
    __forceinline GFxFont(unsigned flags) : unk10(0), unk14(0), unk18(0), Flags(flags)
    {
        SetRefCountMode(1);
    }
    virtual ~GFxFont() throw()
    {
    }
    virtual GFxFont *GetTechnique() = 0;
    virtual void vf08(void *)
    {
    }
    virtual int vf0C(unsigned short) = 0;
    virtual void vf10() = 0;
    virtual void vf14() = 0;
    virtual GRefCountedObject *Get(unsigned, unsigned) = 0;
    virtual void vf1C() = 0;
    virtual float vfunction9(unsigned) = 0;
    virtual float vfunction10(unsigned, unsigned) = 0;
    virtual float vfunction11(unsigned) = 0;
    virtual float vfunction12(unsigned) = 0;
    virtual Rect *vf30(unsigned, Rect *) = 0;
    virtual int GetColumnCount();
    virtual const char *vf38() const = 0;
    virtual bool vf3C()
    {
        return true;
    }
    virtual void *GetCharRanges(void *value);
    void FUN_0090F2A0(const char *text);
    float unk10, unk14, unk18;
    unsigned Flags;
};
