#ifndef INC_GASCOLORTRANSFORMCTORFUNCTION_H
#define INC_GASCOLORTRANSFORMCTORFUNCTION_H

#include "GFxAction.h"
#include "GFxObjectProto.h"
#include "GFxColorTransform.h"

// GASColorTransformCtorFunction: RTTI bases GASCFunctionObject ->
// GASFunctionObject -> GASObject (+ the GASObjectInterface-side vftable at
// +0x10). Size 0x34: the object is allocated (push 0x34) next to its
// constructor's vftable stores (the base constructor 0x00981920 runs first; the
// stores are vftable 0x00B543BC at +0x00 and the +0x10 one). The 14-slot
// vftable 0x00B543BC equals GASCFunctionObject's except slot 12,
// CreateNewObject (0x009C8FC0), a class-specific slot (this class has no own
// members).
class GASColorTransformCtorFunction : public GASCFunctionObject
{
  public:
    static GASFunctionRef Register(GASGlobalContext *gc); // 0x009C95B0
    GASColorTransformCtorFunction(GASStringContext *) : GASCFunctionObject(GASColorTransformProto::GlobalCtor)
    {
    }
    virtual GASObject *CreateNewObject(GASEnvironment *penv) const; // slot 12, 0x009C8FC0
};

typedef char GASColorTransformCtorFunction_size_check[sizeof(GASColorTransformCtorFunction) == 0x34 ? 1 : -1];

#endif
