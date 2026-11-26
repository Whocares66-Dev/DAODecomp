// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxObject.h"

GASObjectInterface::GASObjectInterface()
{
}

// FUNCTION: 0x0099CBE0
GASObject::GASObject(GASStringContext *psc)
    : pWatchpoints(0), ArePropertiesSet(false)
{
    Init();
    pProto = 0;
}
