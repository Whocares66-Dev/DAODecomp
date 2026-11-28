#include <intrin.h>
#include "GASObjectInterface.h" // verified class header (tools/adopt.py)
struct GFxLogConstants
{
    int value;
    GFxLogConstants(const GFxLogConstants &other) : value(other.value)
    {
    }
};
class __declspec(novtable) GRefCountBaseImpl
{
  public:
    void AddRef() throw();
    virtual ~GRefCountBaseImpl() throw()
    {
    }
    int pad[3];
};
template <class T> class __declspec(novtable) GFxLogBase
{
  public:
    virtual ~GFxLogBase() throw()
    {
    }
};
class __declspec(novtable) GFxCharacter : public GRefCountBaseImpl, public GFxLogBase<GFxCharacter>
{
  public:
    int unk14, unk18, unk1C;
    int pad20[19];
    GFxCharacter(int *, GFxLogConstants) throw();
    __forceinline GFxCharacter(const GFxLogConstants &, int *) throw();
};

class GFxASCharacter : public GFxCharacter, public GASObjectInterface
{
  public:
    GRefCountBaseImpl *unk74;
    int unk78, unk7C, unk80, unk84, unk88;
    unsigned short unk8C;
    unsigned char unk8E, unk8F;
    int unk90, unk94;
    GFxASCharacter(GRefCountBaseImpl *, int *, GFxLogConstants);
    virtual ~GFxASCharacter() throw()
    {
    }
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
};
static __forceinline void ConstructCharacter(GFxCharacter *target, int *parent,
                                             const GFxLogConstants &constants) throw()
{
    target->GFxCharacter::GFxCharacter(parent, constants);
}
__forceinline GFxCharacter::GFxCharacter(const GFxLogConstants &constants, int *parent) throw()
{
    ConstructCharacter(this, parent, constants);
}
// Initializes the character and its object interface.
// FUNCTION: 0x0097F7A0
GFxASCharacter::GFxASCharacter(GRefCountBaseImpl *p, int *q, GFxLogConstants flags)
    : GFxCharacter(flags, q), GASObjectInterface()
{
    if (p)
        p->AddRef();
    unk74 = p;
    unk78 = 0;
    unk80 = 0;
    unk84 = 0;
    unk88 = 0;
    _ReadWriteBarrier();
    unk8E = 0;
    unk8F = 0;
    unk90 = 0;
    unk94 = 0;
    unk7C = 0;
    unk1C = 0;
    unk8C = 0x5011;
}
