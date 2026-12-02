// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxText.h"

// FUNCTION: 0x009297C0
GASTextFieldObject::GASTextFieldObject(GASStringContext *psc, GASObject *pprototype) : GASObject()
{
    pIMECompositionStringStyles = 0;
    Set__proto__(psc, pprototype);
}
