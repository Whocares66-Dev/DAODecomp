// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GRefCount.h"

class GASObject;
template <> __forceinline GWeakPtr<GASObject>::operator GPtr<GASObject>();

#include "gfx/GFxArray.h"

template <> __forceinline GWeakPtr<GASObject>::operator GPtr<GASObject>()
{
    CheckProxy();
    return GPtr<GASObject>(pObject);
}

// FUNCTION: 0x009B8C20 GASPrototype<GASArrayObject,GASEnvironment>::DoesImplement
template bool GASPrototype<GASArrayObject, GASEnvironment>::DoesImplement(GASEnvironment *, const GASObject *) const;
