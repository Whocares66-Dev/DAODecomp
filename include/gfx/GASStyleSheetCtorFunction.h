#ifndef INC_GASSTYLESHEETCTORFUNCTION_H
#define INC_GASSTYLESHEETCTORFUNCTION_H

#include "GFxAction.h"
#include "GFxObjectProto.h"

// GASStyleSheetCtorFunction: RTTI bases GASCFunctionObject -> GASFunctionObject
// -> GASObject (+ the GASObjectInterface-side vftable at +0x10). Size 0x34: the
// object is allocated (push 0x34) next to its constructor's vftable stores (the
// base constructor 0x00981920 runs first; the stores are vftable 0x00B50BC4 at
// +0x00 and the +0x10 one). The 14-slot vftable 0x00B50BC4 equals
// GASCFunctionObject's except slot 12, CreateNewObject (0x009AE560), a
// class-specific slot (this class has no own members).
class GASStyleSheetCtorFunction : public GASCFunctionObject
{
  public:
    explicit GASStyleSheetCtorFunction(GASStringContext *context);  // 0x009AE540
    virtual GASObject *CreateNewObject(GASEnvironment *penv) const; // slot 12, 0x009AE560

    static GASFunctionRef Register(GASGlobalContext *pgc); // 0x009AE590
};

typedef char GASStyleSheetCtorFunction_size_check[sizeof(GASStyleSheetCtorFunction) == 0x34 ? 1 : -1];

#endif
