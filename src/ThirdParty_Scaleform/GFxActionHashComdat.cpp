// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxAction.h"
#include "gfx/GFxFunction.h"

// LocallyDeclaredFuncs is a ghash<GASFunctionObject *, int> (its setter 0x009387C0 writes three-word entries);
// the pointer set with cached hashes that 0x00972830 searches is instantiated here.
// FUNCTION: 0x00972830 std::ghash_set<GASFunctionObject>::find_index_core
template ptrdiff_t GTL::ghash_set<GASFunctionObject *>::find_index_core<GASFunctionObject *>(GASFunctionObject *const &,
                                                                                             size_t) const;
