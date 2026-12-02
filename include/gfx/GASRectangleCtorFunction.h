#ifndef INC_GASRECTANGLECTORFUNCTION_H
#define INC_GASRECTANGLECTORFUNCTION_H

#include "GFxAction.h"
#include "GFxObjectProto.h"
#include "GFxRectangle.h"

// GASRectangleCtorFunction: RTTI bases GASCFunctionObject -> GASFunctionObject
// -> GASObject (+ the GASObjectInterface-side vftable at +0x10). Size 0x34: the
// object is allocated (push 0x34) next to its constructor's vftable stores (the
// base constructor 0x00981920 runs first; the stores are vftable 0x00B506FC at
// +0x00 and the +0x10 one). The 14-slot vftable 0x00B506FC equals
// GASCFunctionObject's except slot 12, CreateNewObject (0x009A8440), a
// class-specific slot (this class has no own members).
class GASRectangleCtorFunction : public GASCFunctionObject
{
  public:
    static GASFunctionRef Register(GASGlobalContext *gc); // 0x009A8930
    GASRectangleCtorFunction(GASStringContext *) : GASCFunctionObject(GASRectangleProto::GlobalCtor)
    {
    }
    virtual GASObject *CreateNewObject(GASEnvironment *penv) const; // slot 12, 0x009A8440
};

typedef char GASRectangleCtorFunction_size_check[sizeof(GASRectangleCtorFunction) == 0x34 ? 1 : -1];

#endif
