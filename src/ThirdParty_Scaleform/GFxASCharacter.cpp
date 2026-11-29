// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxCharacter.h"
#include "gfx/GFxAction.h"

bool FUN_0097BA20(const GASString &name, GASStringNodeHolder *lowered);
template <> bool GASStringHash<SByte>::get_CaseCheck(const GASString &key, SByte *value, bool caseSensitive) const;

// FUNCTION: 0x0097ED00
GFxASCharacter::StandardMember GFxASCharacter::GetStandardMemberConstant(const GASString &name) const
{
    UByte member = 0xff;
    const GASStringNodeHolder &empty = GetGC()->GetBuiltinNodeHolder(GASBuiltin_empty_);
    GASStringNode *node = empty.pNode;
    node->AddRef();
    GASStringNodeHolder lowered = {node};
    const bool found = FUN_0097BA20(name, &lowered);
    node = lowered.pNode;
    if (found)
    {
        GASGlobalContext *context = GetGC();
        context->StandardMemberMap.get_CaseCheck(name, reinterpret_cast<SByte *>(&member), node->Size == 0);
    }
    const bool last = --node->RefCount == 0;
    const StandardMember result = static_cast<StandardMember>(static_cast<SByte>(member));
    if (last)
        node->ReleaseNode();
    return result;
}

#pragma inline_depth(0)
bool EmitSetScriptMemberRaw(GFxASCharacter &character, GASStringContext *context, const GASString &name,
                            const GASValue &value, const GASPropFlags &flags)
{
    return character.GFxASCharacter::SetMemberRaw(context, name, value, flags);
}

bool EmitGetScriptMemberRaw(GFxASCharacter &character, GASStringContext *context, const GASString &name,
                            GASValue *value)
{
    return character.GFxASCharacter::GetMemberRaw(context, name, value);
}
#pragma inline_depth()
#include "gfx/GFxPlayerImpl.h"

// FUNCTION: 0x0091FC90 GFxASCharacter::SetBlendMode
#pragma inline_depth(0)
void EmitGFxASCharacter_SetBlendMode(GFxASCharacter *character, GRenderer::BlendType blend)
{
    character->GFxASCharacter::SetBlendMode(blend);
}
#pragma inline_depth()

// FUNCTION: 0x0091FCA0 GFxASCharacter::SetVisible
#pragma inline_depth(0)
void EmitGFxASCharacter_SetVisible(GFxASCharacter *character, bool visible)
{
    character->GFxASCharacter::SetVisible(visible);
}
#pragma inline_depth()

// FUNCTION: 0x0091FCD0 GFxASCharacter::GetVisible
#pragma inline_depth(0)
bool EmitGFxASCharacter_GetVisible(const GFxASCharacter *character)
{
    return character->GFxASCharacter::GetVisible();
}
#pragma inline_depth()

// FUNCTION: 0x0091FCE0 GFxASCharacter::GetAcceptAnimMoves
#pragma inline_depth(0)
bool EmitGFxASCharacter_GetAcceptAnimMoves(const GFxASCharacter *character)
{
    return character->GFxASCharacter::GetAcceptAnimMoves();
}
#pragma inline_depth()

// FUNCTION: 0x0091FD20 GFxASCharacter::SetDisplayCallback
#pragma inline_depth(0)
void EmitGFxASCharacter_SetDisplayCallback(GFxASCharacter *character, void (*callback)(void *), void *data)
{
    character->GFxASCharacter::SetDisplayCallback(callback, data);
}
#pragma inline_depth()

// FUNCTION: 0x0091FD40
void GFxASCharacter::DoDisplayCallback()
{
    if (pDisplayCallback)
        pDisplayCallback(DisplayCallbackUserPtr);
}

// FUNCTION: 0x0091FD60 GFxASCharacter::SetMemberRaw

// FUNCTION: 0x0091FD90 GFxASCharacter::GetMemberRaw

// FUNCTION: 0x0091FDD0
bool GFxASCharacter::vfA0()
{
    return unk8E;
}

// FUNCTION: 0x0092A650 GFxASCharacter::GeomDataType::GeomDataType

// FUNCTION: 0x0097B380
void GFxASCharacter::UpdateAlphaFlag()
{
    if (fabsf(ColorTransform.M_[3][0]) < 0.001f && fabsf(ColorTransform.M_[3][1]) < 1.0f)
        Flags |= Mask_Alpha0;
    else
        Flags &= ~Mask_Alpha0;
}

// FUNCTION: 0x0097B4A0
void GFxASCharacter::CharacterGetDepth(const GASFnCall &fn)
{
    GFxASCharacter *character = fn.ThisPtr->ToASCharacter();
    if (!character)
        character = fn.Env->GetTarget();
    fn.Result->SetInt(character->GetDepth() - 0x4000);
}

// FUNCTION: 0x0097B640
bool GFxASCharacter::IsFocusRectEnabled() const
{
    const UInt16 flags = Flags & Mask_FocusRect;
    if (Flags & Mask_FocusRect)
        return flags == Mask_FocusRect;
    GFxASCharacter *root = GetASRootMovie();
    if (root != this)
        return root->IsFocusRectEnabled();
    return true;
}

// FUNCTION: 0x0097BA10
GASGlobalContext *GFxASCharacter::GetGC() const
{
    return GetMovieRoot()->pGlobalContext;
}

// From src/ThirdParty_Scaleform/0x0097BAB0_FUN_0097BAB0.cpp
// FUNCTION: 0x0097BAB0
GFxASCharacter::GeomDataType &GFxASCharacter::GetGeomData(GeomDataType &geomData) const
{
    if (!pGeomData)
    {
        const Matrix &m = GetMatrix();
        geomData.X = int(m.GetX());
        geomData.Y = int(m.GetY());
        geomData.XScale = m.GetXScale() * (Double)100.;
        geomData.YScale = m.GetYScale() * (Double)100.;
        geomData.Rotation = (m.GetRotation() * (Double)180.) / GFC_MATH_PI;
        geomData.OrigMatrix = Matrix_1;
    }
    else
    {
        geomData = *pGeomData;
    }
    return geomData;
}

// FUNCTION: 0x0097BB90 GFxASCharacter::GeomDataType::operator=

// FUNCTION: 0x0097BBE0
void GFxASCharacter::VisitMembers(GASStringContext *psc, MemberVisitor *visitor, UInt flags) const
{
    GASObject *object = GetASObject();
    if (object)
    {
        GPtr<GASObject> keepAlive(object);
        static_cast<GASObjectInterface *>(object)->VisitMembers(psc, visitor, flags);
    }
}

// FUNCTION: 0x0097BC30
bool GFxASCharacter::SetMemberFlags(GASStringContext *psc, const GASString &name, UByte flags)
{
    GASObject *object = GetASObject();
    if (object)
    {
        GPtr<GASObject> keepAlive(object);
        return static_cast<GASObjectInterface *>(object)->SetMemberFlags(psc, name, flags);
    }
    return false;
}

// FUNCTION: 0x0097BC90
bool GFxASCharacter::FindMember(GASStringContext *psc, const GASString &name, GASMember *member)
{
    GASObject *object = GetASObject();
    if (object)
    {
        GPtr<GASObject> keepAlive(object);
        return static_cast<GASObjectInterface *>(object)->FindMember(psc, name, member);
    }
    return false;
}

// FUNCTION: 0x0097BCF0
void GFxASCharacter::Set__proto__(GASStringContext *psc, GASObject *prototype)
{
    GASObject *object = GetASObject();
    if (object)
    {
        GPtr<GASObject> keepAlive(object);
        static_cast<GASObjectInterface *>(object)->Set__proto__(psc, prototype);
        pProto = prototype;
    }
}

// FUNCTION: 0x0097BD60
bool GFxASCharacter::InstanceOf(GASEnvironment *penv, const GASObject *prototype, bool inclInterfaces) const
{
    GASObject *object = GetASObject();
    if (object)
    {
        GPtr<GASObject> keepAlive(object);
        return object->InstanceOf(penv, prototype, inclInterfaces);
    }
    return false;
}

// FUNCTION: 0x0097BDC0
bool GFxASCharacter::Watch(GASStringContext *context, const GASString &name, const GASFunctionRef &callback,
                           const GASValue &userData)
{
    GPtr<GASObject> object = GetASObject();
    return object ? object->Watch(context, name, callback, userData) : false;
}

// FUNCTION: 0x0097BE20
bool GFxASCharacter::Unwatch(GASStringContext *context, const GASString &name)
{
    GPtr<GASObject> object = GetASObject();
    return object ? object->Unwatch(context, name) : false;
}

typedef GTL::ghash<GFxEventId, GTL::garray<GASValue>, GFxEventIdHashFunctor>::container::const_iterator
    EventHandlerIterator;

// FUNCTION: 0x0097BFC0 std::ghash_set::const_iterator::operator++
template void EventHandlerIterator::operator++();

// FUNCTION: 0x0097C010 find_index_core
typedef GTL::ghash<GFxEventId, GTL::garray<GASValue>, GFxEventIdHashFunctor>::container EventHandlersContainer;

ptrdiff_t EmitFindIndexCore(const EventHandlersContainer &c, const GFxEventId &key, size_t hash_value)
{
    return c.get_alt(key) != 0 ? 1 : 0;
}

// FUNCTION: 0x0097C1C0
void GFxASCharacter::OnEventUnload()
{
    GFxCharacter::OnEventUnload();
    GFxMovieRoot *root = GetMovieRoot();
    if (root && root->IsFocused(this))
        root->ResetFocus();
}

// From src/ThirdParty_Scaleform/0x0097C2A0_FUN_0097C2A0.cpp
// FUNCTION: 0x0097C2A0
void GFxASCharacter::SetAcceptAnimMoves(bool accept)
{
    if (!pGeomData)
    {
        GeomDataType geomData;
        SetGeomData(GetGeomData(geomData));
    }
    SetAcceptAnimMovesFlag(accept);
    SetDirtyFlag();
}

// FUNCTION: 0x0097DBA0
void GFxASCharacter::SetName(const GASString &name)
{
    if (name.GetSize())
        ClearInstanceBasedNameFlag();
    if (pNameHandle)
    {
        pNameHandle->ChangeName(name, pParent);
        return;
    }
    pNameHandle = *new GFxCharacterHandle(name, pParent, this);
}

// FUNCTION: 0x0097DF50
const GASString &GFxASCharacter::GetName() const
{
    const GFxCharacterHandle *handle = const_cast<GFxASCharacter *>(this)->GetCharacterHandle();
    return handle ? handle->GetName() : GFxCharacter::GetName();
}

inline GASFnCall::~GASFnCall()
{
}

// FUNCTION: 0x0097E6C0
bool GFxASCharacter::ExecuteFunction(const GASFunctionRef &function, const GASValueArray &params)
{
    if (!function.IsNull())
    {
        GASValue result;
        GASEnvironment *penv = GetASEnvironment();
        int nArgs = (int)params.size();
        if (nArgs > 0)
        {
            for (int i = nArgs - 1; i >= 0; --i)
                penv->Push(params[i]);
        }
        function.Invoke(GASFnCall(&result, this, penv, nArgs, penv->GetTopIndex()));
        if (nArgs > 0)
        {
            penv->Drop(nArgs);
        }
        return true;
    }
    return false;
}

// FUNCTION: 0x0097E7F0
bool GFxASCharacter::ExecuteCFunction(const GASCFunctionPtr function, const GASValueArray &params)
{
    if (function)
    {
        GASValue result;
        GASEnvironment *penv = GetASEnvironment();
        int nArgs = (int)params.size();
        if (nArgs > 0)
        {
            for (int i = nArgs - 1; i >= 0; --i)
                penv->Push(params[i]);
        }
        function(GASFnCall(&result, this, penv, nArgs, penv->GetTopIndex()));
        if (nArgs > 0)
        {
            penv->Drop(nArgs);
        }
        return true;
    }
    return false;
}

typedef GTL::ghash<GFxEventId, GTL::garray<GASValue>, GFxEventIdHashFunctor> EventHandlersHash;

// GASStringHash<SByte> (GASGlobalContext::StandardMemberMap's type): inserts a
// key and value with their hash.
// FUNCTION: 0x0097EB00 std::ghash_set::add
template void GASStringHash<SByte>::container::add<GTL::ghash_node<GASString, SByte, GASStringHashFunctor>::node_ref>(
    const GTL::ghash_node<GASString, SByte, GASStringHashFunctor>::node_ref &, size_t);

// FUNCTION: 0x0097ECC0 std::ghashset_entry<GFxEventId>::ghashset_entry

// FUNCTION: 0x0097F2A0 std::ghash_set<GFxEventId>::clear

// FUNCTION: 0x0097F3F0 std::ghash_set<GFxEventId>::set_raw_capacity

// FUNCTION: 0x0097F5A0 std::ghash_set::add
template void EventHandlersHash::container::add<
    GTL::ghash_node<GFxEventId, GTL::garray<GASValue>, GFxEventIdHashFunctor>::node_ref>(
    const GTL::ghash_node<GFxEventId, GTL::garray<GASValue>, GFxEventIdHashFunctor>::node_ref &, size_t);

// Folded with GASObject::GetMember (0x0099AE60): the same body through the
// same vftable slot.
bool GFxASCharacter::GetMember(GASEnvironment *penv, const GASValue &name, GASValue *val)
{
    return GetMember(penv, name.ToString(penv), val);
}
