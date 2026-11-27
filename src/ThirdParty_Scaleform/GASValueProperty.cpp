// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include <new>
#include "GASValueProperty.h"

// FUNCTION: 0x00982E60
GASValueProperty::GASValueProperty(const GASFunctionRef &getterMethod,
                                   const GASFunctionRef &setterMethod)
    : GetterMethod(getterMethod), SetterMethod(setterMethod) {}
