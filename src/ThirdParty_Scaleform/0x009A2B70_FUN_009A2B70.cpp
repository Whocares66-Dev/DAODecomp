extern "C" void _ReadWriteBarrier(void);
#include "GASObjectInterface.h" // verified class header (tools/adopt.py)
#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)
#pragma intrinsic(_ReadWriteBarrier)
class GASObject : public GRefCountBaseImpl, public GASObjectInterface
{
  public:
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual bool vf13(GASEnvironment *, char *, GASValue *);
    virtual void vf15();
    GASObject(int) throw();
    void FUN_00920440(GASEnvironment *, GASObject *);
    int pad18[6];
};
int **__fastcall FUN_0090F280(int **);
class GFxTextFormat : public GRefCountBaseImpl
{
  public:
    virtual ~GFxTextFormat() throw();
    int *unk10;
    int *unk14;
    volatile int unk18, unk1C;
    unsigned unk20;
    short unk24, unk26;
    char unk28, pad29;
    short unk2A;
    __forceinline GFxTextFormat() throw()
    {
        FUN_0090F280(&unk10);
        FUN_0090F280(&unk14);
        unk18 = 0;
        unk1C = 0;
        _ReadWriteBarrier();
        unk20 = 0xff000000;
        unk24 = 0;
        unk26 = 0;
        unk28 = 0;
        unk2A = 0;
        SetRefCountMode(1);
    }
};
class GFxTextParagraphFormat : public GRefCountBaseImpl
{
  public:
    virtual ~GFxTextParagraphFormat() throw();
    int unk10;
    short unk14, unk16, unk18, unk1A, unk1C, pad1E;
    int unk20, unk24;
    char unk28, pad29;
    short unk2A;
    __forceinline GFxTextParagraphFormat() throw()
    {
        unk10 = 0;
        unk14 = 0;
        unk16 = 0;
        unk18 = 0;
        unk1A = 0;
        unk1C = 0;
        unk20 = 0;
        unk24 = 0;
        unk28 = 0;
        unk2A = 0;
    }
};
class GASTextFormatObject : public GASObject
{
  public:
    virtual ~GASTextFormatObject() throw();
    GFxTextFormat format;
    GFxTextParagraphFormat paragraph;
    GASTextFormatObject(GASEnvironment *, GASObject *) throw();
};
// Initializes the text and paragraph formats and associates the object with its
// environment.
// FUNCTION: 0x009A2B70
GASTextFormatObject::GASTextFormatObject(GASEnvironment *env, GASObject *obj) throw() : GASObject(0)
{
    ((GASObject *)((char *)this + 0x10))->FUN_00920440(env, obj);
}
