#include <intrin.h>
#include "GASObjectInterface.h" // verified class header (tools/adopt.py)
#pragma intrinsic(_ReadWriteBarrier)
template <class T> class GRefCountBase
{
  public:
    virtual ~GRefCountBase() throw();
    int pad[3];
};

class GASObject : public GRefCountBase<GASObject>, public GASObjectInterface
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
    int pad2[6];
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
class GMatrix2D
{
  public:
    float data[6];
    void SetIdentity();
};
class GASMatrixObject : public GASObject
{
  public:
    GASMatrixObject(Input *) throw();
    void FUN_009C4DF0(Input *, GMatrix2D *);
};
// Initializes a matrix object from its input context and an identity matrix.
// FUNCTION: 0x009C60B0
GASMatrixObject::GASMatrixObject(Input *volatile input) throw() : GASObject(0)
{
    Input *original = input;
    Source *value = original->unk78;

    Source **source = &original->unk78;
    value->FUN_00939640((Ref **)&input, 0xd);
    ((GASObject *)((char *)this + 16))->GASObject::vfunction16(source, input);
    Ref *ref = (Ref *)input;
    if (ref)
        ref->unk8->unk4(ref, 0);
    GMatrix2D matrix;
    matrix.SetIdentity();
    FUN_009C4DF0(original, &matrix);
}
