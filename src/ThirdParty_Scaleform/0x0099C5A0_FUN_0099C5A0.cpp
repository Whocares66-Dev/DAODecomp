// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxValue.h"
#include "gfx/GFxObject.h"
#include "gfx/GFxAction.h"

// FUNCTION: 0x0099C5A0
bool GASObject::GetMemberRaw(GASStringContext *psc, const GASString& name, GASValue* val)
{
    GASObject* pobj = this;
    bool resolveHandlerFound = false;

    if (psc->IsCaseSensitive())
    {
        while (pobj != NULL)
        {
            if (name == psc->GetBuiltin(GASBuiltin___proto__))
            {
                if (pobj->pProto)
                    val->SetAsObject(pobj->pProto);
                else
                    val->SetUndefined();
                return true;
            }
            if (name == psc->GetBuiltin(GASBuiltin___resolve))
            {
                if (!pobj->ResolveHandler.IsNull())
                    val->SetAsFunction(pobj->ResolveHandler);
                else
                    val->SetUndefined();
                return true;
            }
            MemberHash::const_iterator it = pobj->Members.find(name);
            if (it != pobj->Members.end())
            {
                const GASMember& m = it->second;
                if (m.Value.GetType() == GASValue::UNSET && pobj != this)
                    return pobj->GetMemberRaw(psc, name, val);
                *val = m.Value;
                return true;
            }
            if (!resolveHandlerFound && !pobj->ResolveHandler.IsNull())
            {
                val->SetAsResolveHandler(pobj->ResolveHandler);
                resolveHandlerFound = true;
            }
            pobj = pobj->pProto;
        }
    }
    else
    {
        name.ResolveLowercase();
        GASString::NoCaseKey ikey(name);
        while (pobj != NULL)
        {
            if (psc->GetBuiltin(GASBuiltin___proto__).CompareBuiltIn_CaseInsensitive_Unchecked(name))
            {
                if (pobj->pProto)
                    val->SetAsObject(pobj->pProto);
                else
                    val->SetUndefined();
                return true;
            }
            if (psc->GetBuiltin(GASBuiltin___resolve).CompareBuiltIn_CaseInsensitive_Unchecked(name))
            {
                if (!pobj->ResolveHandler.IsNull())
                    val->SetAsFunction(pobj->ResolveHandler);
                else
                    val->SetUndefined();
                return true;
            }
            MemberHash::const_iterator it = pobj->Members.find_alt(ikey);
            if (it != pobj->Members.end())
            {
                const GASMember& m = it->second;
                if (m.Value.GetType() == GASValue::UNSET && pobj != this)
                    return pobj->GetMemberRaw(psc, name, val);
                *val = m.Value;
                return true;
            }
            if (!resolveHandlerFound && !pobj->ResolveHandler.IsNull())
            {
                val->SetAsResolveHandler(pobj->ResolveHandler);
                resolveHandlerFound = true;
            }
            pobj = pobj->pProto;
        }
    }
    return false;
}
