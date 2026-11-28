#include "GRefCountBaseImpl.h"    // verified class header (tools/adopt.py)
#include "GFxResource.h"          // verified class header (tools/adopt.py)
#include "GFxLogBase.h"           // verified class header (tools/adopt.py)
#include "CInstancePhysicsNode.h" // verified class header (tools/adopt.py)
#include "GASObjectInterface.h"   // verified class header (tools/adopt.py)

struct FUN_0097B320_t
{
    int refs;
    void ReleasePair();
};

class GFxCharacter : public GRefCountBaseImpl, public GFxLogBase<GFxCharacter>
{
  public:
    char pad14[0x58];
    virtual ~GFxCharacter() throw();
};
struct ResourcePtr
{
    GFxResource *p;
    ~ResourcePtr() throw()
    {
        if (p)
            p->Release();
    }
};
struct PhysicsPtr
{
    FUN_0097B320_t *p;
    ~PhysicsPtr() throw()
    {
        FUN_0097B320_t *q = p;
        if (q && --q->refs <= 0)
        {
            q->ReleasePair();
            GMemory::Free(q);
        }
    }
};
struct HashSet
{
    int unk0;
    void FUN_0097F2A0();
    ~HashSet() throw()
    {
        FUN_0097F2A0();
    }
};
class GFxASCharacter : public GFxCharacter, public GASObjectInterface
{
  public:
    ResourcePtr resource;
    PhysicsPtr physics;
    int unk7c, unk80;
    void *unk84;
    HashSet unk88;
    virtual ~GFxASCharacter() throw();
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
// Clears character resources and destroys its base objects.
// FUNCTION: 0x0097F850
GFxASCharacter::~GFxASCharacter() throw()
{
    if (physics.p)
        ((CInstancePhysicsNode *)physics.p)->CInstancePhysicsNode::ClearPhysicsActor();
    if (unk84)
        GMemory::Free(unk84);
}
