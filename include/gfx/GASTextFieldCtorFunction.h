#ifndef INC_GASTEXTFIELDCTORFUNCTION_H
#define INC_GASTEXTFIELDCTORFUNCTION_H

#include "GFxAction.h"
#include "GFxObjectProto.h"
#include "GFxText.h"

// GASTextFieldCtorFunction: RTTI bases GASCFunctionObject -> GASFunctionObject
// -> GASObject (+ the GASObjectInterface-side vftable at +0x10). Size 0x34: the
// object is allocated (push 0x34) next to its constructor's vftable stores (the
// base constructor 0x00981920 runs first; the stores are vftable 0x00B495DC at
// +0x00 and the +0x10 one). The 14-slot vftable 0x00B495DC equals
// GASCFunctionObject's except slot 12, CreateNewObject (0x00929B40), a
// class-specific slot (this class has no own members).
class GASTextFieldCtorFunction : public GASCFunctionObject
{
  public:
    GASTextFieldCtorFunction(GASStringContext *) : GASCFunctionObject(GASTextFieldProto::GlobalCtor)
    {
    }

    virtual GASObject *CreateNewObject(GASEnvironment *penv) const; // slot 12, 0x00929B40

    static GASFunctionRef Register(GASGlobalContext *pgc); // 0x00929F30
};

typedef char GASTextFieldCtorFunction_size_check[sizeof(GASTextFieldCtorFunction) == 0x34 ? 1 : -1];

#endif
