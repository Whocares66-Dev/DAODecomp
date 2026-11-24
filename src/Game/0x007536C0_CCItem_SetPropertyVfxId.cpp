#include "CCItem.h"
extern "C" void __cdecl _invalid_parameter_noinfo();




// FUNCTION: 0x007536C0
void CCItem::SetPropertyVfxId(unsigned index, int vfxId)
{
    propertyVfxIds[index] = vfxId;
}
