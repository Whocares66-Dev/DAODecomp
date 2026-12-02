// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxExternalInterface.h"
#include "gfx/GFxSoundObject.h"

extern const GASNameFunction DAT_00B54C50[];

// Initializes the external interface functions.
// FUNCTION: 0x009CB330
GASExternalInterfaceCtorFunction::GASExternalInterfaceCtorFunction(GASStringContext *context)
    : GASCFunctionObject(GASSoundProto::GetTransform)
{
    GASStringContext *saved = context;
    GASObjectInterface *object = this;
    object->SetConstMemberRaw(saved, "available", GASValue(GASValue::UNSET));

    for (int i = 0; DAT_00B54C50[i].Name; ++i)
    {
        const GASPropFlags flags(GASPropFlags::PropFlag_DontEnum | GASPropFlags::PropFlag_DontDelete |
                                 GASPropFlags::PropFlag_ReadOnly);
        object->SetConstMemberRaw(saved, DAT_00B54C50[i].Name, GASValue(DAT_00B54C50[i].Function), flags);
    }
}
