// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxArray.h"

// FUNCTION: 0x009B5E20
void GASArrayObject::InitArray(const GASFnCall &fn)
{
    GASValue index;
    for (int i = 0; i < fn.NArgs; i++)
    {
        index.SetInt(i);
        SetMember(fn.Env, index.ToString(fn.Env), fn.Arg(i));
    }
}

// FUNCTION: 0x009B61B0
bool GASArrayObject::GetMember(GASEnvironment *penv, const GASValue &name, GASValue *val)
{
    if (name.IsNumber())
    {
        int index = (int)name.ToNumber(penv);
        if (index >= 0)
        {
            if (index < GetSize() && Elements[index])
                *val = *Elements[index];
            else
                val->SetUndefined();
            return true;
        }
    }
    return GASObject::GetMember(penv, name, val);
}
