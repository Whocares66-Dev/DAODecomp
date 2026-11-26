// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxObject.h"
#include "gfx/GFxAction.h"

extern const GASValue UnsetValue;

// Sets a raw member property on GASObject, handling special __proto__, __resolve, and _listeners properties.
// FUNCTION: 0x0099D040
bool GASObject::SetMemberRaw(GASStringContext* psc, const GASString& name, const GASValue& val, const GASPropFlags& flags)
{
    const GASValue* pval = &val;

    if (!IsListenerSet && val.IsObject() && name == psc->GetBuiltin(GASBuiltin__listeners))
    {
        GASObject* pobj = val.ToObject(NULL);
        if (pobj && pobj->GetObjectType() == Object_Array)
            IsListenerSet = true;
    }

    MemberHash::iterator it;
    if (psc->IsCaseSensitive())
    {
        if (name == psc->GetBuiltin(GASBuiltin___proto__))
        {
            if (val.IsSet())
                Set__proto__(psc, val.ToObject(NULL));
            pval = &UnsetValue;
        }
        else if (name == psc->GetBuiltin(GASBuiltin___resolve))
        {
            if (val.IsSet())
                ResolveHandler = val.ToFunction(NULL);
            pval = &UnsetValue;
        }
        it = Members.find(name);
    }
    else
    {
        name.ResolveLowercase();
        if (psc->GetBuiltin(GASBuiltin___proto__).CompareBuiltIn_CaseInsensitive_Unchecked(name))
        {
            if (val.IsSet())
                Set__proto__(psc, val.ToObject(NULL));
            pval = &UnsetValue;
        }
        else if (psc->GetBuiltin(GASBuiltin___resolve).CompareBuiltIn_CaseInsensitive_Unchecked(name))
        {
            if (val.IsSet())
                ResolveHandler = val.ToFunction(NULL);
            pval = &UnsetValue;
        }
        it = Members.find_CaseInsensitive(name);
    }

    if (val.IsProperty())
        ArePropertiesSet = true;

    if (!it.is_end())
    {
        it->second.SetMemberValue(*pval);
    }
    else
    {
        Members.set(name, GASMember(*pval, flags));
    }
    return true;
}
