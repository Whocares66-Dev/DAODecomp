#pragma once
#include "GRefCountBase.h"
#include "dao_vc8_intrin.h"
#pragma intrinsic(_ReadWriteBarrier)
struct Ops
{
    void(__thiscall *AddRef)(void *);
    void(__fastcall *Release)(void *, int);
};
struct Ref
{
    int unk0, unk4;
    Ops *unk8;
};
template <class T> struct RefPtr
{
    T *p;
    ~RefPtr() throw()
    {
        if (p)
            ((Ref *)p)->unk8->Release(p, 0);
    }
    operator T *() const
    {
        return p;
    }
    T *operator=(T *q)
    {
        return p = q;
    }
};
struct TContainer
{
    void *p;
    int pad[2];
    void FUN_0098C1B0(int);
    ~TContainer() throw()
    {
        FUN_0098C1B0(0);
        if (p)
            GMemory::Free(p);
    }
};
struct Holder
{
    void *ptr;
    Holder() throw() : ptr(0)
    {
    }
    void Release();
};
int **__fastcall FUN_0090F280(int **);
class GFxTextParagraphFormat : public GRefCountBase<GFxTextParagraphFormat>
{
  public:
    int unk10;
    short unk14, unk16, unk18, unk1A, unk1C;
    Holder unk20;
    int unk24;
    char unk28;
    short unk2A;
    GFxTextParagraphFormat() throw()
        : unk10(0), unk14(0), unk16(0), unk18(0), unk1A(0), unk1C(0), unk24(0), unk28(0), unk2A(0)
    {
    }
    virtual ~GFxTextParagraphFormat() throw()
    {
        ((Holder *)this)->Release();
    }
};
class GFxTextFormat : public GRefCountBase<GFxTextFormat>
{
  public:
    struct Ptr
    {
        int *p;
        Ptr() throw()
        {
            FUN_0090F280(&p);
        }
    };
    Ptr unk10;
    Ptr unk14;
    int unk18, unk1C, unk20;
    short unk24, unk26;
    char unk28;
    short unk2A;
    GFxTextFormat() throw() : unk18(0), unk1C(0), unk20(0xff000000), unk24(0), unk26(0), unk28(0), unk2A(0)
    {
        SetRefCountMode(1);
    }
    virtual ~GFxTextFormat() throw();
};
GFxTextParagraphFormat *__fastcall FUN_0098B850(void *, void *, GFxTextParagraphFormat *volatile);
GFxTextFormat *__fastcall FUN_0098B7D0(void *, void *, GFxTextFormat *volatile);
class GFxStyledText : public GRefCountBase<GFxStyledText>
{
  public:
    RefPtr<Ref> unk10;
    TContainer b;
    RefPtr<GFxTextParagraphFormat> unk20;
    RefPtr<GFxTextFormat> unk24;
    char unk28;
    void FUN_0098C2B0();
    virtual ~GFxStyledText() throw();
    virtual void vf04(int, int, int);
    virtual void vf08(int, int, int);
    virtual void vf0C(int, int);
    virtual void vf10(int, int, int);
    virtual int Start(void *, void *);
    virtual void vf18();
    GFxStyledText(Ref *) throw();
};
