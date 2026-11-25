// Candidate for 0x00AD94D0 AnimBaseWield_WeaponTrails_NodeList_atexit. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include <vector>
template<> __declspec(noinline) void std::vector<void*>::_Tidy();
#include "AnimBaseWield.h"



bool AnimBaseWield::SetWeaponTrailsEnabled(bool enabled)
{
    static std::vector<void*> s_nodeList;
}

// The atexit destructor thunk of the function-local static is compiled as its own COMDAT with no source line,
// so it is selected by its demangled name, not by a marker above a definition.
// FUNCTION: 0x00AD94D0 `AnimBaseWield::SetWeaponTrailsEnabled'::`2'::`dynamic atexit destructor for 's_nodeList''
