#include "GASObjectInterface.h" // verified class header (tools/adopt.py)
template <class T> class GRefCountBase
{
  public:
    virtual ~GRefCountBase() throw();
    int pad[3];
};
class GASObject : public GRefCountBase<GASObject>, public GASObjectInterface
{
  public:
    int pad2[7];
    GASObject(int) throw();
    void vfunction16(void *, void *);
};
struct Ref;
struct RefTarget
{
    void *unk0;
    void(__fastcall *unk4)(Ref *, int);
};
struct Ref
{
    int unk0, unk4;
    RefTarget *unk8;
};
struct Source
{
    void FUN_00939640(Ref **, int);
};
struct Input
{
    int pad0[30];
    Source *unk78;
};
class GASRectangleObject : public GASObject
{
  public:
    GASRectangleObject(Input *) throw();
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
    virtual void vf15();
    virtual bool vf13(GASEnvironment *, char *, GASValue *);
    void FUN_009A6040(void *, const void *);
};
extern int DAT_00C1A410;
// Initializes a rectangle object from the input's associated state.
// FUNCTION: 0x009A7A00
GASRectangleObject::GASRectangleObject(Input *input) throw() : GASObject(0)
{
    Source **source = &input->unk78;
    (*source)->FUN_00939640((Ref **)&input, 0xf);
    ((GASObject *)((char *)this + 16))->GASObject::vfunction16(source, input);
    Ref *ref = (Ref *)input;
    if (ref)
        ref->unk8->unk4(ref, 0);
    FUN_009A6040(source, &DAT_00C1A410);
}
