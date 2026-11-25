#include "gfx/GFxAction.h"
#include "gfx/GFxObject.h"

// FUNCTION: 0x00981AA0
GASObject* GASAsFunctionObject::CreateNewObject(GASStringContext* psc) const throw()
{
    return new GASObject(psc);
}
