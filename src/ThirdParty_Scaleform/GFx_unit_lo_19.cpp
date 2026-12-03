// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxAction.h"
#include "gfx/GFxShapeWithStyles.h"
#include "gfx/GFxImageResource.h"
#include "gfx/GFxShape.h"

// From src/ThirdParty_Scaleform/0x00936C90_FUN_00936C90.cpp
// FUNCTION: 0x00936C90
void GASEnvironment::PushTryBlock(const GASUnknown_00934B50 &block)
{
    unkB4.push_back(block);
}

// Looks up a stack value and constructs the corresponding object value.
// From src/ThirdParty_Scaleform/0x0093CC80_FUN_0093CC80.cpp
// FUNCTION: 0x0093CC80
GASValue GASEnvironment::PrimitiveToTempObject(int index)
{
    GASValue &v = Top(index);
    GASBuiltinType type;
    UInt8 vt = v.GetType();
    switch (vt)
    {
    case GASValue::BOOLEAN:
        type = GASBuiltin_Boolean;
        break;
    case GASValue::STRING:
        type = GASBuiltin_String;
        break;
    default:
        switch (vt)
        {
        case GASValue::NUMBER:
            type = GASBuiltin_Number;
            break;
        default:
            if (vt == GASValue::INTEGER)
            {
                type = GASBuiltin_Number;
                break;
            }
            return GASValue();
        }
        break;
    }
    GPtr<GASObject> obj = *OperatorNew(GetGC()->pGlobal, GetBuiltin(type), 1, GetTopIndex() - index);
    return GASValue(obj);
}
