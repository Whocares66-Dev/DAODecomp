#include "IGUISystem.h"
// FUNCTION: 0x00401E10
Messages::ClassInfo* IGUISystem::GetClassInfo()
{
    return (Messages::ClassInfo*)StaticClassIdPtr();
}
