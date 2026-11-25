#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"
class ModuleInfo;

// FUNCTION: 0x005DAE50
template <>
void SmartData::ArrayFromText<ECBase::ECDynArray<ModuleInfo*> >(void* text, ECBase::ECDynArray<ModuleInfo*>* array)
{
    *array = ECBase::ECDynArray<ModuleInfo*>(0);
}
