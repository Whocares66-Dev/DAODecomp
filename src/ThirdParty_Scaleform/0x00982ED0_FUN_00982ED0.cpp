// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include <new>
#include "../../include/GASValueProperty.h"

// A property value: type PROPERTY holding a new GASValueProperty of the getter and setter.
// FUNCTION: 0x00982ED0
GASValue::GASValue(const GASFunctionRef& getter, const GASFunctionRef& setter)
{
    T.Type = PROPERTY;
    V.pProperty = new GASValueProperty(getter, setter);
}
