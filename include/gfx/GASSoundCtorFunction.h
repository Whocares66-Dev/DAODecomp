#ifndef INC_GASSOUNDCTORFUNCTION_H
#define INC_GASSOUNDCTORFUNCTION_H

#include "GFxAction.h"
#include "GFxObjectProto.h"
#include "GFxSoundObject.h"

// GASSoundCtorFunction: RTTI bases GASCFunctionObject -> GASFunctionObject ->
// GASObject (+ the GASObjectInterface-side vftable at +0x10). Size 0x34: the
// object is allocated (push 0x34) next to its constructor's vftable stores (the
// base constructor 0x00981920 runs first; the stores are vftable 0x00B51EEC at
// +0x00 and the +0x10 one). The 14-slot vftable 0x00B51EEC equals
// GASCFunctionObject's except slot 12, CreateNewObject (0x009B9AE0), a
// class-specific slot (this class has no own members).
class GASSoundCtorFunction : public GASCFunctionObject
{
  public:
    static GASFunctionRef Register(GASGlobalContext *gc); // 0x009B9CE0
    GASSoundCtorFunction(GASStringContext *) : GASCFunctionObject(GASSoundProto::GlobalCtor)
    {
    }
    virtual GASObject *CreateNewObject(GASEnvironment *penv) const; // slot 12, 0x009B9AE0
};

typedef char GASSoundCtorFunction_size_check[sizeof(GASSoundCtorFunction) == 0x34 ? 1 : -1];

#endif
