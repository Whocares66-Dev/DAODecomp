#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)
#include "GASObjectInterface.h" // verified class header (tools/adopt.py)

class GFxTextFormat
{
  public:
    ~GFxTextFormat() throw();
    char pad[0x2c];
};
struct State
{
    char pad[12];
};
void __fastcall FUN_00980BF0(State *);
struct Holder
{
    int unk0;
    void FUN_00924F90();
};
void __fastcall FUN_00926390(void *);
class GFxTextParagraphFormat : public GRefCountBaseImpl
{
  public:
    void Release();
    virtual ~GFxTextParagraphFormat() throw()
    {
        Release();
    }
};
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
    Holder unk18;
    State unk1C;
    void *unk28;
    char pad2C[4];
    virtual ~GASObject() throw()
    {
        void *p = unk28;
        if (p)
        {
            FUN_00926390(p);
            GMemory::Free(p);
        }
        FUN_00980BF0(&unk1C);
        unk18.FUN_00924F90();
    }
    void FUN_009A2C50();
};
// Destroys the contained text formats and releases the object resources.
// FUNCTION: 0x009A2C50
void GASObject::FUN_009A2C50()
{
    ((GFxTextParagraphFormat *)((char *)this + 0x5c))->GFxTextParagraphFormat::~GFxTextParagraphFormat();
    ((GFxTextFormat *)((char *)this + 0x30))->GFxTextFormat::~GFxTextFormat();
    this->GASObject::~GASObject();
}
