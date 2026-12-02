#ifndef INC_GASCOLORCTORFUNCTION_H
#define INC_GASCOLORCTORFUNCTION_H

#include "GFxAction.h"
#include "GFxObjectProto.h"
#include "GFxColor.h"

// GASColorCtorFunction: RTTI bases GASCFunctionObject -> GASFunctionObject ->
// GASObject (+ the GASObjectInterface-side vftable at +0x10). Size 0x34: the
// object is allocated (push 0x34) next to its constructor's vftable stores (the
// base constructor 0x00981920 runs first; the stores are vftable 0x00B5224C at
// +0x00 and the +0x10 one). The 14-slot vftable 0x00B5224C equals
// GASCFunctionObject's except slot 12, CreateNewObject (0x009BAB30), a
// class-specific slot (this class has no own members).
class GASColorCtorFunction : public GASCFunctionObject
{
  public:
    static GASFunctionRef Register(GASGlobalContext *gc); // 0x009BABA0
    GASColorCtorFunction(GASStringContext *) : GASCFunctionObject(GASColorProto::GlobalCtor)
    {
    }
    virtual GASObject *CreateNewObject(GASEnvironment *penv) const; // slot 12, 0x009BAB30
};

typedef char GASColorCtorFunction_size_check[sizeof(GASColorCtorFunction) == 0x34 ? 1 : -1];

#endif
