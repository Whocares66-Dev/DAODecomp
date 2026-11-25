#include "PortraitProperties.h"

// FUNCTION: 0x006A9F10
PortraitProperties::PortraitProperties() : portraitTint(0.0f)
{
    AddNamedMember(L"PortraitTint", &portraitTint);
    f58 = 0.0f;
    f5c = 0.0f;
    f60 = 0.6f;
    f64 = 0.0f;
    f68 = 0.0f;
    portraitTint.Set(0.0f);
    expressionTime = 0.0f;
}
