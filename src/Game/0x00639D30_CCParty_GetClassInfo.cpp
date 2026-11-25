#include "CCParty.h"
// FUNCTION: 0x00639D30
Messages::ClassInfo* CCParty::GetClassInfo()
{
    return (Messages::ClassInfo*)(StaticClassInfo());
}
