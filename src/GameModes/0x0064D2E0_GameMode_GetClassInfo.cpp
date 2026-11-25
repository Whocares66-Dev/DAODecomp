#include "GameMode.h"
// FUNCTION: 0x0064D2E0
Messages::ClassInfo* GameMode::GetClassInfo()
{
    return (Messages::ClassInfo*)(StaticClassInfo());
}
