#include "ModuleInfo.h"

// ModuleInfo declares no destructor: the compiler-generated one (no vftable stores, as in the exe) is emitted here.
// FUNCTION: 0x005D6F90 ModuleInfo::~ModuleInfo
void EmitModuleInfoDestructor(ModuleInfo* object)
{
    object->ModuleInfo::~ModuleInfo();
}
