// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxCharacter.h"
#include "gfx/GFxAction.h"
#include "gfx/GFxNumber.h"
#include "gfx/GFxStandardMemberTable.h"
#include "gfx/GFxSprite.h"
#include <math.h>
const char *g_gfxBlendModeNames[15] = {"normal",  "normal", "layer",      "multiply", "screen",
                                       "lighten", "darken", "difference", "add",      "subtract",
                                       "invert",  "alpha",  "erase",      "overlay",  "hardlight"};

bool FUN_0097BA20(const GASString &name, GASStringNodeHolder *lowered);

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
#include "gfx/GFxSprite.h"

// Scales and rotates the 2x2 part of a matrix in place (used by the _xscale,
// _yscale and _rotation setters below).
// FUNCTION: 0x0097B4E0
void GFxASCharacter_MatrixScaleAndRotate2x2(GMatrix2D &m, Float sx, Float sy, Float radians)
{
    Float cosA = (Float)cos(radians);
    Float sinA = (Float)sin(radians);
    Float m00 = m.M_[0][0], m01 = m.M_[0][1];
    Float m10 = m.M_[1][0], m11 = m.M_[1][1];
    m.M_[0][0] = sx * (cosA * m00 - sinA * m10);
    m.M_[0][1] = sy * (cosA * m01 - sinA * m11);
    m.M_[1][0] = sx * (sinA * m00 + cosA * m10);
    m.M_[1][1] = sy * (sinA * m01 + cosA * m11);
}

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

// FUNCTION: 0x0091FDC0
void GFxASCharacter::SetStateChangeFlags(UInt8 flags)
{
    StateChangeFlags = flags;
}

// FUNCTION: 0x0091FDD0
UInt8 GFxASCharacter::GetStateChangeFlags()
{
    return StateChangeFlags;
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

// FUNCTION: 0x0097B3D0
void GFxASCharacter::GetAbsolutePath(GFxString *ppath) const
{
    if (pParent)
    {
        pParent->GetAbsolutePath(ppath);
        *ppath += ".";
        *ppath += GetName().ToCStr();
    }
    else if (IsSprite())
    {
        char nameBuff[64] = "";
        gfc_sprintf(nameBuff, 64, "_level%d", static_cast<const GFxSprite *>(this)->GetLevel());
        *ppath = nameBuff;
    }
    else
        ppath->Clear();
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

// A built-in property name, as written or (for names starting with '_') in
// lower case; the lower-case form is handed back when that is what matched.
// FUNCTION: 0x0097BA20
bool GFxASCharacter::IsStandardMember(const GASString &memberName, GASString *pcaseInsensitiveName)
{
    if (memberName.IsStandardMember())
        return true;
    if (memberName.GetLength() > 0 && memberName.GetCharAt(0) == '_')
    {
        GASString lower = memberName.ToLower();
        if (lower.IsCaseInsensitive())
        {
            if (pcaseInsensitiveName)
                *pcaseInsensitiveName = lower;
            return true;
        }
    }
    return false;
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

// Built-in properties go to the character; topmostLevel and noAdvance are
// also kept as members, and __proto__ is set on the character itself before
// the member is stored on its script object.
// FUNCTION: 0x0097EF20
bool GFxASCharacter::SetMember(GASEnvironment *penv, const GASString &name, const GASValue &val,
                               const GASPropFlags &flags)
{
    if (IsStandardMember(name))
    {
        StandardMember member = GetStandardMemberConstant(name);
        if (SetStandardMember(member, val, 0))
            return true;

        switch (member)
        {
        case M_topmostLevel:
            if (GetASEnvironment()->CheckExtensions())
            {
                SetTopmostLevelFlag(val.ToBool(GetASEnvironment()));
                if (IsTopmostLevelFlagSet())
                    GetMovieRoot()->AddTopmostLevelCharacter(this);
                else
                    GetMovieRoot()->RemoveTopmostLevelCharacter(this);
            }
            break;
        case M_noAdvance:
            if (GetASEnvironment()->CheckExtensions())
                SetNoAdvanceLocalFlag(val.ToBool(GetASEnvironment()));
            break;
        }
    }

    if (penv->IsCaseSensitive())
    {
        if (name == penv->GetBuiltin(GASBuiltin___proto__) && val.IsSet())
            Set__proto__(penv->GetSC(), val.ToObject(0));
    }
    else
    {
        name.ResolveLowercase();
        if (penv->GetBuiltin(GASBuiltin___proto__).GetNode()->pLower == name.GetNode()->pLower && val.IsSet())
            Set__proto__(penv->GetSC(), val.ToObject(0));
    }

    GASObject *object = GetASObject();
    if (object)
        return object->SetMember(penv, name, val, flags);
    return false;
}

// FUNCTION: 0x0097F0C0
bool GFxASCharacter::HasMember(GASStringContext *psc, const GASString &name, bool inclPrototypes)
{
    if (IsStandardMember(name))
    {
        StandardMember member = GetStandardMemberConstant(name);
        if (member != M_InvalidMember && member <= M_SharedPropertyEnd)
        {
            if ((1 << member) & GetStandardMemberBitMask())
                return true;
        }
    }
    GASObject *object = GetASObject();
    if (object)
    {
        GPtr<GASObject> keepAlive(object);
        return static_cast<GASObjectInterface *>(object)->HasMember(psc, name, inclPrototypes);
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

// FUNCTION: 0x0097C330
bool GFxASCharacter::SetStandardMember(StandardMember member, const GASValue &value, bool opcode)
{
    if (opcode && (member < M_BuiltInProperty_Begin || member > M_BuiltInProperty_End))
    {
        LogScriptError("Invalid SetProperty request, property number %d\n", member);
        return false;
    }
    if (member == M_InvalidMember || member > M_SharedPropertyEnd || !(GetStandardMemberBitMask() & (1u << member)))
        return false;

    GASEnvironment *env = GetASEnvironment();
    switch (member)
    {
    case M_x: {
        double position = value.ToNumber(env);
        if (value.IsUndefined() || GASNumberUtil::IsNaN(position))
            return true;
        if (GASNumberUtil::IsNEGATIVE_INFINITY(position) || GASNumberUtil::IsPOSITIVE_INFINITY(position))
            position = 0;
        SetAcceptAnimMoves(false);
        Matrix matrix(GetMatrix());
        pGeomData->X = int(floor(PixelsToTwips(position)));
        matrix.M_[0][2] = float(pGeomData->X);
        SetMatrix(matrix);
        return true;
    }
    case M_y: {
        double position = value.ToNumber(env);
        if (value.IsUndefined() || GASNumberUtil::IsNaN(position))
            return true;
        if (GASNumberUtil::IsNEGATIVE_INFINITY(position) || GASNumberUtil::IsPOSITIVE_INFINITY(position))
            position = 0;
        SetAcceptAnimMoves(false);
        Matrix matrix(GetMatrix());
        pGeomData->Y = int(floor(PixelsToTwips(position)));
        matrix.M_[1][2] = float(pGeomData->Y);
        SetMatrix(matrix);
        return true;
    }
    case M_xscale: {
        double number = value.ToNumber(env);
        if (value.IsUndefined() || GASNumberUtil::IsNaN(number) || GASNumberUtil::IsNEGATIVE_INFINITY(number) ||
            GASNumberUtil::IsPOSITIVE_INFINITY(number))
            return true;
        SetAcceptAnimMoves(false);
        Matrix matrix(pGeomData->OrigMatrix);
        matrix.M_[0][2] = Matrix_1.M_[0][2];
        matrix.M_[1][2] = Matrix_1.M_[1][2];
        double original = matrix.GetXScale();
        pGeomData->XScale = number;
        if (original == 0)
        {
            number = 0;
            original = 1;
        }
        GFxASCharacter_MatrixScaleAndRotate2x2(matrix, float(number / (100.0 * original)),
                                               float(pGeomData->YScale / (100.0 * matrix.GetYScale())),
                                               float(pGeomData->Rotation * GFC_MATH_PI / 180.0 - matrix.GetRotation()));
        SetMatrix(matrix);
        return true;
    }
    case M_yscale: {
        double number = value.ToNumber(env);
        if (value.IsUndefined() || GASNumberUtil::IsNaN(number) || GASNumberUtil::IsNEGATIVE_INFINITY(number) ||
            GASNumberUtil::IsPOSITIVE_INFINITY(number))
            return true;
        SetAcceptAnimMoves(false);
        Matrix matrix(pGeomData->OrigMatrix);
        matrix.M_[0][2] = Matrix_1.M_[0][2];
        matrix.M_[1][2] = Matrix_1.M_[1][2];
        double original = matrix.GetYScale();
        pGeomData->YScale = number;
        if (original == 0)
        {
            number = 0;
            original = 1;
        }
        GFxASCharacter_MatrixScaleAndRotate2x2(matrix, float(pGeomData->XScale / (100.0 * matrix.GetXScale())),
                                               float(number / (100.0 * original)),
                                               float(pGeomData->Rotation * GFC_MATH_PI / 180.0 - matrix.GetRotation()));
        SetMatrix(matrix);
        return true;
    }
    case M_rotation: {
        double number = value.ToNumber(env);
        if (value.IsUndefined() || GASNumberUtil::IsNaN(number))
            return true;
        SetAcceptAnimMoves(false);
        double rotation = fmod(number, 360.0);
        if (rotation > 180.0)
            rotation -= 360.0;
        else if (rotation < -180.0)
            rotation += 360.0;
        pGeomData->Rotation = rotation;
        Matrix matrix(pGeomData->OrigMatrix);
        matrix.M_[0][2] = Matrix_1.M_[0][2];
        matrix.M_[1][2] = Matrix_1.M_[1][2];
        const double originalRotation = matrix.GetRotation();
        GFxASCharacter_MatrixScaleAndRotate2x2(matrix, float(pGeomData->XScale / (100.0 * matrix.GetXScale())),
                                               float(pGeomData->YScale / (100.0 * matrix.GetYScale())),
                                               float(rotation * GFC_MATH_PI / 180.0 - originalRotation));
        SetMatrix(matrix);
        return true;
    }
    case M_width: {
        double number = value.ToNumber(env);
        if (value.IsUndefined() || GASNumberUtil::IsNaN(number) || GASNumberUtil::IsNEGATIVE_INFINITY(number))
            return true;
        if (GASNumberUtil::IsPOSITIVE_INFINITY(number))
            number = 0;
        SetAcceptAnimMoves(false);
        Matrix matrix(pGeomData->OrigMatrix);
        matrix.M_[0][2] = Matrix_1.M_[0][2];
        matrix.M_[1][2] = Matrix_1.M_[1][2];
        Matrix rotated(matrix);
        rotated.AppendRotation(float(pGeomData->Rotation * GFC_MATH_PI / 180.0 - matrix.GetRotation()));
        float extent = GetBounds(rotated).Width();
        const float ratio = fabsf(extent) > 1e-6f ? float(PixelsToTwips(number)) / extent : 0.0f;
        double original = matrix.GetXScale();
        double newScale = ratio * original * 100.0;
        pGeomData->XScale = newScale;
        if (original == 0)
        {
            newScale = 0;
            original = 1;
        }
        GFxASCharacter_MatrixScaleAndRotate2x2(matrix, float(fabs(newScale / (100.0 * original))),
                                               float(fabs(pGeomData->YScale / (100.0 * matrix.GetYScale()))),
                                               float(pGeomData->Rotation * GFC_MATH_PI / 180.0 - matrix.GetRotation()));
        pGeomData->XScale = fabs(pGeomData->XScale);
        pGeomData->YScale = fabs(pGeomData->YScale);
        SetMatrix(matrix);
        return true;
    }
    case M_height: {
        double number = value.ToNumber(env);
        if (value.IsUndefined() || GASNumberUtil::IsNaN(number) || GASNumberUtil::IsNEGATIVE_INFINITY(number))
            return true;
        if (GASNumberUtil::IsPOSITIVE_INFINITY(number))
            number = 0;
        SetAcceptAnimMoves(false);
        Matrix matrix(pGeomData->OrigMatrix);
        matrix.M_[0][2] = Matrix_1.M_[0][2];
        matrix.M_[1][2] = Matrix_1.M_[1][2];
        Matrix rotated(matrix);
        rotated.AppendRotation(float(pGeomData->Rotation * GFC_MATH_PI / 180.0 - matrix.GetRotation()));
        float extent = GetBounds(rotated).Height();
        const float ratio = fabsf(extent) > 1e-6f ? float(PixelsToTwips(number)) / extent : 0.0f;
        double original = matrix.GetYScale();
        double newScale = ratio * original * 100.0;
        pGeomData->YScale = newScale;
        if (original == 0)
        {
            newScale = 0;
            original = 1;
        }
        GFxASCharacter_MatrixScaleAndRotate2x2(matrix, float(fabs(pGeomData->XScale / (100.0 * matrix.GetXScale()))),
                                               float(fabs(newScale / (100.0 * original))),
                                               float(pGeomData->Rotation * GFC_MATH_PI / 180.0 - matrix.GetRotation()));
        pGeomData->XScale = fabs(pGeomData->XScale);
        pGeomData->YScale = fabs(pGeomData->YScale);
        SetMatrix(matrix);
        return true;
    }
    case M_alpha: {
        double alpha = value.ToNumber(env);
        if (value.IsUndefined() || GASNumberUtil::IsNaN(alpha))
            return true;
        Cxform color(GetCxform());
        color.M_[3][0] = float(alpha / 100.0);
        SetCxform(color);
        SetAcceptAnimMoves(false);
        return true;
    }
    case M_visible:
        SetVisible(value.ToBool(env));
        return true;
    case M_blendMode:
        if (value.IsString())
        {
            GASString text = value.ToString(env);
            GFxString name(text.ToCStr());
            for (unsigned i = 1; i < sizeof(g_gfxBlendModeNames) / sizeof(g_gfxBlendModeNames[0]); ++i)
            {
                if (name == g_gfxBlendModeNames[i])
                {
                    SetBlendMode(BlendType(i));
                    return true;
                }
            }
        }
        else
        {
            int mode = int(value.ToNumber(env));
            if (mode >= 14)
                mode = 14;
            else if (mode <= 1)
                mode = 1;
            SetBlendMode(BlendType(mode));
        }
        return true;
    case M_name:
        SetName(value.ToString(env));
        return true;
    case M_enabled:
        SetEnabledFlag(value.ToBool(env));
        return true;
    case M_trackAsMenu:
        SetTrackAsMenuFlag(value.ToBool(env));
        return true;
    case M_currentframe:
    case M_totalframes:
    case M_target:
    case M_framesloaded:
    case M_droptarget:
    case M_url:
    case M_xmouse:
    case M_ymouse:
    case M_parent:
        env->LogScriptWarning("Attempt to write read-only property %s.%s, ignored\n", GetName().ToCStr(),
                              g_gfxStandardMemberTable[member].text);
        return true;
    case M_tabEnabled:
        SetTabEnabledFlag(value.ToBool(GetASEnvironment()));
        return true;
    case M_tabIndex:
        TabIndex = int(value.ToNumber(GetASEnvironment()));
        return true;
    case M_focusrect:
        SetFocusRectFlag(value.ToBool(GetASEnvironment()));
        SetDirtyFlag();
        return true;
    case M_highquality:
    case M_soundbuftime:
    case M_quality:
        return true;
    case M_useHandCursor:
        SetUseHandCursorFlag(value.ToBool(GetASEnvironment()));
        return true;
    case M_cacheAsBitmap:
    case M_filters:
    case M_lockroot:
        return false;
    }
    return false;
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

// The handle by which scripts refer to this character, made on first use
// with the instance name the movie root generates. An unloaded sprite gets an
// empty, unbound handle.
// FUNCTION: 0x0097DC20
GFxCharacterHandle *GFxASCharacter::GetCharacterHandle() const
{
    if (!pNameHandle)
    {
        GFxASCharacter *self = const_cast<GFxASCharacter *>(this);
        if (IsSprite() && static_cast<const GFxSprite *>(this)->IsUnloaded())
        {
            pNameHandle = *new GFxCharacterHandle(GetASEnvironment()->GetBuiltin(GASBuiltin_empty_), 0);
            return pNameHandle;
        }
        GASString name = GetMovieRoot()->CreateNewInstanceName();
        pNameHandle = *new GFxCharacterHandle(name, pParent, self);
    }
    return pNameHandle;
}

// FUNCTION: 0x0097DD20
void GFxASCharacter::DoMouseDrag()
{
    GFxMovieRoot::DragState st;
    GFxMovieRoot *proot = GetMovieRoot();
    proot->GetDragState(&st);
    if (this == st.pCharacter)
    {
        GPointF worldMouse(proot->MouseState[0].LastPosition);
        GPointF parentMouse;
        {
            Matrix parentWorldMat;
            if (pParent)
                parentWorldMat = pParent->GetWorldMatrix();
            parentWorldMat.TransformByInverse(&parentMouse, worldMouse);
        }

        parentMouse += st.CenterDelta;
        if (st.Bound)
        {
            parentMouse.x = GTL::gclamp(parentMouse.x, st.BoundLT.x, st.BoundRB.x);
            parentMouse.y = GTL::gclamp(parentMouse.y, st.BoundLT.y, st.BoundRB.y);
        }

        SetAcceptAnimMoves(false);
        {
            GASValue val(TwipsToPixels(Double(parentMouse.x)));
            SetStandardMember(M_x, val, false);
        }
        {
            GASValue val(TwipsToPixels(Double(parentMouse.y)));
            SetStandardMember(M_y, val, false);
        }
    }
}

// FUNCTION: 0x0097DF50
const GASString &GFxASCharacter::GetName() const
{
    const GFxCharacterHandle *handle = const_cast<GFxASCharacter *>(this)->GetCharacterHandle();
    return handle ? handle->GetName() : GFxCharacter::GetName();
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

// Calls the character's onSetFocus / onKillFocus handler with the other character (or null).
// From src/ThirdParty_Scaleform/0x0097E910_FUN_0097E910.cpp
// FUNCTION: 0x0097E910
void GFxASCharacter::OnFocus(FocusEventType event, GFxASCharacter *oldOrNewFocusCh, GFxFocusMovedType)
{
    GASValue handler;
    GASEnvironment *penv = GetASEnvironment();
    if (!penv)
        return;
    GASString name = penv->GetBuiltin(event == SetFocus ? GASBuiltin_onSetFocus : GASBuiltin_onKillFocus);
    if (GetMemberRaw(penv->GetSC(), name, &handler))
    {
        GASFunctionRef func = handler.ToFunction(NULL);
        if (!func.IsNull())
        {
            if (oldOrNewFocusCh)
                penv->Push(GASValue(oldOrNewFocusCh));
            else
                penv->Push(GASValue::NULLTYPE);
            GASValue result;
            func.Invoke(GASFnCall(&result, GASValue(this), penv, 1, penv->GetTopIndex()));
            penv->Drop1();
        }
    }
}

typedef GTL::ghash<GFxEventId, GTL::garray<GASValue>, GFxEventIdHashFunctor> EventHandlersHash;

// GASStringHash<SByte> (GASGlobalContext::StandardMemberMap's type): inserts a
// key and value with their hash.
// FUNCTION: 0x0097EB00 std::ghash_set::add
template void GASStringHash<SByte>::container::add<GTL::ghash_node<GASString, SByte, GASStringHashFunctor>::node_ref>(
    const GTL::ghash_node<GASString, SByte, GASStringHashFunctor>::node_ref &, size_t);

// FUNCTION: 0x0097ECC0 std::ghashset_entry<GFxEventId>::ghashset_entry

// FUNCTION: 0x0097F2A0 std::ghash_set<GFxEventId>::clear

// Registers the built-in property names (flagged standard members, and case
// insensitive where the table says so) with their member constants.
// FUNCTION: 0x0097F310
void GFxASCharacter::InitStandardMembers(GASGlobalContext *pcontext)
{
    GASStringManager *strings = pcontext->GetStringManager();
    pcontext->StandardMemberMap.resize(M_StandardMemberCount);
    for (const Record *member = g_gfxStandardMemberTable; member->text; ++member)
    {
        GASString name = strings->CreateConstString(member->text, gfc_strlen(member->text),
                                                    GASString::Flag_StandardMember |
                                                        (member->flag ? GASString::Flag_CaseInsensitive : 0));
        SByte id = member->value;
        pcontext->StandardMemberMap.add(name, id);
    }
}

// FUNCTION: 0x0097F3F0 std::ghash_set<GFxEventId>::set_raw_capacity

// FUNCTION: 0x0097F5A0 std::ghash_set::add
template void EventHandlersHash::container::add<
    GTL::ghash_node<GFxEventId, GTL::garray<GASValue>, GFxEventIdHashFunctor>::node_ref>(
    const GTL::ghash_node<GFxEventId, GTL::garray<GASValue>, GFxEventIdHashFunctor>::node_ref &, size_t);

// Folded with GASObject::SetMember (0x0099AE10): the same body through the
// same vftable slot.
bool GFxASCharacter::SetMember(GASEnvironment *penv, const GASValue &name, const GASValue &val,
                               const GASPropFlags &flags)
{
    return SetMember(penv, name.ToString(penv), val, flags);
}

// Folded with GASObject::GetMember (0x0099AE60): the same body through the
// same vftable slot.
bool GFxASCharacter::GetMember(GASEnvironment *penv, const GASValue &name, GASValue *val)
{
    return GetMember(penv, name.ToString(penv), val);
}

// FUNCTION: 0x0097F850
GFxASCharacter::~GFxASCharacter()
{
    if (pNameHandle)
        pNameHandle->ReleaseCharacter();
    if (pGeomData)
        delete pGeomData;
}

// FUNCTION: 0x0097FA10
void GFxASCharacter::CloneInternalData(const GFxASCharacter *src)
{
    if (src->pGeomData)
        SetGeomData(*src->pGeomData);
    EventHandlers = src->EventHandlers;
}

// FUNCTION: 0x0091FC80 GFxASCharacter::IsUsedAsMask
// FUNCTION: 0x0097AFA0 GFxASCharacter::SetEnabledFlag
// FUNCTION: 0x0097AFC0 GFxASCharacter::SetTabEnabledFlag
// FUNCTION: 0x0097AFF0 GFxASCharacter::SetUseHandCursorFlag
// FUNCTION: 0x0097DF10 std::ghash_set<std::ghash_node<GFxEventId,std::garray<GASValue>,GFxEventIdHashFunctor>,std::ghash_node<GFxEventId,std::garray<GASValue>,GFxEventIdHashFunctor>::node_hashf,std::ghash_node<GFxEventId,std::garray<GASValue>,GFxEventIdHashFunctor>::node_althashf,std::ghashset_entry<std::ghash_node<GFxEventId,std::garray<GASValue>,GFxEventIdHashFunctor>,std::ghash_node<GFxEventId,std::garray<GASValue>,GFxEventIdHashFunctor>::node_hashf> >::begin
// FUNCTION: 0x0097EC80 std::ghashset_entry<std::ghash_node<GFxEventId,std::garray<GASValue>,GFxEventIdHashFunctor>,std::ghash_node<GFxEventId,std::garray<GASValue>,GFxEventIdHashFunctor>::node_hashf>::ghashset_entry<std::ghash_node<GFxEventId,std::garray<GASValue>,GFxEventIdHashFunctor>,std::ghash_node<GFxEventId,std::garray<GASValue>,GFxEventIdHashFunctor>::node_hashf>
// FUNCTION: 0x0097F560 std::ghash_set<std::ghash_node<GFxEventId,std::garray<GASValue>,GFxEventIdHashFunctor>,std::ghash_node<GFxEventId,std::garray<GASValue>,GFxEventIdHashFunctor>::node_hashf,std::ghash_node<GFxEventId,std::garray<GASValue>,GFxEventIdHashFunctor>::node_althashf,std::ghashset_entry<std::ghash_node<GFxEventId,std::garray<GASValue>,GFxEventIdHashFunctor>,std::ghash_node<GFxEventId,std::garray<GASValue>,GFxEventIdHashFunctor>::node_hashf> >::check_expand
// FUNCTION: 0x0097F8D0 std::ghash_set<std::ghash_node<GFxEventId,std::garray<GASValue>,GFxEventIdHashFunctor>,std::ghash_node<GFxEventId,std::garray<GASValue>,GFxEventIdHashFunctor>::node_hashf,std::ghash_node<GFxEventId,std::garray<GASValue>,GFxEventIdHashFunctor>::node_althashf,std::ghashset_entry<std::ghash_node<GFxEventId,std::garray<GASValue>,GFxEventIdHashFunctor>,std::ghash_node<GFxEventId,std::garray<GASValue>,GFxEventIdHashFunctor>::node_hashf> >::operator=

// FUNCTION: 0x0097C210
void GFxASCharacter::SetGeomData(const GeomDataType &gd)
{
    if (pGeomData)
        *pGeomData = gd;
    else
        pGeomData = new GeomDataType(gd);
}

// Key events are registered by type only: the handler table's key for an event.
static inline GFxEventId HandlerKey(const GFxEventId &id)
{
    if (id.Id == GFxEventId::Event_KeyDown || id.Id == GFxEventId::Event_KeyUp)
        return GFxEventId(id.Id);
    return id;
}

// FUNCTION: 0x0097DF70
bool GFxASCharacter::HasEventHandler(const GFxEventId &id) const
{
    return EventHandlers.get(HandlerKey(id)) != 0;
}

// Appends a handler to the event's list, starting the list when there is none.
// FUNCTION: 0x0097F960 std::ghash_set<std::ghash_node<GFxEventId,std::garray<GASValue>,GFxEventIdHashFunctor> >::set
// FUNCTION: 0x0097FB10
void GFxASCharacter::SetSingleEventHandler(const GFxEventId &id, const GASValue &method)
{
    EventsArray *handlers = EventHandlers.get(HandlerKey(id));
    if (!handlers)
    {
        EventsArray list;
        list.push_back(method);
        EventHandlers.set(id, list);
    }
    else
        handlers->push_back(method);
}

// One handler for several events: registered for each event bit separately.
// FUNCTION: 0x0097FC40
void GFxASCharacter::SetEventHandlers(const GFxEventId &id, const GASValue &method)
{
    UInt count = id.GetEventsCount();
    if (count == 1)
    {
        SetSingleEventHandler(id, method);
        return;
    }
    for (UInt i = 0, mask = 1; i < count; mask <<= 1)
    {
        if (id.Id & mask)
        {
            ++i;
            GFxEventId single(id);
            single.Id = mask;
            SetSingleEventHandler(single, method);
        }
    }
}

// FUNCTION: 0x0097B5D0
void GFxASCharacter::SetProtoToPrototypeOf(GASObjectInterface *psrcObj)
{
    GASValue prototype;
    GASStringContext *psc = GetASEnvironment()->GetSC();
    if (psrcObj->GetMemberRaw(psc, psc->GetBuiltin(GASBuiltin_prototype), &prototype))
        Set__proto__(psc, prototype.ToObject(NULL));
}

// FUNCTION: 0x0097F7A0
GFxASCharacter::GFxASCharacter(GFxMovieDefImpl *pbindingDefImpl, GFxASCharacter *pparent, GFxResourceId id)
    : GFxCharacter(pparent, id), pDefImpl(pbindingDefImpl), TabIndex(0), pGeomData(0)
{
    StateChangeFlags = 0;
    RollOverCnt = 0;
    pDisplayCallback = 0;
    DisplayCallbackUserPtr = 0;
    BlendMode = GRenderer::Blend_None;
    CreateFrame = 0;
    Flags = 0x5011;
}

Record g_gfxStandardMemberTable[] = {{"_x", 0, true},
                                     {"_y", 1, true},
                                     {"_xscale", 2, true},
                                     {"_yscale", 3, true},
                                     {"_currentframe", 4, true},
                                     {"_totalframes", 5, true},
                                     {"_alpha", 6, true},
                                     {"_visible", 7, true},
                                     {"_width", 8, true},
                                     {"_height", 9, true},
                                     {"_rotation", 10, true},
                                     {"_target", 11, true},
                                     {"_framesloaded", 12, true},
                                     {"_name", 13, true},
                                     {"_droptarget", 14, true},
                                     {"_url", 15, true},
                                     {"_highquality", 16, true},
                                     {"_focusrect", 17, true},
                                     {"_soundbuftime", 18, true},
                                     {"_quality", 19, true},
                                     {"_xmouse", 20, true},
                                     {"_ymouse", 21, true},
                                     {"_parent", 22, false},
                                     {"blendMode", 23, false},
                                     {"cacheAsBitmap", 24, false},
                                     {"filters", 25, false},
                                     {"enabled", 26, false},
                                     {"trackAsMenu", 27, false},
                                     {"_lockroot", 28, false},
                                     {"tabEnabled", 29, false},
                                     {"tabIndex", 30, false},
                                     {"useHandCursor", 31, false},
                                     {"menu", 32, false},
                                     {"focusEnabled", 33, false},
                                     {"tabChildren", 34, false},
                                     {"transform", 35, false},
                                     {"scale9Grid", 36, false},
                                     {"hitArea", 37, false},
                                     {"text", 38, false},
                                     {"textWidth", 39, false},
                                     {"textHeight", 40, false},
                                     {"textColor", 41, false},
                                     {"length", 42, false},
                                     {"html", 43, false},
                                     {"htmlText", 44, false},
                                     {"styleSheet", 45, false},
                                     {"autoSize", 46, false},
                                     {"wordWrap", 47, false},
                                     {"multiline", 48, false},
                                     {"border", 49, false},
                                     {"variable", 50, false},
                                     {"selectable", 51, false},
                                     {"embedFonts", 52, false},
                                     {"antiAliasType", 53, false},
                                     {"hscroll", 54, false},
                                     {"scroll", 55, false},
                                     {"maxscroll", 56, false},
                                     {"maxhscroll", 57, false},
                                     {"background", 58, false},
                                     {"backgroundColor", 59, false},
                                     {"borderColor", 60, false},
                                     {"bottomScroll", 61, false},
                                     {"type", 62, false},
                                     {"maxChars", 63, false},
                                     {"condenseWhite", 64, false},
                                     {"mouseWheelEnabled", 65, false},
                                     {"password", 66, false},
                                     {"shadowStyle", 67, false},
                                     {"shadowColor", 68, false},
                                     {"hitTestDisable", 69, false},
                                     {"noTranslate", 70, false},
                                     {"caretIndex", 71, false},
                                     {"numLines", 72, false},
                                     {"verticalAutoSize", 73, false},
                                     {"fontScaleFactor", 74, false},
                                     {"verticalAlign", 75, false},
                                     {"textAutoSize", 76, false},
                                     {"useRichTextClipboard", 77, false},
                                     {"alwaysShowSelection", 78, false},
                                     {"selectionBeginIndex", 79, false},
                                     {"selectionEndIndex", 80, false},
                                     {"selectionBkgColor", 81, false},
                                     {"selectionTextColor", 82, false},
                                     {"inactiveSelectionBkgColor", 83, false},
                                     {"inactiveSelectionTextColor", 84, false},
                                     {"noAutoSelection", 85, false},
                                     {"disableIME", 86, false},
                                     {"topmostLevel", 87, false},
                                     {"noAdvance", 88, false},
                                     {"autoFit", 89, false},
                                     {"blurX", 90, false},
                                     {"blurY", 91, false},
                                     {"blurStrength", 92, false},
                                     {"outline", 93, false},
                                     {"shadowAlpha", 94, false},
                                     {"shadowAngle", 95, false},
                                     {"shadowBlurX", 96, false},
                                     {"shadowBlurY", 97, false},
                                     {"shadowDistance", 98, false},
                                     {"shadowHideObject", 99, false},
                                     {"shadowKnockOut", 100, false},
                                     {"shadowQuality", 101, false},
                                     {"shadowStrength", 102, false},
                                     {"shadowOutline", 103, false},
                                     {"$version", 104, false},
                                     {0, -1, false}};
