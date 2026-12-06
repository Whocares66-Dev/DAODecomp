// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxCharacter.h"
#include "gfx/GFxAction.h"
#include "gfx/GFxNumber.h"
#include "gfx/GFxStandardMemberTable.h"
#include "gfx/GFxSprite.h"
#include <math.h>
#include "gfx/GFxMovieDef.h"
#include "gfx/GFxASString.h"
#include "gfx/GMemory.h"
#include "gfx/GFxEvent.h"
#include "gfx/GFxCharacterDef.h"

const char *g_gfxBlendModeNames[15] = {"normal",  "normal", "layer",      "multiply", "screen",
                                       "lighten", "darken", "difference", "add",      "subtract",
                                       "invert",  "alpha",  "erase",      "overlay",  "hardlight"};

#include "gfx/GFxPlayerImpl.h"

// FUNCTION: 0x0097AFA0 GFxASCharacter::SetEnabledFlag

// FUNCTION: 0x0097AFC0 GFxASCharacter::SetTabEnabledFlag

// FUNCTION: 0x0097AFF0 GFxASCharacter::SetUseHandCursorFlag

// Marks the owning movie root dirty.
// FUNCTION: 0x0097B020
void GFxCharacter::SetDirtyFlag()
{
    GetMovieRoot()->SetDirtyFlag();
}

// FUNCTION: 0x0097B030
const GASString &GFxCharacter::GetName() const
{
    return GetASEnvironment()->GetBuiltin(GASBuiltin_empty_);
}

// FUNCTION: 0x0097B040
void GFxCharacter::GetWorldMatrix(Matrix *matrix) const
{
    if (pParent)
    {
        pParent->GetWorldMatrix(matrix);
        matrix->Prepend(GetMatrix());
    }
    else
    {
        *matrix = GetMatrix();
    }
}

// From src/ThirdParty_Scaleform/0x0097B090_FUN_0097B090.cpp
// FUNCTION: 0x0097B090
void GFxCharacter::GetLevelMatrix(Matrix *pm) const
{
    GASSERT(pm);
    if (pParent)
    {
        pParent->GetLevelMatrix(pm);
        pm->Prepend(GetMatrix());
    }
    else
    {
        *pm = Matrix();
    }
}

// FUNCTION: 0x0097B100
void GFxCharacter::GetWorldCxform(Cxform *pcxform) const
{
    if (pParent)
    {
        pParent->GetWorldCxform(pcxform);
        pcxform->Concatenate(ColorTransform);
    }
    else
    {
        *pcxform = ColorTransform;
    }
}

// From src/ThirdParty_Scaleform/0x0097B140_FUN_0097B140.cpp
// FUNCTION: 0x0097B140
GRenderer::BlendType GFxCharacter::GetActiveBlendMode() const
{
    GRenderer::BlendType blend = GRenderer::Blend_None;
    const GFxCharacter *pchar = this;
    while (pchar)
    {
        blend = pchar->GetBlendMode();
        if (blend > GRenderer::Blend_Layer)
            return blend;
        pchar = pchar->GetParent();
    }
    return blend;
}

// FUNCTION: 0x0097B170
UInt GFxCharacter::GetVersion() const
{
    return GetResourceMovieDef()->GetVersion();
}

// FUNCTION: 0x0097B180
GASEnvironment *GFxCharacter::GetASEnvironment()
{
    GFxASCharacter *parent = GetParent();
    while (parent && !parent->GASObjectInterface::IsSprite())
        parent = parent->GetParent();
    if (!parent)
        return 0;
    return parent->GASObjectInterface::ToSprite()->GetASEnvironment();
}

// FUNCTION: 0x0097B1D0
const GASEnvironment *GFxCharacter::GetASEnvironment() const
{
    return const_cast<GFxCharacter *>(this)->GetASEnvironment();
}

// FUNCTION: 0x0097B1E0
bool GFxCharacter::IsVerboseAction() const
{
    return GetMovieRoot()->VerboseAction;
}

// FUNCTION: 0x0097B1F0
bool GFxCharacter::IsVerboseActionErrors() const
{
    return !GetMovieRoot()->SuppressActionErrors;
}

// FUNCTION: 0x0097B210
GFxASCharacter *GFxCharacter::ToASCharacter()
{
    return IsASCharacter() ? static_cast<GFxASCharacter *>(this) : NULL;
}

// FUNCTION: 0x0097B240
void GFxCharacter::OnEventUnload()
{
    if (IsTopmostLevelFlagSet())
        GetMovieRoot()->RemoveTopmostLevelCharacter(this);
    OnEvent(GFxEventId::Event_Unload);
}

// From src/ThirdParty_Scaleform/0x0097B2A0_FUN_0097B2A0.cpp
// FUNCTION: 0x0097B2A0
int GFxCharacter::CheckPointTestCache(Float x, Float y) const
{
    if ((Flags & 0x0c) != 0 && x == PointTestX && y == PointTestY)
        return 1;
    return 0;
}

// Remembers the last point hit-tested and its result.
// FUNCTION: 0x0097B2E0
void GFxCharacter::SetPointTestCache(Float x, Float y, bool hit)
{
    PointTestX = x;
    Flags = UInt8((Flags & ~0x0C) | (hit ? 0x08 : 0x04));
    PointTestY = y;
}

typedef GTL::ghash<GFxEventId, GTL::garray<GASValue>, GFxEventIdHashFunctor>::container::const_iterator
    EventHandlerIterator;

// FUNCTION: 0x0097B310
void GFxCharacter::InvalidatePointTestCache()
{
    Flags &= ~0x0C;
}

// FUNCTION: 0x0097B320
GFxCharacterHandle::~GFxCharacterHandle()
{
}

typedef GTL::ghash<GFxEventId, GTL::garray<GASValue>, GFxEventIdHashFunctor>::container EventHandlersContainer;

// Shared ICF stub (0x0097B350).
// FUNCTION: 0x0097B350
void GFxCharacterHandle::ReleaseCharacter()
{
    pCharacter = 0;
}

// FUNCTION: 0x0097B360
GFxASCharacter *GFxCharacterHandle::ResolveCharacter(GFxMovieRoot *proot) const
{
    if (pCharacter)
        return pCharacter;
    return proot->FindTarget(NamePath);
}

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

// FUNCTION: 0x0097B5A0
void GFxASCharacter::RemoveDisplayObject()
{
    if (pParent)
    {
        GFxSprite *target = pParent->ToSprite();
        if (target)
            target->RemoveDisplayObject(GetDepth(), GetId());
    }
}

extern const char *g_gfxBlendModeNames[15];

// Appends a handler to the event's list, starting the list when there is none.
// FUNCTION: 0x0097F960 std::ghash_set<std::ghash_node<GFxEventId,std::garray<GASValue>,GFxEventIdHashFunctor> >::set
// FUNCTION: 0x0097B5D0
void GFxASCharacter::SetProtoToPrototypeOf(GASObjectInterface *psrcObj)
{
    GASValue prototype;
    GASStringContext *psc = GetASEnvironment()->GetSC();
    if (psrcObj->GetMemberRaw(psc, psc->GetBuiltin(GASBuiltin_prototype), &prototype))
        Set__proto__(psc, prototype.ToObject(NULL));
}

extern "C" void _ReadWriteBarrier(void);

struct GFxKeyMapEntry
{
    UInt Next;
    UInt Flags;
    UInt Value;
    SInt16 Extra;
    SInt16 Pad;
    int Pad2[4];
};

struct GFxKeyMapHeader
{
    int Count;
    UInt Mask;
    GFxKeyMapEntry Entries[1];
};

struct GFxKeyMapKey
{
    UInt Flags;
    UInt Reserved;
    UInt Extra;
};

struct GFxKeyMapTable
{
    GFxKeyMapHeader *Header;
    UInt Find(GFxKeyMapKey **key, UInt index);
};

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

// FUNCTION: 0x0097B680
bool GFxGenericCharacter::PointTestLocal(const GPointF &point, UInt8 hitTestMask) const
{
    return pDef->DefPointTestLocal(point, (hitTestMask & 1) != 0, this);
}

// FUNCTION: 0x0097B6A0 GBitsUtil::Cardinality<unsigned long>

typedef GTL::ghash<GFxEventId, GTL::garray<GASValue>, GFxEventIdHashFunctor> EventHandlersHash;

// FUNCTION: 0x0097B700
GFxCharacter::GFxCharacter(GFxASCharacter *parent, GFxResourceId id)
    : Id(id), Depth(-1), Ratio(0.0f), pParent(parent), ClipDepth(0), Flags(0)
{
}

// FUNCTION: 0x0097B760 GFxLogBase<GFxCharacter>::`scalar deleting destructor'

// FUNCTION: 0x0097B780
GFxCharacter::~GFxCharacter() throw()
{
}

// FUNCTION: 0x0097B7A0
GFxScale9GridInfo *GFxCharacter::GetScale9GridInfo(Float pixelScale) const
{
    Matrix matrix(Matrix_1);
    GFxCharacter *parent = pParentChar;
    while (parent)
    {
        if (parent->GetScale9Grid())
            break;
        matrix.Append(parent->GetMatrix());
        parent = parent->pParentChar;
    }
    if (!parent)
        return 0;

    Matrix identity;
    const GRectF bounds = parent->GetRectBounds(identity);
    return new GFxScale9GridInfo(parent->GetScale9Grid(), parent->GetMatrix(), matrix, pixelScale, bounds);
}

// Key events are registered by type only: the handler table's key for an event.
static inline GFxEventId HandlerKey(const GFxEventId &id)
{
    if (id.Id == GFxEventId::Event_KeyDown || id.Id == GFxEventId::Event_KeyUp)
        return GFxEventId(id.Id);
    return id;
}

// FUNCTION: 0x0097B880
GFxCharacterHandle::GFxCharacterHandle(const GASString &name, GFxASCharacter *parent, GFxASCharacter *character)
    : Name(name), NamePath(name.GetManager()->CreateEmptyString())
{
    pCharacter = character;
    RefCount = 1;
    GFxString path;
    if (parent)
    {
        parent->GetAbsolutePath(&path);
        path += ".";
    }
    path += Name.ToCStr();
    NamePath = name.GetManager()->CreateString(path);
}

// FUNCTION: 0x0097B950
void GFxCharacterHandle::ChangeName(const GASString &name, GFxASCharacter *parent)
{
    Name = name;
    GFxString path;
    if (parent)
    {
        parent->GetAbsolutePath(&path);
        path += ".";
    }
    path += Name.ToCStr();
    NamePath = name.GetManager()->CreateString(path);
}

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

// FUNCTION: 0x0097BE70
GFxGenericCharacter::GFxGenericCharacter(GFxCharacterDef *pdef, GFxASCharacter *pparent, GFxResourceId id)
    : GFxCharacter(pparent, id)
{
    pDef = pdef;
}

// Empty in the exe: folded with the other two-argument no-op virtuals at
// 0x00738C90.
void GFxCharacterDef::Display(GFxDisplayContext &, GFxCharacter *)
{
}

// FUNCTION: 0x0097BEB0
void GFxGenericCharacter::Display(GFxDisplayContext &context)
{
    pDef->Display(context, this);
}

// === FROM GFxGenericCharacter.cpp ===

static __forceinline GFxSprite *GetHitAreaHolder(GFxSprite *sprite)
{
    return reinterpret_cast<GFxSprite *const *>(sprite)[0x1C0 / sizeof(GFxSprite *)];
}

// From src/ThirdParty_Scaleform/0x0097BEE0_FUN_0097BEE0.cpp
// FUNCTION: 0x0097BEE0
GFxASCharacter *GFxGenericCharacter::GetTopMostMouseEntity(const GPointF &pt, bool testAll,
                                                           const GFxASCharacter *ignoreMC)
{
    if (!GetVisible())
        return 0;
    Matrix m = GetMatrix();
    GPointF p;
    m.TransformByInverse(&p, pt);
    if ((GetClipDepth() == 0) && pDef->DefPointTestLocal(p, true, this))
    {
        GFxASCharacter *cur = GetParent();
        while (cur)
        {
            if (static_cast<GASObjectInterface *>(cur)->GetObjectType() != GASObjectInterface::Object_Sprite)
                return 0;
            GFxSprite *sprite = static_cast<GFxSprite *>(cur);
            if ((testAll || sprite->ActsAsButton() ||
                 (GetHitAreaHolder(sprite) && GetHitAreaHolder(sprite)->ActsAsButton())) &&
                (!ignoreMC || ignoreMC != cur))
                return cur;
            cur = cur->GetParent();
        }
    }
    return 0;
}

// FUNCTION: 0x0097BFC0 std::ghash_set::const_iterator::operator++
template void EventHandlerIterator::operator++();

// FUNCTION: 0x0097C010 find_index_core

// FUNCTION: 0x0097C0A0 std::ghash_set<std::ghash_node<GASString,char,GASStringHashFunctor>,std::ghash_node<GASString,char,GASStringHashFunctor>::node_hashf,std::ghash_node<GASString,char,GASStringHashFunctor>::node_althashf,std::ghashset_entry<std::ghash_node<GASString,char,GASStringHashFunctor>,std::ghash_node<GASString,char,GASStringHashFunctor>::node_hashf> >::find_index_core<GASString>

// FUNCTION: 0x0097C110 std::ghash_set<std::ghash_node<GASString,char,GASStringHashFunctor>,std::ghash_node<GASString,char,GASStringHashFunctor>::node_hashf,std::ghash_node<GASString,char,GASStringHashFunctor>::node_althashf,std::ghashset_entry<std::ghash_node<GASString,char,GASStringHashFunctor>,std::ghash_node<GASString,char,GASStringHashFunctor>::node_hashf> >::find_index_core<GASString::NoCaseKey>

#pragma intrinsic(_ReadWriteBarrier)

// FUNCTION: 0x0097C1B0
GFxLog *GFxCharacter::GetLog() const
{
    return GetMovieRoot()->GetCachedLog();
}

// FUNCTION: 0x0097C1C0
void GFxASCharacter::OnEventUnload()
{
    GFxCharacter::OnEventUnload();
    GFxMovieRoot *root = GetMovieRoot();
    if (root && root->IsFocused(this))
        root->ResetFocus();
}

// FUNCTION: 0x0097C210
void GFxASCharacter::SetGeomData(const GeomDataType &gd)
{
    if (pGeomData)
        *pGeomData = gd;
    else
        pGeomData = new GeomDataType(gd);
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

// Retrieves a standard ActionScript character property, including paths and
// local mouse coordinates.
// From src/ThirdParty_Scaleform/0x0097D1E0_FUN_0097D1E0.cpp
// FUNCTION: 0x0097D1E0
bool GFxASCharacter::GetStandardMember(StandardMember member, GASValue *val, bool opcodeFlag) const
{
    if (opcodeFlag && (member < M_x || member > M_ymouse))
    {
        GetASEnvironment()->LogScriptError("Invalid GetProperty query, property number %d\n", member);
        return false;
    }
    if (member == M_InvalidMember || member > M_useHandCursor || !(GetStandardMemberBitMask() & (1u << member)))
        return false;

    switch (member)
    {
    case M_x: {
        GeomDataType geomData;
        val->SetNumber(TwipsToPixels(Double(GetGeomData(geomData).X)));
        return true;
    }
    case M_y: {
        GeomDataType geomData;
        val->SetNumber(TwipsToPixels(Double(GetGeomData(geomData).Y)));
        return true;
    }
    case M_xscale: {
        GeomDataType geomData;
        val->SetNumber(GetGeomData(geomData).XScale);
        return true;
    }
    case M_yscale: {
        GeomDataType geomData;
        val->SetNumber(GetGeomData(geomData).YScale);
        return true;
    }
    case M_width: {
        GRectF bounds = GetBounds(Matrix_1);
        val->SetNumber(TwipsToPixels(floor(Double(Float(bounds.Right - bounds.Left)))));
        return true;
    }
    case M_height: {
        GRectF bounds = GetBounds(Matrix_1);
        val->SetNumber(TwipsToPixels(floor(Double(Float(bounds.Bottom - bounds.Top)))));
        return true;
    }
    case M_rotation: {
        GeomDataType geomData;
        val->SetNumber(GetGeomData(geomData).Rotation);
        return true;
    }
    case M_alpha:
        val->SetNumber(ColorTransform.M_[3][0] * 100.0);
        return true;
    case M_visible:
        val->SetBool(GetVisible());
        return true;
    case M_blendMode:
        val->SetString(GetASEnvironment()->CreateString(g_gfxBlendModeNames[GetBlendMode()]));
        return true;
    case M_name:
        val->SetString(GetName());
        return true;
    case M_enabled:
        val->SetBool(GetEnabled());
        return true;
    case M_trackAsMenu:
        val->SetBool(GetTrackAsMenu());
        return true;
    case M_target: {
        GFxString path;
        GPtr<GFxASCharacter> root = GetASRootMovie();
        const GFxASCharacter *p = this;
        do
        {
            if (p == root)
                break;
            path.Insert(p->GetName().ToCStr(), 0);
            path.Insert("/", 0);
            p = p->pParent;
        } while (p);
        val->SetString(GetASEnvironment()->CreateString(path));
        return true;
    }
    case M_parent:
        if (pParent)
        {
            val->SetAsCharacter(pParent);
        }
        else
        {
            val->SetUndefined();
        }
        return true;
    case M_droptarget: {
        val->SetUndefined();
        GFxMovieRoot *movie = GetASEnvironment()->GetMovieRoot();
        GPointF mousePos = movie->GetMouseState(0)->GetLastPosition();
        GFxASCharacter *p = movie->GetTopMostEntity(mousePos, true, this);
        GFxString path;
        GPtr<GFxASCharacter> root = GetASRootMovie();
        for (; p && p != root; p = p->pParent)
        {
            path.Insert(p->GetName().ToCStr(), 0);
            path.Insert("/", 0);
        }
        val->SetString(GetASEnvironment()->CreateString(path));
        return true;
    }
    case M_url: {
        GFxString urlStr(GetResourceMovieDef()->GetFileURL());
        GFxString escaped;
        for (UPInt i = 0, n = urlStr.GetSize(); i < n; ++i)
        {
            if (urlStr[i] == '\\')
                urlStr[i] = '/';
        }
        GASGlobalContext::EscapePath(urlStr.ToCStr(), urlStr.GetSize(), &escaped);
        val->SetString(GetASEnvironment()->CreateString(escaped));
        return true;
    }
    case M_highquality:
        val->SetBool(true);
        return true;
    case M_quality:
        val->SetString(GetASEnvironment()->CreateString("HIGH"));
        return true;
    case M_focusrect:
        if (IsFocusRectFlagDefined())
            val->SetBool(IsFocusRectFlagTrue());
        else
            val->SetNull();
        return true;
    case M_soundbuftime:
        val->SetNumber(0.0);
        return true;
    case M_xmouse: {
        GPointF mousePos = GetMovieRoot()->GetMouseState(0)->GetLastPosition();
        GPointF localPos;
        Matrix m = GetWorldMatrix();
        m.TransformByInverse(&localPos, mousePos);
        val->SetNumber(TwipsToPixels(floor(Double(localPos.x) + 0.5)));
        return true;
    }
    case M_ymouse: {
        GPointF mousePos = GetMovieRoot()->GetMouseState(0)->GetLastPosition();
        GPointF localPos;
        Matrix m = GetWorldMatrix();
        m.TransformByInverse(&localPos, mousePos);
        val->SetNumber(TwipsToPixels(floor(Double(localPos.y) + 0.5)));
        return true;
    }
    case M_tabEnabled:
        if (IsTabEnabledFlagDefined())
            val->SetBool(IsTabEnabledFlagTrue());
        else
            val->SetUndefined();
        return true;
    case M_tabIndex:
        val->SetNumber(TabIndex);
        return true;
    case M_useHandCursor:
        if (IsUseHandCursorFlagDefined())
            val->SetBool(IsUseHandCursorFlagTrue());
        else
            return false;
        return true;
    default:
        return false;
    }
}

// Looks up a key in a bucket chain, comparing its tagged value and optional short payload.
// From src/ThirdParty_Scaleform/0x0097D960_FUN_0097D960.cpp
// FUNCTION: 0x0097D960
UInt GFxKeyMapTable::Find(GFxKeyMapKey **key, UInt index)
{
    UInt result = index;
    GFxKeyMapHeader *data = Header;
    GFxKeyMapEntry *entry = data->Entries + index;
    if (entry->Next != 0xfffffffe)
    {
        UInt mask = data->Mask;
        UInt value = entry->Value;
        if ((entry->Flags & 0x20000) != 0)
            value ^= (int)entry->Extra;
        if ((value & mask) == index)
        {
            for (;;)
            {
                value = entry->Value;
                if ((entry->Flags & 0x20000) != 0)
                    value ^= (int)entry->Extra;
                _ReadWriteBarrier();
                if ((value & mask) == index && entry->Flags == (*key)->Flags &&
                    ((entry->Flags & 0x20000) == 0 || entry->Extra == (SInt16)(*key)->Extra))
                    return result;
                result = entry->Next;
                if (result == 0xffffffff)
                    break;
                entry = data->Entries + result;
            }
        }
    }
    return (UInt)-1;
}

// FUNCTION: 0x0097DB20 GFxMovieRoot::GetDragState

// Transforms a point and searches the character's parent chain.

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

// === FROM GFxCharacter.cpp ===

// FUNCTION: 0x0097DF10 std::ghash_set<std::ghash_node<GFxEventId,std::garray<GASValue>,GFxEventIdHashFunctor>,std::ghash_node<GFxEventId,std::garray<GASValue>,GFxEventIdHashFunctor>::node_hashf,std::ghash_node<GFxEventId,std::garray<GASValue>,GFxEventIdHashFunctor>::node_althashf,std::ghashset_entry<std::ghash_node<GFxEventId,std::garray<GASValue>,GFxEventIdHashFunctor>,std::ghash_node<GFxEventId,std::garray<GASValue>,GFxEventIdHashFunctor>::node_hashf> >::begin

// FUNCTION: 0x0097DF50
const GASString &GFxASCharacter::GetName() const
{
    const GFxCharacterHandle *handle = const_cast<GFxASCharacter *>(this)->GetCharacterHandle();
    return handle ? handle->GetName() : GFxCharacter::GetName();
}

// FUNCTION: 0x0097DF70
bool GFxASCharacter::HasEventHandler(const GFxEventId &id) const
{
    return EventHandlers.get(HandlerKey(id)) != 0;
}

// Looks up the event's handlers and invokes each one with the character as its receiver.
// From src/ThirdParty_Scaleform/0x0097E030_FUN_0097E030.cpp
// FUNCTION: 0x0097E030
bool GFxASCharacter::InvokeEventHandler(GASEnvironment *penv, const GFxEventId &id)
{
    UInt32 keyBuf[sizeof(GFxEventId) / sizeof(UInt32)];
    GFxEventId &key = *reinterpret_cast<GFxEventId *>(keyBuf);
    UInt32 type = id.Id;
    if (type == GFxEventId::Event_KeyDown || type == GFxEventId::Event_KeyUp)
    {
        key.Id = type;
        key.WcharCode = 0;
        key.KeyCode = GFxKey::VoidSymbol;
        key.AsciiCode = 0;
        key.MouseIndex = 0xFF;
        key.RollOverCnt = 0;
        key.SpecialKeysState.States = 0;
    }
    else
    {
        key = id;
    }

    EventsArray *pevents = EventHandlers.get(key);
    if (pevents)
    {
        UPInt n = pevents->size();
        for (UPInt i = 0; i < n; ++i)
        {
            GASValue &fn = (*pevents)[i];
            GAS_Invoke(fn, 0, this, penv, 0, penv->GetTopIndex() + 1, 0);
        }
        return true;
    }
    return false;
}

// FUNCTION: 0x0097E140 GASStringHash::get_CaseInsensitive

// FUNCTION: 0x0097E1A0 std::ghash_set::set_raw_capacity

// FUNCTION: 0x0097E300 std::ghash_set<std::ghash_node<GASString,char,GASStringHashFunctor>,std::ghash_node<GASString,char,GASStringHashFunctor>::node_hashf,std::ghash_node<GASString,char,GASStringHashFunctor>::node_althashf,std::ghashset_entry<std::ghash_node<GASString,char,GASStringHashFunctor>,std::ghash_node<GASString,char,GASStringHashFunctor>::node_hashf> >::check_expand

// From src/ThirdParty_Scaleform/0x0097E340_FUN_0097E340.cpp
// FUNCTION: 0x0097E340
bool GFxASCharacter::ExecuteEvent(const GFxEventId &id)
{
    GPtr<GFxASCharacter> self = this;
    GASEnvironment *penv = GetASEnvironment();
    GPtr<GFxASCharacter> target = penv->GetTarget();

    if (id.Id == GFxEventId::Event_KeyDown || id.Id == GFxEventId::Event_KeyUp)
    {
        GFxMovieRoot *proot = penv->GetMovieRoot();
        if (proot)
            proot->pKeyboardState->UpdateListeners(id.KeyCode, id.AsciiCode, id.WcharCode);
    }

    int result = 0;
    GASValue val;
    if (HasEventHandler(id) && !id.RollOverCnt)
    {
        InvokeEventHandler(penv, id);
        result = 1;
    }

    GASString funcName = id.GetFunctionName(penv->GetSC());
    if (funcName.GetSize() > 0 && GetMemberRaw(penv->GetSC(), funcName, &val) && !val.IsNull())
    {
        if (penv->CheckExtensions())
        {
            UInt nargs = 0;
            bool ok = true;
            if (id.RollOverCnt)
            {
                GASFunctionRef fn = val.ToFunction(penv);
                if (!fn.IsNull() && fn->GetNumArgs() < 2)
                    ok = false;
            }
            if (ok)
            {
                ++result;
                if (penv->IsVerboseAction())
                    penv->LogAction("\n!!! ExecuteEvent started '%s' = %p\n", funcName.ToCStr(),
                                    val.ToFunction(penv).GetObjectPtr());
                if (id.Id == GFxEventId::Event_RollOver || id.Id == GFxEventId::Event_RollOut ||
                    id.Id == GFxEventId::Event_DragOver || id.Id == GFxEventId::Event_DragOut)
                {
                    penv->Push(GASValue(int(id.RollOverCnt)));
                    nargs = 1;
                }
                if (SInt8(id.MouseIndex) >= 0 || nargs > 0)
                {
                    penv->Push(GASValue(int(SInt8(id.MouseIndex))));
                    ++nargs;
                }
                GAS_Invoke(val, 0, this, penv, nargs, penv->GetTopIndex(), funcName.ToCStr());
                if (nargs > 0)
                    penv->Drop(nargs);
                if (penv->IsVerboseAction())
                    penv->LogAction("!!! ExecuteEvent finished '%s' = %p\n\n", funcName.ToCStr(),
                                    val.ToFunction(penv).GetObjectPtr());
            }
        }
        else if (!id.RollOverCnt)
        {
            ++result;
            if (penv->IsVerboseAction())
                penv->LogAction("\n!!! ExecuteEvent started '%s' = %p\n", funcName.ToCStr(),
                                val.ToFunction(penv).GetObjectPtr());
            GAS_Invoke0(val, 0, this, penv);
            if (penv->IsVerboseAction())
                penv->LogAction("!!! ExecuteEvent finished '%s' = %p\n\n", funcName.ToCStr(),
                                val.ToFunction(penv).GetObjectPtr());
        }
    }
    return result != 0;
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

// From src/ThirdParty_Scaleform/0x0097EAA0_FUN_0097EAA0.cpp
// FUNCTION: 0x0097EAA0 GASStringHash<char>::get_CaseCheck
bool (GASStringHash<SByte>::*EmitGASStringHashGetCaseCheck())(const GASString &, SByte *, bool) const
{
    return &GASStringHash<SByte>::get_CaseCheck;
}

// GASStringHash<SByte> (GASGlobalContext::StandardMemberMap's type): inserts a
// key and value with their hash.
// FUNCTION: 0x0097EB00 std::ghash_set::add

// FUNCTION: 0x0097EC80 std::ghashset_entry<std::ghash_node<GFxEventId,std::garray<GASValue>,GFxEventIdHashFunctor>,std::ghash_node<GFxEventId,std::garray<GASValue>,GFxEventIdHashFunctor>::node_hashf>::ghashset_entry<std::ghash_node<GFxEventId,std::garray<GASValue>,GFxEventIdHashFunctor>,std::ghash_node<GFxEventId,std::garray<GASValue>,GFxEventIdHashFunctor>::node_hashf>

// FUNCTION: 0x0097ECC0 std::ghashset_entry<GFxEventId>::ghashset_entry

// FUNCTION: 0x0097ED00
GFxASCharacter::StandardMember GFxASCharacter::GetStandardMemberConstant(const GASString &name) const
{
    SByte member = -1;
    GASString lowered(GetGC()->GetBuiltin(GASBuiltin_empty_));
    if (IsStandardMember(name, &lowered))
    {
        GASGlobalContext *context = GetGC();
        context->StandardMemberMap.get_CaseCheck(name, &member, lowered.GetSize() == 0);
    }
    return static_cast<StandardMember>(member);
}

// From src/ThirdParty_Scaleform/0x0097ED80_FUN_0097ED80.cpp
// FUNCTION: 0x0097ED80
GFxASCharacter *GFxASCharacter::CloneDisplayObject(const GASString &newname, SInt depth,
                                                   const GASObjectInterface *psource)
{
    GFxSprite *parent = GetParent()->ToSprite();
    if (parent && (UInt)depth <= 0x7EFFFFFD)
    {
        GTL::garray<GFxSwfEvent *> emptyEvents;
        GFxCharPosInfo pos(Id, depth, true, GetCxform(), true, GetMatrix(), GetRatio(), GetClipDepth(),
                           GRenderer::Blend_None);
        return parent->AddDisplayObject(pos, newname, emptyEvents, psource, true, GFC_MAX_UINT, false, 0, this)
            ->ToASCharacter();
    }
    return 0;
}

// From src/ThirdParty_Scaleform/0x0097EE60_FUN_0097EE60.cpp
// FUNCTION: 0x0097EE60
bool GFxASCharacter::DeleteMember(GASStringContext *psc, const GASString &name)
{
    if (IsStandardMember(name))
    {
        StandardMember member = GetStandardMemberConstant(name);
        if (member != M_InvalidMember && member <= M_SharedPropertyEnd && ((1 << member) & GetStandardMemberBitMask()))
        {
            if (member == M_useHandCursor)
            {
                UndefineUseHandCursorFlag();
                return true;
            }
            return false;
        }
    }
    GASObject *object = GetASObject();
    if (object)
    {
        GPtr<GASObject> keepAlive(object);
        if (static_cast<GASObjectInterface *>(object)->DeleteMember(psc, name))
            return true;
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

// === FROM GFxCharacterHandle.cpp ===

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

// FUNCTION: 0x0097F560 std::ghash_set<std::ghash_node<GFxEventId,std::garray<GASValue>,GFxEventIdHashFunctor>,std::ghash_node<GFxEventId,std::garray<GASValue>,GFxEventIdHashFunctor>::node_hashf,std::ghash_node<GFxEventId,std::garray<GASValue>,GFxEventIdHashFunctor>::node_althashf,std::ghashset_entry<std::ghash_node<GFxEventId,std::garray<GASValue>,GFxEventIdHashFunctor>,std::ghash_node<GFxEventId,std::garray<GASValue>,GFxEventIdHashFunctor>::node_hashf> >::check_expand

// FUNCTION: 0x0097F5A0 std::ghash_set::add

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

// FUNCTION: 0x0097F850
GFxASCharacter::~GFxASCharacter()
{
    if (pNameHandle)
        pNameHandle->ReleaseCharacter();
    if (pGeomData)
        delete pGeomData;
}

// FUNCTION: 0x0097F8D0 std::ghash_set<std::ghash_node<GFxEventId,std::garray<GASValue>,GFxEventIdHashFunctor>,std::ghash_node<GFxEventId,std::garray<GASValue>,GFxEventIdHashFunctor>::node_hashf,std::ghash_node<GFxEventId,std::garray<GASValue>,GFxEventIdHashFunctor>::node_althashf,std::ghashset_entry<std::ghash_node<GFxEventId,std::garray<GASValue>,GFxEventIdHashFunctor>,std::ghash_node<GFxEventId,std::garray<GASValue>,GFxEventIdHashFunctor>::node_hashf> >::operator=

// Forwards the stored value pair to its enclosing sprite when the embedded
// object resolves.
// From src/ThirdParty_Scaleform/0x0097B5A0_FUN_0097B5A0.cpp

// FUNCTION: 0x0097FA10
void GFxASCharacter::CloneInternalData(const GFxASCharacter *src)
{
    if (src->pGeomData)
        SetGeomData(*src->pGeomData);
    EventHandlers = src->EventHandlers;
}

// Copies state and transfers the referenced object from the source.
// From src/ThirdParty_Scaleform/0x0097FA40_FUN_0097FA40.cpp
// FUNCTION: 0x0097FA40
void GFxASCharacter::CopyPhysicalProperties(GFxASCharacter *poldChar)
{
    SetDepth(poldChar->GetDepth());
    SetCxform(poldChar->GetCxform());
    SetMatrix(poldChar->GetMatrix());
    EventHandlers = poldChar->EventHandlers;
    if (poldChar->pGeomData)
        SetGeomData(*poldChar->pGeomData);
    pNameHandle = poldChar->pNameHandle;
    poldChar->pNameHandle = 0;
    if (pNameHandle)
        pNameHandle->pCharacter = this;
}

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

// FUNCTION: 0x0097DA00 std::ghash_set<std::ghash_node<GASString,char,GASStringHashFunctor>,std::ghash_node<GASString,char,GASStringHashFunctor>::node_hashf,std::ghash_node<GASString,char,GASStringHashFunctor>::node_althashf,std::ghashset_entry<std::ghash_node<GASString,char,GASStringHashFunctor>,std::ghash_node<GASString,char,GASStringHashFunctor>::node_hashf> >::add<std::ghash_node<GASString,char,GASStringHashFunctor> >

// FUNCTION: 0x0097F170 std::ghash_set<std::ghash_node<GFxEventId,std::garray<GASValue>,GFxEventIdHashFunctor>,std::ghash_node<GFxEventId,std::garray<GASValue>,GFxEventIdHashFunctor>::node_hashf,std::ghash_node<GFxEventId,std::garray<GASValue>,GFxEventIdHashFunctor>::node_althashf,std::ghashset_entry<std::ghash_node<GFxEventId,std::garray<GASValue>,GFxEventIdHashFunctor>,std::ghash_node<GFxEventId,std::garray<GASValue>,GFxEventIdHashFunctor>::node_hashf> >::add<std::ghash_node<GFxEventId,std::garray<GASValue>,GFxEventIdHashFunctor> >
