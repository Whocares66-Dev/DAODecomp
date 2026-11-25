#include "gfx/GFxAction.h"
#include "gfx/GFxObject.h"
#include "gfx/GFxObjectProto.h"

// FUNCTION: 0x00981020
void GASSuperObject::ResetAltProto()
{
    if (SavedProto)
    {
        SuperProto = SavedProto;
        SavedProto = NULL;
        pProto = SuperProto;
    }
}
