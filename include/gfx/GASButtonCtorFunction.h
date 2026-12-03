#ifndef INC_GASBUTTONCTORFUNCTION_H
#define INC_GASBUTTONCTORFUNCTION_H

#include "GFxAction.h"
#include "GFxObjectProto.h"
#include "GFxButton.h"

// GASButtonCtorFunction: RTTI bases GASCFunctionObject -> GASFunctionObject ->
// GASObject (+ the GASObjectInterface-side vftable at +0x10). Size 0x34: the
// object is allocated (push 0x34) next to its constructor's vftable stores (the
// base constructor 0x00981920 runs first; the stores are vftable 0x00B4DBE4 at
// +0x00 and the +0x10 one). The 14-slot vftable 0x00B4DBE4 equals
// GASCFunctionObject's except slot 12, CreateNewObject (0x00970090), a
// class-specific slot (this class has no own members).
class GASButtonCtorFunction : public GASCFunctionObject
{
  public:
    GASButtonCtorFunction(GASStringContext *) : GASCFunctionObject(GASButtonProto::GlobalCtor)
    {
    }

    virtual GASObject *CreateNewObject(GASEnvironment *penv) const; // slot 12, 0x00970090

    static GASFunctionRef Register(GASGlobalContext *pgc); // 0x00972340
};

typedef char GASButtonCtorFunction_size_check[sizeof(GASButtonCtorFunction) == 0x34 ? 1 : -1];

#endif
