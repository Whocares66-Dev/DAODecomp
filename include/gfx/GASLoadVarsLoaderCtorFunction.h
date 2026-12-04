#ifndef INC_GASLOADVARSLOADERCTORFUNCTION_H
#define INC_GASLOADVARSLOADERCTORFUNCTION_H

#include "GFxAction.h"
#include "GFxObjectProto.h"

// GASLoadVarsLoaderCtorFunction: RTTI bases GASCFunctionObject ->
// GASFunctionObject -> GASObject (+ the GASObjectInterface-side vftable at
// +0x10). Size 0x34: the object is allocated (push 0x34) next to its
// constructor's vftable stores (the base constructor 0x00981920 runs first; the
// stores are vftable 0x00B526AC at +0x00 and the +0x10 one). The 14-slot
// vftable 0x00B526AC equals GASCFunctionObject's except slot 12,
// CreateNewObject (0x009BD0A0), a class-specific slot (this class has no own
// members).
class GASLoadVarsLoaderCtorFunction : public GASCFunctionObject
{
  public:
    static GASFunctionRef Register(GASGlobalContext *gc);              // 0x009BD150
    explicit GASLoadVarsLoaderCtorFunction(GASStringContext *context); // 0x009BC8C0
    virtual GASObject *CreateNewObject(GASEnvironment *penv) const;    // slot 12, 0x009BD0A0
};

typedef char GASLoadVarsLoaderCtorFunction_size_check[sizeof(GASLoadVarsLoaderCtorFunction) == 0x34 ? 1 : -1];

#endif
