#include "GASEnvironment.h"
#include <new>

// This header carries a separate, minimal environment declaration.
namespace object_interface_header
{
#include "GASObjectInterface.h"
}
using object_interface_header::GASValue;

// The verified interface has no declaration for this additional helper.
class GASObjectInterface_00931810 : public object_interface_header::GASObjectInterface
{
  public:
    GASValue *FUN_00931810(GASValue *, GASEnvironment *);
};

#include "gfx/GFxShapeWithStyles.h"
#include "gfx/GRefCount.h"
#include "GFxResource.h" // verified class header (tools/adopt.py)

class RefCountedObject;
void __fastcall FUN_00948990(RefCountedObject *);
class ArrayA
{
  public:
    void *p;
    int a, b;
    void FUN_009478A0(int);
    ~ArrayA() throw()
    {
        FUN_009478A0(0);
        if (p)
            GMemory::Free(p);
    }
};
class ArrayB
{
  public:
    void *p;
    int a, b;
    void FUN_00947970(int);
    ~ArrayB() throw()
    {
        FUN_00947970(0);
        if (p)
            GMemory::Free(p);
    }
};
class ArrayC
{
  public:
    void *p;
    int a, b;
    void FUN_0095D220(int);
    ~ArrayC() throw()
    {
        FUN_0095D220(0);
        if (p)
            GMemory::Free(p);
    }
};
class Object
{
  public:
    virtual ~Object()
    {
    }
};
class GFxMorphCharacterDef : public GFxResource
{
  public:
    char resourcePadding[4];
    GFxShapeWithStyles shape;
    RefCountedObject *p98, *p9c;
    ArrayA a0, ac;
    ArrayB b8, c4;
    ArrayC d0;
    int dc;
    Object *e0;
    virtual ~GFxMorphCharacterDef() throw();
    virtual UInt GetResourceTypeCode() const;
};
// Releases the morph definition's resources and arrays.
// From src/ThirdParty_Scaleform/0x0095DC80_FUN_0095DC80.cpp
// FUNCTION: 0x0095DC80
GFxMorphCharacterDef::~GFxMorphCharacterDef() throw()
{
    FUN_00948990(p9c);
    FUN_00948990(p98);
    if (e0)
        delete e0;
}
