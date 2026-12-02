#ifndef INC_GASTRANSFORMCTORFUNCTION_H
#define INC_GASTRANSFORMCTORFUNCTION_H

#include "GFxAction.h"
#include "GFxObjectProto.h"
#include "GFxTransform.h"

// GASTransformCtorFunction: RTTI bases GASCFunctionObject -> GASFunctionObject
// -> GASObject (+ the GASObjectInterface-side vftable at +0x10). Size 0x34: the
// object is allocated (push 0x34) next to its constructor's vftable stores (the
// base constructor 0x00981920 runs first; the stores are vftable 0x00B53BD4 at
// +0x00 and the +0x10 one). The 14-slot vftable 0x00B53BD4 equals
// GASCFunctionObject's except slot 12, CreateNewObject (0x009C4780), a
// class-specific slot (this class has no own members).
class GASTransformCtorFunction : public GASCFunctionObject
{
  public:
    static GASFunctionRef Register(GASGlobalContext *gc); // 0x009C49B0
    GASTransformCtorFunction(GASStringContext *) : GASCFunctionObject(GASTransformProto::GlobalCtor)
    {
    }
    virtual GASObject *CreateNewObject(GASEnvironment *penv) const; // slot 12, 0x009C4780
};

typedef char GASTransformCtorFunction_size_check[sizeof(GASTransformCtorFunction) == 0x34 ? 1 : -1];

#endif
