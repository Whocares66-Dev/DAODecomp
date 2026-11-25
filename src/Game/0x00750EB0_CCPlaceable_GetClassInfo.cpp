#include "CCPlaceable.h"
// FUNCTION: 0x00750EB0
Messages::ClassInfo* CCPlaceable::GetClassInfo()
{
    return (Messages::ClassInfo*)(StaticClassInfo());
}
