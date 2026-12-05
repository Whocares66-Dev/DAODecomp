// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxValue.h"
#include "gfx/GFxObject.h"
#include "gfx/GFxAction.h"
#include "gfx/GFxCharacter.h"

// FUNCTION: 0x00920440 GASObject::Set__proto__

// FUNCTION: 0x00920690 GASObject::DoesImplement

extern const GASValue UnsetValue(GASValue::UNSET);

typedef GASObject::WatchpointHash::container WatchpointHashContainer;

typedef GTL::ghash_node<GASString, GASObject::Watchpoint, GASStringHashFunctor> WatchpointHashNode;

// From src/ThirdParty_Scaleform/0x00924F90_FUN_00924F90.cpp
// FUNCTION: 0x00924F90 std::ghash_set::clear
template void GASObject::MemberHash::container::clear();

template <> void WatchpointHashNode::operator=(const WatchpointHashNode::node_ref &source);

// FUNCTION: 0x009252B0 std::ghashset_entry<std::ghash_node<GASString,GASObject::Watchpoint,GASStringHashFunctor> >::clear

// From src/ThirdParty_Scaleform/0x00926390_FUN_00926390.cpp
// FUNCTION: 0x00926390 std::ghash_set::clear
template void GASObject::WatchpointHash::container::clear();

// FUNCTION: 0x00938E40 GASStringHash<GASMember>::find_CaseCheck

// FUNCTION: 0x00984160 std::ghash_set<GASMember>::find_index_core<GASString::RawCompareKey>
template ptrdiff_t GASStringHash<GASMember>::container::find_index_core<GASString::RawCompareKey>(
    const GASString::RawCompareKey &, size_t) const;

// FUNCTION: 0x00984D40 std::ghash<GASMember>::get_alt<GASString::RawCompareKey>
template bool GTL::ghash<GASString, GASMember, GASStringHashFunctor,
                         GTL::ghash_node<GASString, GASMember, GASStringHashFunctor>,
                         GTL::ghashset_entry<GASString, GASStringHashFunctor> >::
    get_alt<GASString::RawCompareKey>(const GASString::RawCompareKey &, GASMember *) const;

// FUNCTION: 0x0099ADD0
GASFunctionRef GASObjectInterface::ToFunction()
{
    return GASFunctionRef();
}

// Initializes the listener flag on a GASObject.
// FUNCTION: 0x0099ADF0
void GASObject::Init()
{
    IsListenerSet = false;
}

// FUNCTION: 0x0099AE00
GASValue GASObject::GetValue() const
{
    return GASValue();
}

// FUNCTION: 0x0099AE10
bool GASObject::SetMember(GASEnvironment *env, const GASValue &name, const GASValue &value, const GASPropFlags &flags)
{
    return SetMember(env, name.ToString(env), value, flags);
}

// FUNCTION: 0x0099AE60
bool GASObject::GetMember(GASEnvironment *env, const GASValue &name, GASValue *value)
{
    return GetMember(env, name.ToString(env), value);
}

// FUNCTION: 0x0099B5D0
GASObjectInterface::GASObjectInterface()
{
}

// Walks the prototype chain: an object is an instance of a prototype on it
// (or one implementing it, with interfaces).
// FUNCTION: 0x0099B640
bool GASObject::InstanceOf(GASEnvironment *penv, const GASObject *prototype, bool inclInterfaces) const
{
    for (const GASObject *proto = this; proto; proto = proto->pProto)
    {
        if (inclInterfaces)
        {
            if (proto->DoesImplement(penv, prototype))
                return true;
        }
        else if (proto == prototype)
            return true;
    }
    return false;
}

// FUNCTION: 0x0099B690 std::ghash_node<GASString,GASMember,GASStringHashFunctor>::operator=
template void GTL::ghash_node<GASString, GASMember, GASStringHashFunctor>::operator=(
    const GTL::ghash_node<GASString, GASMember, GASStringHashFunctor>::node_ref &);

// FUNCTION: 0x0099B6D0 std::ghashset_entry<std::ghash_node<GASString,GASMember,GASStringHashFunctor>,std::ghash_node<GASString,GASMember,GASStringHashFunctor>::node_hashf>::ghashset_entry<std::ghash_node<GASString,GASMember,GASStringHashFunctor>,std::ghash_node<GASString,GASMember,GASStringHashFunctor>::node_hashf>

// FUNCTION: 0x0099B710
template <> void WatchpointHashNode::operator=(const WatchpointHashNode::node_ref &source)
{
    first = *source.pfirst;
    second = *source.psecond;
}

// FUNCTION: 0x0099B750 std::ghash_node<GASString,GASMember,GASStringHashFunctor>::operator=

// FUNCTION: 0x0099B790 std::ghash_node<GASString,GASObject::Watchpoint,GASStringHashFunctor>::operator=

// FUNCTION: 0x0099B7F0 std::ghash_set::begin
template GASObject::MemberHash::container::iterator GASObject::MemberHash::container::begin();

// FUNCTION: 0x0099B830 std::ghashset_entry<Watchpoint>::ghashset_entry

// FUNCTION: 0x0099B870 std::ghash_set::find_index_core
template ptrdiff_t GASObject::MemberHash::container::find_index_core<
    GTL::ghash_node<GASString, GASMember, GASStringHashFunctor>::node_ref>(
    const GTL::ghash_node<GASString, GASMember, GASStringHashFunctor>::node_ref &, size_t) const;

// FUNCTION: 0x0099B8E0 std::ghash_set::remove_alt
template void GASObject::WatchpointHash::container::remove_alt<GASString::NoCaseKey>(const GASString::NoCaseKey &);

// FUNCTION: 0x0099B9D0 std::ghash_set::find_index_core
template ptrdiff_t GASObject::WatchpointHash::container::find_index_core<GASString>(const GASString &, size_t) const;

// FUNCTION: 0x0099BA40 std::ghash_set::find_index_core
template ptrdiff_t GASObject::MemberHash::container::find_index_core<GASString::NoCaseKey>(const GASString::NoCaseKey &,
                                                                                           size_t) const;

// FUNCTION: 0x0099BAE0 std::ghash_set<std::ghash_node<GASString,GASObject::Watchpoint,GASStringHashFunctor>,std::ghash_node<GASString,GASObject::Watchpoint,GASStringHashFunctor>::node_hashf,std::ghash_node<GASString,GASObject::Watchpoint,GASStringHashFunctor>::node_althashf,std::ghashset_entry<std::ghash_node<GASString,GASObject::Watchpoint,GASStringHashFunctor>,std::ghash_node<GASString,GASObject::Watchpoint,GASStringHashFunctor>::node_hashf> >::find_index_core<GASString::NoCaseKey>

// FUNCTION: 0x0099BB80 std::ghash_set<std::ghash_node<GASString,GASMember,GASStringHashFunctor>,std::ghash_node<GASString,GASMember,GASStringHashFunctor>::node_hashf,std::ghash_node<GASString,GASMember,GASStringHashFunctor>::node_althashf,std::ghashset_entry<std::ghash_node<GASString,GASMember,GASStringHashFunctor>,std::ghash_node<GASString,GASMember,GASStringHashFunctor>::node_hashf> >::remove_alt<GASString>

// FUNCTION: 0x0099BC40 std::ghash_set::remove_alt
template void GASObject::WatchpointHash::container::remove_alt<GASString>(const GASString &);

// FUNCTION: 0x0099BD00 std::ghash_set<GASMember>::set_raw_capacity

// FUNCTION: 0x0099BE70
void GASObject::VisitMembers(GASStringContext *psc, MemberVisitor *pvisitor, UInt visitFlags) const
{
    for (MemberHash::const_iterator it = Members.begin(); !it.is_end(); ++it)
    {
        GASPropFlags flags = it->second.GetMemberFlags();
        if (!flags.GetDontEnum() || (visitFlags & VisitMember_DontEnum))
        {
            if (it->second.GetMemberValue().IsSet())
            {
                pvisitor->Visit(it->first, it->second.GetMemberValue(), flags.GetFlags());
            }
            else
            {
                GASValue val;
                const_cast<GASObject *>(this)->GetMemberRaw(psc, it->first, &val);
                pvisitor->Visit(it->first, val, flags.GetFlags());
            }
        }
    }

    if ((visitFlags & VisitMember_Prototype) && pProto)
        pProto->VisitMembers(psc, pvisitor, visitFlags);
}

// GASObject's watchpoints (GASStringHash<Watchpoint>).
// FUNCTION: 0x0099BFB0 std::ghash_set<std::ghash_node<GASString,GASObject::Watchpoint,GASStringHashFunctor> >::set_raw_capacity
template void GASObject::WatchpointHash::container::set_raw_capacity(size_t);

// FUNCTION: 0x0099C120 std::ghash_set<std::ghash_node<GASString,GASMember,GASStringHashFunctor>,std::ghash_node<GASString,GASMember,GASStringHashFunctor>::node_hashf,std::ghash_node<GASString,GASMember,GASStringHashFunctor>::node_althashf,std::ghashset_entry<std::ghash_node<GASString,GASMember,GASStringHashFunctor>,std::ghash_node<GASString,GASMember,GASStringHashFunctor>::node_hashf> >::add<std::ghash_node<GASString,GASMember,GASStringHashFunctor> >

// FUNCTION: 0x0099C240 std::ghash<GASString,GASMember,GASStringHashFunctor,std::ghash_node<GASString,GASMember,GASStringHashFunctor>,std::ghashset_entry<GASString,GASStringHashFunctor> >::get

// FUNCTION: 0x0099C290 std::ghash::get_alt
template bool GTL::ghash_uncached<GASString, GASMember, GASStringHashFunctor>::base_class::get_alt<
    GASString::NoCaseKey>(const GASString::NoCaseKey &, GASMember *) const;

// FUNCTION: 0x0099C2F0 std::ghash_set<std::ghash_node<GASString,GASMember,GASStringHashFunctor>,std::ghash_node<GASString,GASMember,GASStringHashFunctor>::node_hashf,std::ghash_node<GASString,GASMember,GASStringHashFunctor>::node_althashf,std::ghashset_entry<std::ghash_node<GASString,GASMember,GASStringHashFunctor>,std::ghash_node<GASString,GASMember,GASStringHashFunctor>::node_hashf> >::add<std::ghash_node<GASString,GASMember,GASStringHashFunctor>::node_ref>

// FUNCTION: 0x0099C470 std::ghash_set::add
template void WatchpointHashContainer::add<WatchpointHashNode>(const WatchpointHashNode &, size_t);

// FUNCTION: 0x0099C5A0
bool GASObject::GetMemberRaw(GASStringContext *psc, const GASString &name, GASValue *val)
{
    GASObject *pobj = this;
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
                const GASMember &m = it->second;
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
                const GASMember &m = it->second;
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

// FUNCTION: 0x0099C840
bool GASObject::HasMember(GASStringContext *psc, const GASString &name, bool inclPrototypes)
{
    GASMember member;
    if (Members.get(name, &member))
        return true;
    if (inclPrototypes && pProto)
        return pProto->HasMember(psc, name, true);
    return false;
}

// FUNCTION: 0x0099C900 GASStringHash<GASObject::Watchpoint>::get_CaseInsensitive

// FUNCTION: 0x0099C960 GASStringHash<GASObject::Watchpoint>::find_CaseInsensitive
template GASObject::WatchpointHash::iterator GASObject::WatchpointHash::find_CaseInsensitive(const GASString &);

// FUNCTION: 0x0099C9C0 std::ghash_set::set
template void GASObject::MemberHash::container::set<
    GTL::ghash_node<GASString, GASMember, GASStringHashFunctor>::node_ref>(
    const GTL::ghash_node<GASString, GASMember, GASStringHashFunctor>::node_ref &);

// FUNCTION: 0x0099CA40 std::ghash_set::add
template void GASObject::WatchpointHash::container::add<
    GTL::ghash_node<GASString, GASObject::Watchpoint, GASStringHashFunctor>::node_ref>(
    const GTL::ghash_node<GASString, GASObject::Watchpoint, GASStringHashFunctor>::node_ref &, size_t);

// FUNCTION: 0x0099CBE0
GASObject::GASObject(GASStringContext *psc) : pWatchpoints(0), ArePropertiesSet(false)
{
    Init();
    pProto = 0;
}

// Empty in the exe: folded with the other two-argument no-op virtuals at
// 0x00738C90.
void GASObject::SetValue(GASEnvironment *, const GASValue &)
{
}

// FUNCTION: 0x0099CC40
GASObject::GASObject(GASStringContext *psc, GASObject *proto) : pWatchpoints(0), ArePropertiesSet(false)
{
    Init();
    Set__proto__(psc, proto);
}

// FUNCTION: 0x0099CCA0
GASObject::GASObject(GASEnvironment *penv) : pWatchpoints(0), ArePropertiesSet(false)
{
    Init();
    Set__proto__(penv->GetSC(), penv->GetPrototype(GASBuiltin_Object));
}

// FUNCTION: 0x0099CD30
bool GASObject::DeleteMember(GASStringContext *psc, const GASString &name)
{
    MemberHash::iterator it;
    it = Members.find_CaseCheck(name, psc->IsCaseSensitive());
    if (it == Members.end())
        return false;
    if (it->second.GetMemberFlags().GetDontDelete())
        return false;
    Members.remove(name);
    return true;
}

// FUNCTION: 0x0099CF70 GASStringHash<Watchpoint>::get_CaseCheck

// FUNCTION: 0x0099CFC0 GASStringHash<GASObject::Watchpoint>::find_CaseCheck
template GASObject::WatchpointHash::iterator GASObject::WatchpointHash::find_CaseCheck(const GASString &, bool);

// Sets a raw member property on GASObject, handling special __proto__,
// __resolve, and _listeners properties.
// FUNCTION: 0x0099D040
bool GASObject::SetMemberRaw(GASStringContext *psc, const GASString &name, const GASValue &val,
                             const GASPropFlags &flags)
{
    const GASValue *pval = &val;

    if (!IsListenerSet && val.IsObject() && name == psc->GetBuiltin(GASBuiltin__listeners))
    {
        GASObject *pobj = val.ToObject(NULL);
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

// FUNCTION: 0x0099D240
bool GASObject::FindMember(GASStringContext *psc, const GASString &name, GASMember *pmember)
{
    return Members.get_CaseCheck(name, pmember, psc->IsCaseSensitive());
}

// FUNCTION: 0x0099D290
bool GASObject::SetMemberFlags(GASStringContext *context, const GASString &name, UByte flags)
{
    GASMember member;
    if (FindMember(context, name, &member))
    {
        member.SetMemberFlags(GASPropFlags(flags));
        Members.set(name, member);
        return true;
    }
    return false;
}

// FUNCTION: 0x0099D320
bool GASObject::Unwatch(GASStringContext *context, const GASString &name)
{
    if (pWatchpoints && pWatchpoints->get_CaseCheck(name, context->IsCaseSensitive()))
    {
        pWatchpoints->remove_CaseCheck(name, context->IsCaseSensitive());
        if (pWatchpoints->size() == 0)
        {
            delete pWatchpoints;
            pWatchpoints = 0;
        }
        return true;
    }
    return false;
}

// Calls the watchpoint callback registered for prop with (prop, oldValue, newVal, userData) and returns its result.
// FUNCTION: 0x0099D3C0
bool GASObject::InvokeWatchpoint(GASEnvironment *penv, const GASString &prop, const GASValue &newVal,
                                 GASValue *resultVal)
{
    GASValue oldVal;
    GetMember(penv, prop, &oldVal);
    GASValue result;
    const Watchpoint *wp = pWatchpoints->get_CaseCheck(prop, penv->IsCaseSensitive());
    if (wp && pWatchpoints && penv)
    {
        penv->Push(wp->UserData);
        penv->Push(newVal);
        penv->Push(oldVal);
        penv->Push(GASValue(prop));
        GPtr<GFxASCharacter> ch = GetASCharacter();
        GASObjectInterface *pthis;
        if (ch)
            pthis = ch;
        else
            pthis = this;
        wp->Callback.Invoke(GASFnCall(&result, pthis, penv, 4, penv->GetTopIndex()));
        penv->Drop(4);
        *resultVal = result;
        return true;
    }
    return false;
}

// Sets a property: a getter/setter property found here or on a prototype gets
// its setter called, a watchpoint may replace the value, and __proto__ and
// __resolve are kept in their own fields.
// FUNCTION: 0x00AD90E0 `GASObject::SetMember'::`2'::`dynamic atexit destructor for 'notsetVal''
// FUNCTION: 0x0099D7D0
bool GASObject::SetMember(GASEnvironment *penv, const GASString &name, const GASValue &val, const GASPropFlags &flags)
{
    static const GASValue notsetVal(GASValue::UNSET);

    GASPropFlags curFlags;
    MemberHash::iterator it = Members.find_CaseCheck(name, penv->IsCaseSensitive());
    if (it == Members.end())
    {
        for (GASObject *pproto = pProto; pproto; pproto = pproto->pProto)
        {
            if (pproto->ArePropertiesSet)
            {
                MemberHash::iterator protoIt = pproto->Members.find_CaseCheck(name, penv->IsCaseSensitive());
                if (protoIt != pproto->Members.end())
                {
                    if (protoIt->second.Value.IsProperty())
                        it = protoIt;
                    break;
                }
            }
        }
    }

    GASMember *pmember;
    if (it != Members.end())
    {
        pmember = &it->second;
        curFlags = pmember->GetMemberFlags();
        if (curFlags.GetReadOnly())
            return false;
        if (pmember->Value.IsProperty())
        {
            GASValue propVal(pmember->Value);
            GPtr<GFxASCharacter> pch = GetASCharacter();
            GASObjectInterface *pthis;
            if (pch)
                pthis = pch;
            else
                pthis = this;
            propVal.SetPropertyValue(penv, pthis, val);
            return true;
        }
    }
    else
    {
        curFlags = flags;
        pmember = 0;
    }

    GASValue watchedVal;
    const GASValue *pval = &val;
    if (pWatchpoints && InvokeWatchpoint(penv, name, val, &watchedVal))
        pval = &watchedVal;

    if (!pmember)
        return SetMemberRaw(penv->GetSC(), name, *pval, curFlags);

    if (val.IsProperty())
        ArePropertiesSet = true;

    if (penv->IsCaseSensitive())
    {
        if (name == penv->GetBuiltin(GASBuiltin___proto__))
        {
            if (val.IsSet())
                Set__proto__(penv->GetSC(), val.ToObject(penv));
            pval = &notsetVal;
        }
        else if (name == penv->GetBuiltin(GASBuiltin___resolve))
        {
            if (val.IsSet())
                ResolveHandler = val.ToFunction(penv);
            pval = &notsetVal;
        }
    }
    else
    {
        name.ResolveLowercase();
        if (penv->GetBuiltin(GASBuiltin___proto__).CompareBuiltIn_CaseInsensitive_Unchecked(name))
        {
            if (val.IsSet())
                Set__proto__(penv->GetSC(), val.ToObject(penv));
            pval = &notsetVal;
        }
        else if (penv->GetBuiltin(GASBuiltin___resolve).CompareBuiltIn_CaseInsensitive_Unchecked(name))
        {
            if (val.IsSet())
                ResolveHandler = val.ToFunction(penv);
            pval = &notsetVal;
        }
    }
    pmember->Value = *pval;
    return true;
}

// FUNCTION: 0x0099DAC0 GASStringHash<GASObject::Watchpoint>::set_CaseCheck
template void GASObject::WatchpointHash::set_CaseCheck(const GASString &, const GASObject::Watchpoint &, bool);

// FUNCTION: 0x0099DC90
bool GASObject::Watch(GASStringContext *psc, const GASString &prop, const GASFunctionRef &callback,
                      const GASValue &userData)
{
    Watchpoint wp;
    wp.Callback = callback;
    wp.UserData = userData;
    if (!pWatchpoints)
        pWatchpoints = new WatchpointHash();
    pWatchpoints->set_CaseCheck(prop, wp, psc->IsCaseSensitive());
    return true;
}

// FUNCTION: 0x009C7860
bool GASObject::GetMember(GASEnvironment *penv, const GASString &name, GASValue *val)
{
    return GetMemberRaw(penv->GetSC(), name, val);
}
