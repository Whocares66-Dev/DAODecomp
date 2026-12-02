#ifndef INC_GASMOVIECLIPCTORFUNCTION_H
#define INC_GASMOVIECLIPCTORFUNCTION_H

#include "gfx/GFxAction.h"
#include "gfx/GFxObjectProto.h"

// GASMovieClipCtorFunction: RTTI bases GASCFunctionObject -> GASFunctionObject
// -> GASObject (+ the GASObjectInterface-side vftable at +0x10). Size 0x34: the
// object is allocated (push 0x34) next to its constructor's vftable stores (the
// base constructor 0x00981920 runs first; the stores are vftable 0x00B4A23C at
// +0x00 and the +0x10 one). The 14-slot vftable 0x00B4A23C equals
// GASCFunctionObject's except slot 12, CreateNewObject (0x00939ED0), a
// class-specific slot (this class has no own members).
class GASMovieClipCtorFunction : public GASCFunctionObject
{
  public:
    explicit GASMovieClipCtorFunction(GASCFunctionPtr callback) : GASCFunctionObject(callback)
    {
    }

    virtual GASObject *CreateNewObject(GASEnvironment *) const; // slot 12, 0x00939ED0
};

typedef char GASMovieClipCtorFunction_size_check[sizeof(GASMovieClipCtorFunction) == 0x34 ? 1 : -1];

#endif
