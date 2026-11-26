#include "Eclipse/IGraphicsInternal.h"

inline Eclipse::IGraphics::~IGraphics() {}

// FUNCTION: 0x0052AEF0
Eclipse::IGraphicsInternal::~IGraphicsInternal()
{
    FlushDeferredDeletes();
}
