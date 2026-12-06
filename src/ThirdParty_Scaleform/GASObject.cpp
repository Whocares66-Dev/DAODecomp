// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxValue.h"
#include "gfx/GFxObject.h"
#include "gfx/GFxAction.h"
#include "gfx/GFxCharacter.h"
#include "gfx/GFxObjectProto.h"
#include "gfx/GFxArray.h"
#include "gfx/GFxSprite.h"

// === FROM GASObject.cpp ===

extern const GASValue UnsetValue(GASValue::UNSET);

typedef GASObject::WatchpointHash::container WatchpointHashContainer;

typedef GTL::ghash_node<GASString, GASObject::Watchpoint, GASStringHashFunctor> WatchpointHashNode;

template <> void WatchpointHashNode::operator=(const WatchpointHashNode::node_ref &source);

template <> GASPrototype<GASObject>::GASPrototype(GASStringContext *psc, GASObject *pprototype);

template <> GASPrototype<GASObject>::GASPrototype(GASStringContext *psc, GASObject *pprototype);

// FUNCTION: 0x0099AD70
GFxASCharacter *GASObjectInterface::ToASCharacter()
{
    if (IsASCharacter())
        return static_cast<GFxASCharacter *>(this);
    return 0;
}

// FUNCTION: 0x0099AD90
GASObject *GASObjectInterface::ToASObject()
{
    if (IsASObject())
        return static_cast<GASObject *>(this);
    return 0;
}

// FUNCTION: 0x0099ADB0
GFxSprite *GASObjectInterface::ToSprite()
{
    if (IsSprite())
        return static_cast<GFxSprite *>(this);
    return 0;
}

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

// FUNCTION: 0x0099AEB0
void GASObjectProto::AddProperty(const GASFnCall &fn)
{
    if (fn.NArgs >= 2)
    {
        GASString name = fn.Arg(0).ToString(fn.Env);
        GASFunctionRef getter = fn.Arg(1).ToFunction(fn.Env);
        if (!getter.IsNull())
        {
            GASFunctionRef setter;
            if (fn.NArgs >= 3)
            {
                UByte type = fn.Arg(2).GetType();
                if (type == GASValue::FUNCTION || type == GASValue::FUNCTION_11)
                    setter = fn.Arg(2).ToFunction(fn.Env);
            }
            GASValue property(getter, setter);
            fn.ThisPtr->SetMemberRaw(fn.Env->GetSC(), name, property, GASPropFlags());
            fn.Result->SetBool(true);
        }
        else
            fn.Result->SetBool(false);
    }
    else
        fn.Result->SetBool(false);
}

// FUNCTION: 0x0099B010
void GASObjectProto::HasOwnProperty(const GASFnCall &fn)
{
    fn.Result->SetBool(fn.ThisPtr->HasMember(fn.Env->GetSC(), fn.Arg(0).ToString(fn.Env), false));
}

// FUNCTION: 0x0099B080
void GASObjectProto::Watch(const GASFnCall &fn)
{
    if (fn.NArgs >= 2)
    {
        GASFunctionRef callback = fn.Arg(1).ToFunction(fn.Env);
        if (!callback.IsNull())
        {
            GASValue userData;
            if (fn.NArgs >= 3)
                userData = fn.Arg(2);
            fn.Result->SetBool(fn.ThisPtr->Watch(fn.Env->GetSC(), fn.Arg(0).ToString(fn.Env), callback, userData));
        }
        else
            fn.Result->SetBool(false);
    }
    else
        fn.Result->SetBool(false);
}

// FUNCTION: 0x0099B190
void GASObjectProto::Unwatch(const GASFnCall &fn)
{
    if (fn.NArgs >= 1)
        fn.Result->SetBool(fn.ThisPtr->Unwatch(fn.Env->GetSC(), fn.Arg(0).ToString(fn.Env)));
    else
        fn.Result->SetBool(false);
}

// FUNCTION: 0x0099B210
void GASObjectProto::IsPropertyEnumerable(const GASFnCall &fn)
{
    if (fn.NArgs >= 1)
    {
        GASString name = fn.Arg(0).ToString(fn.Env);
        bool result = fn.ThisPtr->HasMember(fn.Env->GetSC(), name, false);
        if (result)
        {
            GASMember member;
            fn.ThisPtr->FindMember(fn.Env->GetSC(), name, &member);
            if (member.GetMemberFlags().GetDontEnum())
                result = false;
        }
        fn.Result->SetBool(result);
    }
    else
        fn.Result->SetBool(false);
}

// FUNCTION: 0x0099B2E0
void GASObjectProto::IsPrototypeOf(const GASFnCall &fn)
{
    if (fn.NArgs >= 1 && !fn.ThisPtr->IsASCharacter())
    {
        const GASObject *prototype = static_cast<GASObject *>(fn.ThisPtr);
        GASObjectInterface *object = fn.Arg(0).ToObjectInterface(fn.Env);
        if (object)
        {
            fn.Result->SetBool(object->InstanceOf(fn.Env, prototype, false));
            return;
        }
    }
    fn.Result->SetBool(false);
}

// FUNCTION: 0x0099B360
void GASObjectProto::ToString(const GASFnCall &fn)
{
    if (fn.ThisPtr->GetObjectType() == GASObjectInterface::Object_Function)
    {
        fn.Result->SetString(fn.Env->GetBuiltin(GASBuiltin_typeFunction_));
        return;
    }
    switch (fn.ThisPtr->GetObjectType())
    {
    case GASObjectInterface::Object_Sprite:
    case GASObjectInterface::Object_Button:
    case GASObjectInterface::Object_TextField:
    case GASObjectInterface::Object_Video:
        fn.Result->SetString(GASValue(static_cast<GFxASCharacter *>(fn.ThisPtr)).GetCharacterNamePath(fn.Env));
        break;
    default:
        fn.Result->SetString(fn.Env->GetBuiltin(GASBuiltin_objectObject_));
        break;
    }
}

// FUNCTION: 0x0099B440
void GASObjectProto::ValueOf(const GASFnCall &fn)
{
    fn.Result->SetAsObjectInterface(fn.ThisPtr);
}

// Registers or removes a class by name after validating its arguments.
// FUNCTION: 0x0099B460
void GASObjectCtorFunction::RegisterClass(const GASFnCall &fn)
{
    fn.Result->SetBool(false);
    if (fn.NArgs < 2)
    {
        fn.Env->LogScriptError("Error: Too few parameters for Object.registerClass (%d)", fn.NArgs);
        return;
    }
    GASGlobalContext *context = fn.Env->GetGC();
    GASString name = fn.Arg(0).ToString(fn.Env);
    if (fn.Arg(1).IsFunction())
    {
        GASFunctionRef constructor = fn.Arg(1).ToFunction(fn.Env);
        bool registered = context->RegisterClass(fn.Env->GetSC(), name, constructor);
        fn.Result->SetBool(registered);
    }
    else if (fn.Arg(1).GetType() == GASValue::NULLTYPE)
    {
        bool unregistered = context->UnregisterClass(fn.Env->GetSC(), name);
        fn.Result->SetBool(unregistered);
    }
    else
    {
        GASString second = fn.Arg(1).ToString(fn.Env);
        fn.Env->LogScriptError("Error: Second parameter of Object.registerClass(%s, %s) "
                               "should be function or null\n",
                               name.ToCStr(), second.ToCStr());
    }
}

// FUNCTION: 0x0099B5D0
GASObjectInterface::GASObjectInterface()
{
}

// FUNCTION: 0x0099B5E0
GASObjectInterface::~GASObjectInterface()
{
}

// FUNCTION: 0x0099B600
GASObject *GASObjectInterface::FindOwner(GASStringContext *psc, const GASString &name)
{
    for (GASObjectInterface *pobj = this; pobj; pobj = pobj->Get__proto__())
    {
        if (pobj->HasMember(psc, name, false))
            return static_cast<GASObject *>(pobj);
    }
    return 0;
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

// FUNCTION: 0x0099B7D0 GASObjectInterface::`scalar deleting destructor'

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

// Empty in the exe: folded with the other two-argument no-op virtuals at
// 0x00738C90.
void GASObject::SetValue(GASEnvironment *, const GASValue &)
{
}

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

// === FROM GASObjectProto.cpp ===

extern const GASNameFunction g_gasObjectFunctionTable[];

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

// FUNCTION: 0x0099CDA0
void GASObjectProto::GlobalCtor(const GASFnCall &fn)
{
    if (fn.NArgs >= 1)
    {
        const GASValue &arg = fn.Arg(0);
        GASValue result;
        if (arg.IsNumber())
            result = GASValue(arg.ToNumber(fn.Env));
        else if (arg.IsBoolean())
            result = GASValue(arg.ToBool(fn.Env));
        else if (arg.IsString())
            result = GASValue(arg.ToString(fn.Env));
        else if (arg.IsObject() || arg.IsCharacter())
            result = arg;
        if (!result.IsUndefined())
        {
            *fn.Result = result;
            return;
        }
    }
    GPtr<GASObject> obj;
    if (fn.ThisPtr)
        obj = static_cast<GASObject *>(fn.ThisPtr);
    else
        obj = *new GASObject(fn.Env);
    GASFunctionRef ctor = fn.Env->GetConstructor(GASBuiltin_Object);
    obj->Set_constructor(fn.Env->GetSC(), ctor);
    fn.Result->SetAsObject(obj);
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

// FUNCTION: 0x0099D600
GASObjectCtorFunction::GASObjectCtorFunction(GASStringContext *psc) : GASCFunctionObject(GASObjectProto::GlobalCtor)
{
    int i = 0;
    if (StaticFunctionTable[i].Name)
    {
        GASPropFlags flags(GASPropFlags::PropFlag_ReadOnly | GASPropFlags::PropFlag_DontDelete |
                           GASPropFlags::PropFlag_DontEnum);
        do
        {
            SetMemberRaw(psc, psc->CreateConstString(StaticFunctionTable[i].Name),
                         GASValue(StaticFunctionTable[i].Function), flags);
            i++;
        } while (StaticFunctionTable[i].Name);
    }
}

// FUNCTION: 0x0099D700 GASPrototype<GASObject,GASEnvironment>::InitFunctionMembers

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

const GASNameFunction g_gasObjectFunctionTable[] = {{"addProperty", &GASObjectProto::AddProperty},
                                                    {"hasOwnProperty", &GASObjectProto::HasOwnProperty},
                                                    {"watch", &GASObjectProto::Watch},
                                                    {"unwatch", &GASObjectProto::Unwatch},
                                                    {"isPropertyEnumerable", &GASObjectProto::IsPropertyEnumerable},
                                                    {"isPrototypeOf", &GASObjectProto::IsPrototypeOf},
                                                    {"toString", &GASObjectProto::ToString},
                                                    {"valueOf", &GASObjectProto::ValueOf},
                                                    {0, 0}};

const GASNameFunction GASObjectCtorFunction::StaticFunctionTable[] = {
    {"registerClass", &GASObjectCtorFunction::RegisterClass}, {0, 0}};

// FUNCTION: 0x0099DB50 GASPrototype<GASObject,GASEnvironment>::GASPrototype

// FUNCTION: 0x0099DC30
template <>
GASPrototype<GASObject>::GASPrototype(GASStringContext *psc, GASObject *pprototype)
    : GASObject(psc, pprototype), pInterfaces(0)
{
}

// === FROM GASObjectInterface.cpp ===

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

// FUNCTION: 0x0099DD30
GASObjectProto::GASObjectProto(GASStringContext *sc, GASObject *prototype, const GASFunctionRef &constructor)
    : GASPrototype<GASObject>(sc, prototype, constructor)
{
    InitFunctionMembers(sc, g_gasObjectFunctionTable, prototype);
}

// FUNCTION: 0x0099DD80
GASObjectProto::GASObjectProto(GASStringContext *sc, GASObject *prototype) : GASPrototype<GASObject>(sc, prototype)
{
    InitFunctionMembers(sc, g_gasObjectFunctionTable, prototype);
}

// FUNCTION: 0x0099DDC0
GASObjectProto::GASObjectProto(GASStringContext *sc, const GASFunctionRef &constructor)
    : GASPrototype<GASObject>(sc, constructor)
{
    InitFunctionMembers(sc, g_gasObjectFunctionTable);
}

// FUNCTION: 0x009C7880 GASPrototype<GASObject,GASEnvironment>::DoesImplement

// FUNCTION: 0x009CB2C0 GASPrototype<GASObject,GASEnvironment>::SetConstructor
template bool GASPrototype<GASObject, GASEnvironment>::SetConstructor(GASStringContext *, const GASValue &);
