#include "gfx/GFxObject.h"

// FUNCTION: 0x00980B70
bool GASCFunctionObject::operator== (const GASFunctionObject& f) const
{
    return f.IsCFunction() && pFunction == static_cast<const GASCFunctionObject&>(f).pFunction;
}
