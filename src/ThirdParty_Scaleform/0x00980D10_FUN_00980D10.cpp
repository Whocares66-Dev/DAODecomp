#include "gfx/GFxFunction.h"
#include "gfx/GFxObject.h"

// Checks whether the referenced function object is a native C function.
// FUNCTION: 0x00980D10
bool GASFunctionRefBase::IsCFunction() const
{
    return Function->IsCFunction();
}
