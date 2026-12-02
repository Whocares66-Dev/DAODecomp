// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxNumber.h"

struct NumberConstant
{
    const char *Name;
    GASNumber (*GetValue)();
};

extern const NumberConstant DAT_00B50E9C[];

// FUNCTION: 0x009B30F0
GASNumberCtorFunction::GASNumberCtorFunction(GASStringContext *context) : GASCFunctionObject(GlobalCtor)
{
    GASObjectInterface *object = this;
    for (int i = 0; DAT_00B50E9C[i].Name; ++i)
    {
        const GASPropFlags flags(GASPropFlags::PropFlag_DontEnum | GASPropFlags::PropFlag_DontDelete |
                                 GASPropFlags::PropFlag_ReadOnly);
        GASValue value(DAT_00B50E9C[i].GetValue());
        object->SetMemberRaw(context, context->CreateConstString(DAT_00B50E9C[i].Name), value, flags);
    }
}

// FUNCTION: 0x009B3810
GASObject *GASNumberCtorFunction::CreateNewObject(GASEnvironment *penv) const
{
    return new GASNumberObject(penv);
}
