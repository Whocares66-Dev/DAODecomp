// The original translation unit of the object 0x00456230..0x0045C6C0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#define FBICopyBackbufferToTarget(target) FBICopyBackbufferToTarget(target) throw()
#define FBICopyTargetToTarget(...) FBICopyTargetToTarget(__VA_ARGS__) throw()
// From src/Rendering/0x00458EB0_SetGraphicsDetailLevel.cpp
// Candidate for 0x00458EB0 SetGraphicsDetailLevel.

// MSVC 8's intrinsic declarations conflict with the Windows SDK prototypes.
#define _interlockedbittestandset msvc8_interlockedbittestandset
#define _interlockedbittestandreset msvc8_interlockedbittestandreset
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#include "Gff4/ListReader.h"
#include "Gff4/StructReader.h"
#include "Gff4/ImageView.h"
#include "Gff4/TemplateView.h" // verified class header (tools/adopt.py)

namespace Gff4
{
struct StructBuf
{
    int a, b, c, d;
};

ECBase::ECString __cdecl ReadWString(void *base, int fieldOffset);

} // namespace Gff4

#include "VC8StringOperations.h"
#include "Renderer/FrameBufferResource.h"
#include "Renderer/FBRenderTargetResource.h"

// The first derived field is at +0x2C in the resource constructors.
typedef char FrameBufferResourceSize[sizeof(Renderer::FrameBufferResource) == 0x2C ? 1 : -1];

#include <wchar.h>
#include "MaterialObjectRef.h"
#include "Multithreading/Mutex.h"
#include "FixedArray.h"
#include <windows.h>
#include "Multithreading/ScopedLock.h" // verified class header (tools/adopt.py)
#include "Graphics/RenderTarget.h"     // verified class header (tools/adopt.py)
#include "Graphics/GraphicsDriver.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "Renderer/FBEffectRequest.h" // verified class header (tools/adopt.py)
#include <vector>
#include "ECBase/ECString.h" // verified class header (tools/adopt.py)
#include "CClientOptions.h"
#include "Graphics/MaterialStateManager.h"
#include "Renderer/FrameBufferFilter.h"
#include "Renderer/FrameBufferEffect.h"
#include "WStringMap.h"
#include "Renderer/FrameBufferEffects.h"
#include "Renderer/Renderer.h"
#include "Eclipse/IGraphicsInternal.h"
#include "Graphics/ISceneInstance.h"
#include "Graphics/ICamera.h"

// From src/Rendering/0x004558F0_Renderer_LoadFrameBufferEffects.cpp

namespace Renderer
{
void __cdecl ProcessFBEffectRequests();

}

// From src/Rendering/0x00455980_Renderer_ParseFBEffectEvent.cpp
// Candidate for 0x00455980 Renderer::ParseFBEffectEvent.

int __cdecl _wcsicmp(const wchar_t *string1, const wchar_t *string2);

namespace Renderer
{
extern unsigned char g_readCinematicsElements;

}

// From src/Rendering/0x00455D50_Renderer_CacheFrameParameters.cpp
// Candidate for 0x00455D50 Renderer::CacheFrameParameters.

extern float g_sceneFocalPlane;

namespace Renderer
{
extern float g_effectDeltaTime;

void CacheFrameParameters();

} // namespace Renderer

// From src/Rendering/0x00455DA0_Renderer_SetRenderTarget.cpp
extern Multithreading::Mutex g_renderTargetMutex;

namespace Renderer
{
extern FixedArray<unsigned int> s_boundTargets; // 0x00C1E8D0: the target bound in each of the 5 slots

void SetRenderTarget(void *view, unsigned int slot);

static __forceinline Graphics::RenderTarget **SlotRef(unsigned int slot)
{
    Graphics::RenderTarget **p = &FixedArray<Graphics::RenderTarget *>::s_default;
    if (slot < s_boundTargets.Size())
    {
        p = (Graphics::RenderTarget **)&s_boundTargets.Data()[slot];
    }
    return p;
}

void SetRenderTarget(void *target, int slot);

void BindMainRenderTarget(unsigned char flag);

void *GetColorCurveTextureRef(void);

void __cdecl SetRenderTarget(void *view, unsigned int slot);

void __cdecl ClearAuxRenderTargets(void);

} // namespace Renderer

#include "Renderer/SubmissionQueueNULL.h"
#include "Renderer/IUmbraRenderer.h"
#include "Renderer/EclipseUmbraServices.h"
#include "Renderer/EclipseToolsetUmbraServices.h"
#include "Umbra/Library.h"
#include "Graphics/Texture.h"
#include "General/SafePointer.h"
#include "ECBase/ECDynArray.h"
#include "Renderer/FBVector4fResource.h"
#include "Renderer/FBFloat32Resource.h"
#include "Renderer/FBBackbufferResource.h"
#include "Renderer/FBEclipseResource.h"
#include "Renderer/FBTextureResource.h"
#include "Console/Console.h"
#include "Graphics/MaterialObjectInstance.h"
#include "Graphics/MaterialObjectManager.h"
#include "GraphicsStructures/Font.h"
#include "Renderer/MoviePlayerInternal.h"
#include "TexManager/TextureManager.h"
#include "EclipseGame.h"
#include "Renderer/ICameraInternal.h"
#include "Renderer/RenderContext.h"
#include "SpeedTree.h"
#include "Renderer/ShaderParameter.h"
#include "Graphics/MaterialManager.h"
#include "Physics/DebugLineBatch.h"
#include "Physics/PhysicsManager.h"
#include "Graphics/GraphicsCapabilitiesDriver.h"
#include "Gff4/ValueRef.h"
#include "Math/VectorUA4f.h"
#undef FindResource

namespace Renderer
{
void ReleaseRenderTargets(unsigned char release);

extern ECBase::ECDynArray<ECBase::ECString> s_loadedFBEffectFileNames;

bool IsFBEffectFileLoaded(ECBase::ECString *name);

void *__cdecl CreateFrameBufferResource(const wchar_t *name, int kind);

class ObjectNodeLightReference;

void *__cdecl GetViewState();

} // namespace Renderer

namespace Graphics
{
class MaterialPass;

}

extern Graphics::MaterialPass *g_lastAppliedMaterialPass;

extern unsigned char g_rendererSceneEnabled;

extern unsigned int g_multisampleRequest;

extern unsigned int g_multisampleLimit;

static __forceinline Graphics::RenderTarget **BoundSlot(unsigned i)
{
    if (!(i < Renderer::s_boundTargets.Size()))
    {
        return &FixedArray<Graphics::RenderTarget *>::s_default;
    }
    return reinterpret_cast<Graphics::RenderTarget **>(Renderer::s_boundTargets.Data()) + i;
}

static __forceinline void InitializeClearColor(Renderer::ClearColor &color)
{
    color.r = 0.0f;
    color.g = 0.0f;
    color.b = 0.0f;
    color.a = 1.0f;
}

#include "Math/PointUA4f.h"
#include "Gff4/Field.h"
#include <string>
#include <intrin.h>
#include <xmmintrin.h>

typedef std::wstring WideString;

namespace Gff4
{
void *ReadStringPtrAt(void *base, int offset);

__declspec(noinline) float ReadFloat(void *base, int fieldOffset);

} // namespace Gff4

#include "SmartData/Attribute.h"

template <> inline __declspec(noinline) float SmartData::Attribute<float>::Get() const throw()
{
    return this->value;
}

#include "AbilityGUIInfo.h"
#include "AbilityInstance.h"
#include "CCObject.h"
#include "CCreatureAttribute.h"
#include "CClientExoApp.h"
#include "Equipment.h"
#include "FilteredGroupedItemView.h"
#include "GUI/DragData.h"
#include "GUI/GUICommunityFeatures.h"
#include "GUI/GUIPaperdoll.h"
#include "GUI/GUIScreenshotInfo.h"
#include "GUI/HighlightInfo.h"
#include "GUI/TournamentScoreboardEntry.h"
#include "GUIISOEntry.h"
#include "ItemLocation.h"
#include "JournalEntry.h"
#include "LocString.h"
#include "Money.h"
#include "ObjectIDArrayIteratorImpl.h"
#include "PartyPickerEntry.h"
#include "PartyTactics.h"
#include "String/String.h"
#include "SmartData/ArrayMemberIteratorImpl.h"
#include "SmartData/ExternalStorage.h"
#include "SmartData/MapMemberIteratorImpl.h"
#include "SmartData/NullAttribute.h"
#include "SmartData/ObjectIDArrayMemberLookup.h"
#include "SmartData/PointerArrayMemberIteratorImpl.h"
#include "TlkString.h"
#include <new>
#include <string.h>

extern ECBase::ECString g_emptyString;

void __cdecl ParseBoolFromWString(void *text, bool *out);

void __cdecl FormatBoolToWString(bool *value, void *out);

namespace SmartData
{
template <class T> void StringToValue(const ECBase::ECString &text, T *value);

template <class T> void ValueToString(const T *value, void *out);

void ConvertBoolFromString(void *string, unsigned char *out);

void ConvertBoolToString(const unsigned char *value, void *outString);

typedef Attribute<ECBase::ECString> ECStringAttribute;

bool operator==(const ECStringAttribute &a, const ECStringAttribute &b);

} // namespace SmartData

typedef ECBase::ECHashMap<unsigned int, SmartData::IAttribute *, ECBase::ECHashParams<unsigned int> > AttributeMembers;

typedef SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::ExternalStorage>
    ExternalStringAttribute;

typedef SmartData::Attribute<short> ShortAttribute;

typedef SmartData::Attribute<int> IntAttribute;

typedef ECBase::ECDynArray<IntAttribute> IntArray;

typedef SmartData::Attribute<bool> BoolAttribute;

typedef SmartData::Attribute<TlkString> TlkAttribute;

typedef SmartData::Attribute<CCCreature *, SmartData::PointerMemberLookup> CreatureAttribute;

typedef SmartData::Attribute<unsigned int, ObjectIDMemberLookup> ObjectIDAttribute;

typedef SmartData::Attribute<unsigned int> UnsignedAttribute;

typedef SmartData::Attribute<float> FloatAttribute;

typedef SmartData::Attribute<ECBase::ECDynArray<UnsignedAttribute>, SmartData::IndexedMemberLookup>
    UnsignedAttributeArray;

typedef SmartData::Attribute<ECBase::ECDynArray<FloatAttribute>, SmartData::IndexedMemberLookup> FloatAttributeArray;

template __declspec(noinline) std::vector<FloatAttribute>::vector(const vector &);

template <>
__forceinline ECBase::ECDynArray<UnsignedAttribute>::ECDynArray(const ECDynArray &other)
    : std::vector<UnsignedAttribute>(other)
{
}

template <>
__forceinline ECBase::ECDynArray<FloatAttribute>::ECDynArray(const ECDynArray &other)
    : std::vector<FloatAttribute>(other)
{
}

template <> __forceinline ECBase::ECDynArray<UnsignedAttribute>::~ECDynArray()
{
}

template <> __forceinline ECBase::ECDynArray<FloatAttribute>::~ECDynArray()
{
}

typedef SmartData::Attribute<ECBase::ECDynArray<BoolAttribute>, SmartData::IndexedMemberLookup> BoolAttributeArray;

typedef SmartData::Attribute<ECBase::ECDynArray<ShortAttribute>, SmartData::IndexedMemberLookup> ShortAttributeArray;

typedef SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup> AbilityInstanceAttribute;

template <> bool ECBase::ECDynArray<IntAttribute>::operator!=(const ECDynArray &);

template <> bool ECBase::ECDynArray<BoolAttribute>::operator!=(const ECDynArray &);

template <> bool ECBase::ECDynArray<UnsignedAttribute>::operator!=(const ECDynArray &);

template <> bool ECBase::ECDynArray<FloatAttribute>::operator!=(const ECDynArray &);

template <> bool ECBase::ECDynArray<AbilityInstanceAttribute>::operator==(const ECDynArray &);

template <> bool ECBase::ECDynArray<ShortAttribute>::operator==(const ECDynArray &);

template <> bool ECBase::ECDynArray<SmartData::Attribute<TlkString> >::operator==(const ECDynArray &);

class Alert;

class ArmyInfo;

class Backpack;

class CCCreature;

class CCCreatureStats;

class CCWayPoint;

class ChanterBoard;

class ChanterEntry;

class ClassRank;

class CodexEntry;

class CodexGroup;

class ConversationLine;

class ConversationRecord;

class EffectGUIInfo;

class HeroInfo;

class Inventory;

class ItemRepository;

class MapLocation;

class MapObject;

class MapTravelPoint;

class ModuleInfo;

class PartyMemberApproval;

class PlotGroup;

class PlotItems;

class PlotTip;

class PortraitProperties;

class PRCDownloadingContent;

class PRCInstalledContent;

class PRCOffer;

class Response;

class SaveFileInfo;

class Tutorial;

namespace GUI
{
class AppearanceSliderGroup;

template <class T> class AppearanceSlider;

class ChampionshipScoreboardEntry;

class GeneralScoreboardEntry;

class Ingredient;

class Recipe;

} // namespace GUI

__forceinline void *operator new(size_t size, ECBase::ECDynArray<GUI::HighlightInfo *> *view) throw()
{
    typedef SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::HighlightInfo *> > Iterator;
    Iterator *result = (Iterator *)::operator new(size);
    if (result)
    {
        result->view = view;
    }
    return result;
}

__forceinline void *operator new(size_t size, ECBase::ECDynArray<GUIISOEntry *> *owner) throw()
{
    void *storage = ::operator new(size);
    if (storage)
        ((SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUIISOEntry *> > *)storage)->view = owner;
    return storage;
}

__forceinline void *operator new(unsigned int size, ECBase::ECDynArray<ClassRank *> *owner)
{
    typedef SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<ClassRank *> > Iterator;
    Iterator *result = (Iterator *)::operator new(size);
    if (result)
        result->view = owner;
    return result;
}

__forceinline void *operator new(size_t size, ECBase::ECDynArray<CCObject *> *view)
{
    void *storage = ::operator new(size);
    if (storage)
        static_cast<SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<CCObject *> > *>(storage)->view = view;
    return storage;
}

static __forceinline void *MakeIterator(void *view)
{
    SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::HighlightInfo *> > *result =
        new ((ECBase::ECDynArray<GUI::HighlightInfo *> *)view)
            SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::HighlightInfo *> >;
    if (result)
        result->index = 0;
    return result;
}

#include "SmartData/TokenManager.h"
#include "SmartData/MemberIterator.h"
#include "SmartData/TokenPath.h"
#include "SmartData/IAttribute.h"

extern SmartData::TokenManager *g_tokenManager;

template __declspec(noinline) void ECBase::PoolString::reserve(ECBase::PoolString::size_type);

#include "Renderer/VertexStreamList.h"
#include "GraphicsStructures/VertexElement.h"
#include <algorithm>

typedef std::map<ECBase::ECString, Multithreading::SynchSafePointer<int> > SharedTargetMap;

#include "Resources.h"

// The reader's four words as the original's inline setter wrote them.
__forceinline void SetList(Gff4::ListReader &list, char *ptr, void *image, unsigned size, unsigned type)
{
    list.base = ptr;
    list.fieldBase = (int)image;
    list.imageSize = size;
    list.elementType = type;
}

__forceinline ::Renderer::FrameBufferEffect *ReadEffect(::Renderer::FrameBufferEffect *&effect)
{
    _ReadWriteBarrier();
    return effect;
}

namespace Renderer
{
void *__cdecl GetPreallocatedResource(int index);

}

namespace Gff4
{
struct ValueBlock
{
    int pad0[6];
    int base; // +0x18
};

ECBase::ECString __cdecl ReadStringAt(void *base, unsigned int offset);

} // namespace Gff4

#include <math.h>
#include <map>
#include "Graphics.h" // verified class header (tools/adopt.py)

namespace Renderer
{

}

extern Eclipse::IGraphicsInternal *g_graphics;

extern float g_sceneFocalPlane;

#include <xutility>

extern "C" void _ReadWriteBarrier();

#pragma intrinsic(_ReadWriteBarrier)
#include "Renderer/FrameBufferInstruction.h"
#include "Renderer/FBICopyBackbufferToTarget.h"
#undef FBICopyBackbufferToTarget
#include "Renderer/FBICopyTargetToTarget.h"
#undef FBICopyTargetToTarget

namespace Renderer
{
void *__cdecl GetPreallocatedResource(int);

static __forceinline FrameBufferResource *ResolveTarget(FrameBufferResource *r)
{
    switch (r->kind)
    {
    case 0:
        return r;
    case 1: {
        register int index = ((FBBackbufferResource *)r)->sizeClass;
        return (FrameBufferResource *)GetPreallocatedResource(index);
    }
    default:
        return 0;
    }
}

bool __cdecl FBParseCopy(FrameBufferFilter *, FrameBufferEffect *);

} // namespace Renderer

#include <ctype.h>
#include <sstream>

static __forceinline unsigned int CrcOf(const ECBase::ECString &s)
{
    return Crc32Wide(s.c_str(), (int)s.size());
}

#include "Graphics/TextureInternal.h"
#include "D3DDriver/D3DViewport.h"
#include "WideStringStream.h"

// The original passes the left operand in ECX and the return buffer on the stack.
// A VC8 single-inheritance member pointer expresses that convention.
template <class T> struct LinkedStringOperation
{
    typedef std::wstring(__cdecl *Function)(const std::wstring &, T);
    typedef std::wstring (std::wstring::*Member)(T) const;

    static __forceinline Member Bind(Function operation)
    {
        union {
            Function function;
            Member member;
        } entry;
        entry.function = operation;
        return entry.member;
    }
};

namespace Renderer
{
void *__cdecl GetSharedTarget(void *name);

struct FBTextureParam
{
    int pad0[3];
    float value;
};

} // namespace Renderer

void RemoveAutoClearTarget(void *target);

namespace Core
{
class WideIostream
{
  public:
    WideStringStream *WideIostreamClearAndWrite(const wchar_t *text); // 0x00454F20
};

} // namespace Core

__forceinline Graphics::IViewport *GetViewport(Graphics::RenderTarget *s)
{
    return s->viewport;
}

namespace Renderer
{
void RegisterSharedTarget(void *name, Multithreading::SynchSafePointer<int> *handle);

void AddClearedResource(FBRenderTargetResource *effect);

} // namespace Renderer

#include "Math/Vector4f.h"
#include "Math/Matrix4x4f.h"
#undef _interlockedbittestandreset
#undef _interlockedbittestandset

namespace Renderer
{
namespace ShadowMaps
{
void __cdecl SetEnabled(unsigned char enabled);

void SetDetailLevel(int level);

} // namespace ShadowMaps

} // namespace Renderer

extern bool g_lowEndHardwareMode;

extern int g_graphicsDetailLevel;

extern float g_emitterLodDistance0[3];

extern float g_treeLodFactor;

extern float g_creatureShowDistance;

#include "Renderer/ShaderParameterList.h"

typedef std::vector<Renderer::ShaderParameter> Parameters;

Renderer::RenderContext g_viewState;

#include "Math/Float4.h"
#include "Renderer/NodePositionDistanceLess.h"
#include "Graphics/IRenderableNode.h"

namespace Renderer
{
__declspec(align(16)) struct Vec4
{
    float x, y, z, w;
};

} // namespace Renderer

#include "Renderer/TransformDistanceLess.h"

__declspec(align(16)) struct DistanceVec4
{
    float x, y, z, w;
    DistanceVec4()
    {
    }
    DistanceVec4(float a, float b, float c)
    {
        x = a;
        y = b;
        z = c;
    }
};

__forceinline DistanceVec4 TranslationOf(float *t)
{
    DistanceVec4 r;
    r.x = t[3];
    r.y = t[7];
    r.z = t[11];
    return r;
}

#include <stdlib.h>
#include "Renderer/EclipseUmbraCommander.h"
#include "Eclipse/IGraphics.h"
#include "GraphicsStructures/Object.h"
#include "Renderer/IPartitionUmbraCommander.h"
#include "Renderer/EclipseUmbraScene.h"
#include "Renderer/LightManagerDefault.h"
#include "Renderer/ShadowMaps.h"
#include "Umbra/Matrix4x4.h"

extern unsigned char g_finalScenePass;

namespace Graphics
{
void SelectRenderThreadDriver(bool threaded);

}

// From src/Resources/0x00456230_Gff4_ListReader_GetCount.cpp
// FUNCTION: 0x00456230
unsigned int Gff4::ListReader::GetCount()
{
    if (first != 0)
    {
        return *first;
    }
    return 0;
}

// From src/Rendering/0x00456240_Renderer_FrameBufferResource_GetClearColor.cpp
// FUNCTION: 0x00456240
Renderer::ClearColor Renderer::FrameBufferResource::GetClearColor() const
{
    return static_cast<const FBRenderTargetResource *>(this)->autoClearColor.color;
}

namespace Renderer
{
// FUNCTION: 0x00456260
void __cdecl ClearAuxRenderTargets(void)
{
    unsigned int slot = 1;
    do
    {
        SetRenderTarget(0, slot);
        slot = slot + 1;
    } while (slot < 5);
}

} // namespace Renderer

// FUNCTION: 0x00456280
bool Renderer::IsFBEffectFileLoaded(ECBase::ECString *name)
{
    unsigned i = 0;
    bool found = false;
    unsigned count = s_loadedFBEffectFileNames.InlineSize();
    while (!found)
    {
        ECBase::ECString *begin = s_loadedFBEffectFileNames.RawFirst();
        ECBase::ECString *end = s_loadedFBEffectFileNames.RawLast();
        if (i >= count)
            break;
        ECBase::ECString *other;
        if (begin == 0 || i >= (unsigned)(end - begin))
            other = &ECBase::ECDynArray<ECBase::ECString>::s_default;
        else
            other = begin + i;
        if (name->EqualsNoCase(*other))
            found = true;
        ++i;
    }
    return found;
}

// Emit the out-of-line copy of the inline origin accessor.
// FUNCTION: 0x00456320 Math::PointUA4f::GetOrigin
extern __declspec(selectany) Math::PointUA4f &(*const g_pointUA4fOrigin)() = &Math::PointUA4f::GetOrigin;

// From src/Resources/0x00456370_Gff4_StructReader_ReadStringPtr.cpp
// FUNCTION: 0x00456370
void *Gff4::StructReader::ReadStringPtr(void *field, void *defaultValue)
{
    if (field != 0)
    {
        unsigned int buf[2];
        int *p = *(int **)GetQword_0x0(buf);
        char *base = (char *)p + p[6];
        return Gff4::ReadStringPtrAt(base, (int)(dataPtr + ((int *)field)[2] - base));
    }
    return *(void **)defaultValue;
}

// VC8 emits this copy routine out of line for the named-member map.
typedef AttributeMembers::Base::_Mybase AttributeMemberHash;

// FUNCTION: 0x004564F0 SmartData::Attribute<ECBase::ECHashMap<unsigned int,SmartData::IAttribute*,ECBase::ECHashParams<unsigned int>>,SmartData::NamedMemberLookup>::AddNamedMember
// The header's inline AddNamedMember, emitted out of line as the exe has it.
void dao_emit_AddNamedMember(
    SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute *, ECBase::ECHashParams<unsigned int> >,
                         SmartData::NamedMemberLookup> *table,
    const ECBase::ECString &name, SmartData::IAttribute *member)
{
    table->AddNamedMember(name, member);
}

// The member table's slots the exe shares with other identical functions (0x004137C0, 0x007268D0, 0x0083A430,
// 0x0096BDF0, 0x006EF100).
typedef SmartData::Attribute<AttributeMembers, SmartData::NamedMemberLookup> AttributeTable;

// From src/Data/0x00456540_SmartData_TokenManager_RegisterToken.cpp
// FUNCTION: 0x00456540 SmartData::TokenManager::RegisterToken

// The header's inline RegisterToken, emitted out of line as the exe has it.
#pragma inline_depth(0)

void dao_emit_RegisterToken(SmartData::TokenManager *manager, const ECBase::ECString &name,
                            SmartData::SmartObject *object);

#pragma inline_depth()

// From src/Rendering/0x00456590_Renderer_FrameBufferEffects_OnResize.cpp
// FUNCTION: 0x00456590
void __cdecl ::Renderer::FrameBufferEffects::OnResize(int width, int height, int targetWidth, int targetHeight,
                                                      unsigned char force)
{
    float scaleX = 1.0f;
    float scaleY = 1.0f;
    Graphics::RenderTarget *rt = g_mainRenderTarget;
    bool same = (s_mainWidth == width) & (s_mainHeight == height);
    if (rt != 0)
    {
        scaleX = (float)(unsigned int)targetWidth / (float)rt->GetWidth();
        scaleY = (float)(unsigned int)targetHeight / (float)g_mainRenderTarget->GetHeight();
        same = same & (s_viewportScaleX == scaleX);
        same = same & (s_viewportScaleY == scaleY);
    }
    if (same != true || force != 0)
    {
        s_mainWidth = width;
        s_viewportScaleX = scaleX;
        s_mainHeight = height;
        s_viewportScaleY = scaleY;
        for (unsigned i = 0; i < g_loadedFrameBufferEffects.effects.size(); ++i)
        {
            ReadEffect(g_loadedFrameBufferEffects.effects[i])->Refresh();
        }
        for (unsigned i = 0; i < g_screenFrameBufferEffects.effects.size(); ++i)
        {
            ReadEffect(g_screenFrameBufferEffects.effects[i])->Refresh();
        }
        if (g_currentFrameBufferEffects != 0)
        {
            for (unsigned i = 0; i < g_currentFrameBufferEffects->effects.size(); ++i)
            {
                ReadEffect(g_currentFrameBufferEffects->effects[i])->Refresh();
            }
        }
    }
}

// From src/Resources/0x00456740_Gff4_StructReader_ReadStringById.cpp
// FUNCTION: 0x00456740
void *Gff4::StructReader::ReadStringById(unsigned int id, void *defaultString)
{
    struct B
    {
        int a, b, c, d;
    } buf;
    Field *f = GetTemplateView(&buf)->FindFieldById(id);
    return ReadStringPtr(f, defaultString);
}

// From src/Resources/0x00456990_Gff4_StructReader_ReadList.cpp
// FUNCTION: 0x00456990
void *Gff4::StructReader::ReadList(void *field, void *valueRef)
{
    if (valueRef != 0)
    {
        int idx = *(int *)(dataPtr + ((ValueRef *)valueRef)->offset);
        if (idx != -1)
        {
            unsigned int count = (unsigned short)((ValueRef *)valueRef)->imageSize;
            unsigned int *img = (unsigned int *)(unsigned int)image;
            unsigned int size = imageSize;
            ListReader *lr = (ListReader *)field;
            lr->listAddress = (int)img + idx + ((ImageHeader *)img)->dataBase;
            lr->elementType = count;
            lr->imageAddress = (unsigned int)img;
            lr->imageSize = size;
            return field;
        }
    }
    ListReader *lr = (ListReader *)field;
    lr->listAddress = 0;
    lr->imageAddress = 0;
    lr->imageSize = 0;
    lr->elementType = -1;
    return field;
}

// FUNCTION: 0x004569F0
void __cdecl Renderer::Renderer::CreateMainRenderTarget(unsigned int size)
{
    Graphics::GetSubmitDriver()->DestroyRenderTarget(g_mainRenderTarget);
    Graphics::RenderTarget *t = FrameBufferEffects::s_driver->CreateBackBufferRenderTarget(0, (size << 16) | 2);
    g_mainRenderTarget = t;
    if (t != 0)
    {
        t->widthScale = 1.0f;
        ((Graphics::RenderTarget *volatile &)g_mainRenderTarget)->heightScale = 1.0f;
        ReleaseRenderTargets(0);
        FrameBufferEffects::OnResize(FrameBufferEffects::s_mainWidth, FrameBufferEffects::s_mainHeight,
                                     g_mainRenderTarget->GetWidth(), g_mainRenderTarget->GetHeight(), 1);
    }
}

// From src/Resources/0x00456B40_Gff4_StructReader_ReadListById.cpp
// FUNCTION: 0x00456B40
void *Gff4::StructReader::ReadListById(void *out, unsigned int fieldId)
{
    struct B
    {
        int a, b, c, d;
    } buf;
    Field *f = GetTemplateView(&buf)->FindFieldById(fieldId);
    ReadList(out, f);
    return out;
}

// From src/Resources/0x00456B80_Gff4_ValueRef_ReadFloat.cpp
// FUNCTION: 0x00456B80
namespace Gff4
{
float ValueRef::ReadFloat()
{
    return *(float *)(reinterpret_cast<char *>(block) + block->base + offset);
}
} // namespace Gff4

// From src/Resources/0x00456B90_Gff4_ValueRef_ReadVector4.cpp
// FUNCTION: 0x00456B90
namespace Gff4
{
Math::Vector4f ValueRef::ReadVector4()
{
    return *(Math::Vector4f *)(reinterpret_cast<char *>(block) + block->base + offset);
}
} // namespace Gff4

// From src/Rendering/0x00456C10_Renderer_FrameBufferEffects_SendEvent.cpp
// FUNCTION: 0x00456C10
void ::Renderer::FrameBufferEffects::SendEvent(void *arg)
{
    if (enabled == 0)
    {
        return;
    }
    FrameBufferEffect **cur = effects.RawFirst();
    int n = 0;
    if (cur != 0)
    {
        n = ((int)effects.RawLast() - (int)cur) >> 2;
    }
    FrameBufferEffect **begin;
    if (cur != 0 && n != 0)
    {
        if (cur > effects.RawLast())
        {
            _invalid_parameter_noinfo();
        }
        if (cur >= effects.RawLast())
        {
            _invalid_parameter_noinfo();
        }
        begin = cur;
    }
    else
    {
        begin = 0;
    }
    unsigned int count = effects.RawFirst() == 0 ? 0 : ((int)effects.RawLast() - (int)effects.RawFirst()) >> 2;
    unsigned char on = g_frameEffectsEnabled;
    for (unsigned int i = 0; i < count; ++i)
    {
        FrameBufferEffect *e = begin[i];
        if (on != 0 || e->availability88 != 0)
        {
            e->Run(arg);
        }
    }
}

// From src/Rendering/0x00456CA0_Renderer_FrameBufferEffects_Find.cpp
// FUNCTION: 0x00456CA0
::Renderer::FrameBufferEffect * ::Renderer::FrameBufferEffects::Find(ECBase::ECString *name)
{
    unsigned count = Size();
    FrameBufferEffect **arr = Data();
    unsigned i = 0;
    if (count > 0)
    {
        do
        {
            ECBase::ECString *s = &arr[i]->name;
            if (s->EqualsNoCase(*name))
                return arr[i];
            i = i + 1;
        } while (i < count);
    }
    return 0;
}

// From src/Rendering/0x00456D20_Renderer_FrameBufferEffects_ClearTargets.cpp
// FUNCTION: 0x00456D20
void ::Renderer::FrameBufferEffects::ClearTargets()
{
    void **begin;
    void **end;
    g_autoClearResources.GetRange(&begin, &end);
    Graphics::GraphicsDriver *drv = (Graphics::GraphicsDriver *)Graphics::GetCurrentDriver();
    ::Renderer::ClearColor c;
    c.r = 0.0f;
    c.g = 0.0f;
    c.b = 0.0f;
    c.a = 0.0f;
    drv->GetClearColor(&c.r, &c.g, &c.b, &c.a);
    for (void **it = begin; it < end; ++it)
    {
        FBRenderTargetResource *res = static_cast<FBRenderTargetResource *>(*it);
        Graphics::RenderTarget *target = res->renderTarget;
        drv->SetRenderTargetTexture(target, 0, 1, 1);
        ::Renderer::ClearColor cc = reinterpret_cast<const FrameBufferResource *>(res)->GetClearColor();
        drv->SetClearColor(cc.r, cc.g, cc.b, cc.a);
        drv->Clear((unsigned int)res->clearFlags);
        target->flags &= ~0x100u;
    }
    drv->SetRenderTargetTexture(g_mainRenderTarget, 0, 1, 1);
    Graphics::RenderTarget **slot = &FixedArray<Graphics::RenderTarget *>::s_default;
    if (::Renderer::s_boundTargets.count > 0)
    {
        slot = (Graphics::RenderTarget **)::Renderer::s_boundTargets.data;
    }
    *slot = g_mainRenderTarget;
    drv->SetClearColor(c.r, c.g, c.b, c.a);
}

namespace Renderer
{
// FUNCTION: 0x00456E60
FrameBufferEffect *__cdecl FindFrameBufferEffect(ECBase::ECString *name)
{
    return g_loadedFrameBufferEffects.Find(name);
}

} // namespace Renderer

// From src/Rendering/0x00456E70_Renderer_FrameBufferEffects_TriggerEvent.cpp
// FUNCTION: 0x00456E70
void ::Renderer::FrameBufferEffects::TriggerEvent(int event)
{
    if (event == 2 && g_graphics != 0)
    {
        Graphics::ISceneInstance *s = g_graphics->GetCurrentScene();
        if (s != 0)
        {
            void *node = s->GetCamera();
            ::Renderer::ICameraInternal *cam = (::Renderer::ICameraInternal *)::Renderer::ResolveCamera(node);
            if (cam != 0)
            {
                cam->ApplyViewport();
            }
        }
    }
    g_loadedFrameBufferEffects.SendEvent((void *)event);
    if (g_currentFrameBufferEffects != 0)
    {
        g_currentFrameBufferEffects->SendEvent((void *)event);
    }
    g_screenFrameBufferEffects.SendEvent((void *)event);
}

// From src/Rendering/0x00456EE0_Renderer_FrameBufferEffects_BlendValuesFrom.cpp
// FUNCTION: 0x00456EE0
void ::Renderer::FrameBufferEffects::BlendValuesFrom(void *other, float t)
{
    if (other == 0)
    {
        return;
    }
    FrameBufferEffects *o = (FrameBufferEffects *)other;
    FrameBufferEffects *self = this;
    FrameBufferEffect **first = self->effects.RawFirst();
    unsigned count = (first == 0) ? 0 : (((char *)self->effects.RawLast() - (char *)first) >> 2);
    FrameBufferEffect **f;
    if (first != 0)
    {
        if (self->Size() != 0)
        {
            if (first > self->effects.RawLast())
            {
                _invalid_parameter_noinfo();
            }
            if (first >= self->effects.RawLast())
            {
                _invalid_parameter_noinfo();
            }
            f = first;
        }
        else
        {
            f = 0;
        }
    }
    else
    {
        f = 0;
    }
    for (unsigned i = 0; i < count; ++i)
    {
        FrameBufferEffect *e = f[i];
        void *found = o->Find(&e->name);
        if (found != 0)
        {
            f[i]->BlendFrom(found, t);
        }
    }
}

namespace Renderer
{
// FUNCTION: 0x00456F70
void FrameBufferEffects::RemoveAutoClearTarget(void *target)
{
    g_autoClearResources.RemoveValue(target);
}

} // namespace Renderer

// FUNCTION: 0x00457060 std::_Sort<Renderer::FrameBufferEffect * *,int>
template void std::_Sort(::Renderer::FrameBufferEffect **, ::Renderer::FrameBufferEffect **, int,
                         std::less< ::Renderer::FrameBufferEffect *>);

// From src/Rendering/0x00457150_Renderer_FBEclipseResource_IsRegistered.cpp
// FUNCTION: 0x00457150
int __cdecl Renderer::FBEclipseResource::IsRegistered(void *key)
{
    return s_sharedTargets.map.find(*reinterpret_cast<const ECBase::ECString *>(key)) != s_sharedTargets.map.end();
}

// From src/Rendering/0x00457250_Renderer_FrameBufferEffects_Sort.cpp
// FUNCTION: 0x00457250
void ::Renderer::FrameBufferEffects::Sort()
{
    union {
        unsigned char c;
        int i;
    } flag;
    ::Renderer::FrameBufferEffect **lastp = this->effects.RawLast();
    flag.c = 0;
    if (this->effects.RawFirst() > lastp)
    {
        _invalid_parameter_noinfo();
    }
    ::Renderer::FrameBufferEffect **firstp = this->effects.RawFirst();
    if (firstp > this->effects.RawLast())
    {
        _invalid_parameter_noinfo();
    }
    std::_Sort(firstp, lastp, (int)(lastp - firstp),
               reinterpret_cast<std::less< ::Renderer::FrameBufferEffect *> &>(flag));
}

// From
// src/Rendering/0x004572D0_Renderer_FrameBufferEffects_FrameBufferEffects.cpp
// FUNCTION: 0x004572D0
::Renderer::FrameBufferEffects::FrameBufferEffects(unsigned int reserve) : effects(0)
{
    enabled = 1;
    effects.ReserveIfAboveSize(reserve);
}

// From src/Rendering/0x00457330_Renderer_FrameBufferEffects_LoadAndAdd.cpp
// FUNCTION: 0x00457330
unsigned int ::Renderer::FrameBufferEffects::LoadAndAdd(void *name, bool enabled)
{
    ECBase::ECDynArray< ::Renderer::FrameBufferEffect *> local(0);
    unsigned int count = LoadFrameBufferEffects(*static_cast<const ECBase::ECString *>(name), &local);
    if (count != 0)
    {
        bool en = enabled;
        for (unsigned int i = 0; i < count; ++i)
        {
            name = *local.GetOrDefault(i);
            if (name != 0)
            {
                ((::Renderer::FrameBufferEffect *)name)->SetEnabled(en);
                reinterpret_cast<std::vector<void *> *>(&effects)->push_back(name);
            }
        }
        Sort();
    }
    return count;
}

namespace Renderer
{
// FUNCTION: 0x00457400
void FrameBufferEffects::Add(void *effect, unsigned char sort)
{
    if (effect != 0)
    {
        reinterpret_cast<std::vector<void *> *>(&effects)->push_back(effect);
        if (sort != 0)
        {
            Sort();
        }
    }
}

} // namespace Renderer

#include "Renderer/FBIAssignEclipseParameter.h"
#include "Renderer/FBIAssignVector4fFromResource.h"
#include "Renderer/FBIAssignFloat32FromResource.h"
#include "Renderer/FBIAssignFloat32.h"
// the exe sets no cleanup state around this new: its constructor (0x0045D3C0)
// cannot throw (open: was its body visible here, in the original unit?)
#define FBIAssignFloat32ToResource(resource, value) FBIAssignFloat32ToResource(resource, value) throw()
#include "Renderer/FBIAssignFloat32ToResource.h"
#undef FBIAssignFloat32ToResource
#include "Renderer/IFBGenericSurfaceResource.h"

namespace Renderer
{
bool __cdecl BindTargetToFilter(void *, void *, wchar_t *);

#pragma strict_gs_check(on)

} // namespace Renderer

#pragma strict_gs_check(off)

template <> __declspec(noalias) int ECBase::ECDynArray<unsigned int>::IndexOf(const unsigned int &);

template <class T> static __forceinline void AddUnique(ECBase::ECDynArray<T> *entries, const T &value)
{
    if (entries->IndexOf(value) == -1)
        entries->push_back(value);
}

namespace Renderer
{
FrameBufferEffect *__cdecl FindFrameBufferEffect(ECBase::ECString *name);

// From src/Rendering/0x00457430_Renderer_MergeLoadedFBEffects.cpp
// FUNCTION: 0x00457430
void __cdecl MergeLoadedFBEffects(FBEffectRequest *request, ECBase::ECDynArray<FrameBufferEffect *> *effects)
{
    unsigned i = 0;
    struct
    {
        unsigned char pad0, pad1, pad2;
        bool handled;
        unsigned count;
        unsigned dependency;
    } loop;

    loop.handled = request->owner == 0;
    loop.count = effects->size();
    _ReadWriteBarrier();
    while (i < loop.count)
    {
        FrameBufferEffect *effect = *effects->GetOrDefault(i);
        FrameBufferEffect *loaded = FindFrameBufferEffect(&effect->name);
        if (loaded)
        {
            if (loaded != effect)
            {
                delete effect;
                *effects->GetOrDefault(i) = loaded;
                effect = loaded;
            }
        }
        else
        {
            g_loadedFrameBufferEffects.Add(effect, 0);
        }

        if (!loop.handled && request->effect.EqualsNoCase(effect->name))
        {
            loop.handled = true;
            FrameBufferEffect *owner = request->owner;
            loop.dependency = reinterpret_cast<unsigned>(effect);
            AddUnique(reinterpret_cast<ECBase::ECDynArray<unsigned> *>(&owner->requirements), loop.dependency);
            loop.dependency = reinterpret_cast<unsigned>(request->owner);
            AddUnique(reinterpret_cast<ECBase::ECDynArray<unsigned> *>(&effect->dependents), loop.dependency);
        }
        ++i;
    }

    if (loop.count == 0)
        return;
    g_loadedFrameBufferEffects.Sort();
}

} // namespace Renderer

#include "Renderer/FBIBindBackBuffer.h"
#include "Renderer/FBIBindTarget.h"

extern void *g_pendingFBBind;

namespace Renderer
{
typedef General::SafePointer<ObjectNodeLightReference> LightReference;

void __cdecl ApplyFBEffectRequestToLoaded(FBEffectRequest *request);

} // namespace Renderer

// From src/Rendering/0x00457590_Renderer_ApplyFBEffectRequestToLoaded.cpp
// FUNCTION: 0x00457590
void __cdecl Renderer::ApplyFBEffectRequestToLoaded(FBEffectRequest *request)
{
    unsigned count;
    bool found;
    if (request->owner)
    {
        unsigned index = 0;
        count = g_loadedFrameBufferEffects.effects.size();
        found = false;
        do
        {
            if (index >= count)
                break;
            FrameBufferEffect *effect = g_loadedFrameBufferEffects.effects[index];
            if (request->effect.EqualsNoCase(effect->name))
            {
                found = true;
                AddUnique(reinterpret_cast<ECBase::ECDynArray<unsigned> *>(&request->owner->requirements),
                          reinterpret_cast<unsigned>(effect));
                AddUnique(reinterpret_cast<ECBase::ECDynArray<unsigned> *>(&effect->dependents),
                          reinterpret_cast<unsigned>(request->owner));
            }
            ++index;
        } while (!found);
    }
}

// From src/Rendering/0x00457860_Renderer_FrameBufferEffects_DeleteAll.cpp
// FUNCTION: 0x00457860
void ::Renderer::FrameBufferEffects::DeleteAll()
{
    unsigned count = effects.size();
    if (count != 0)
    {
        do
        {
            delete effects[count - 1];
            --count;
        } while (count > 0);
    }
    ((ECBase::ECDynArray<unsigned int> *)this)->Clear(false);
}

namespace Renderer
{
void __cdecl MergeLoadedFBEffects(FBEffectRequest *request, ECBase::ECDynArray<FrameBufferEffect *> *effects);

}

// FUNCTION: 0x004578D0
void Renderer::ProcessFBEffectRequests()
{
    if (s_pendingFBEffectRequests->RawFirst() != 0)
    {
        int cnt = reinterpret_cast<ECBase::ECDynArray<FBEffectRequest *> *>(s_pendingFBEffectRequests)->size();
        if (cnt != 0)
        {
            ECBase::ECString name;
            ECBase::ECDynArray<FrameBufferEffect *> effects(0);
            ECBase::ECDynArray<FBEffectRequest *> *pending =
                reinterpret_cast<ECBase::ECDynArray<FBEffectRequest *> *>(s_pendingFBEffectRequests);
            s_pendingFBEffectRequests = new ECBase::ECDynArray<unsigned int>(0);
            int index = pending->InlineSize() - 1;
            while (index >= 0)
            {
                FBEffectRequest *request = (*pending)[index];
                reinterpret_cast<ECBase::ECDynArray<unsigned int> *>(pending)->RemoveAt(index);
                name = request->file;
                if (!IsFBEffectFileLoaded(&name))
                {
                    s_loadedFBEffectFileNames.push_back(name);
                    LoadFrameBufferEffects(name, &effects);
                    MergeLoadedFBEffects(request, &effects);
                }
                else
                {
                    ApplyFBEffectRequestToLoaded(request);
                }
                index = reinterpret_cast<ECBase::ECDynArray<unsigned int> *>(pending)->size() - 1;
                delete request;
            }
            delete pending;
        }
    }
}

namespace Renderer
{
class FrameBufferEffect;
void QueueFBEffectRequest(FrameBufferEffect *owner, const ECBase::ECString &file, const ECBase::ECString &effect);

} // namespace Renderer

// FUNCTION: 0x00457AA0
void Renderer::QueueFBEffectRequest(FrameBufferEffect *owner, const ECBase::ECString &file,
                                    const ECBase::ECString &effect)
{
    FBEffectRequest *p = new FBEffectRequest(owner, file, effect);
    s_pendingFBEffectRequests->push_back((unsigned int)p);
}

namespace Renderer
{
void AddClearedResource(void *effect);

}

// FUNCTION: 0x00457B30
void Renderer::AddClearedResource(void *effect)
{
    g_autoClearResources.push_back(effect);
}

// From
// src/Rendering/0x00458260_Renderer_FrameBufferEffects_FrameBufferEffects.cpp
// FUNCTION: 0x00457B40
void Renderer::CreateFullScreenQuad()
{
    if ((int)FrameBufferEffects::s_fullScreenQuad == 0)
    {
        float v[20];
        GraphicsStructures::VertexElement elems[3];
        int zero = 0;
        elems[0].type = 2;
        elems[0].usage = zero;
        elems[0].method = zero;
        elems[0].offset = zero;
        elems[0].stream = zero;
        elems[0].usageIndex = zero;
        elems[1].type = 1;
        elems[1].usage = 5;
        elems[1].offset = 0xc;
        elems[1].method = zero;
        elems[1].stream = zero;
        elems[1].usageIndex = zero;
        elems[2].stream = -1;

        DisplaySettings dims = FrameBufferEffects::s_driver->GetDisplaySettings();
        float fw = (float)(unsigned int)dims.width;
        float halfW = (float)(0.5 / fw);
        float fh = (float)(unsigned int)dims.height;
        float halfH = (float)(0.5 / fh);
        v[0] = -(1.0f / fw + 1.0f);
        v[1] = 1.0f / fh + 1.0f;
        v[2] = 0.0f;
        v[3] = halfW;
        v[4] = halfH;
        v[5] = -(1.0f / fw + 1.0f);
        v[6] = -(1.0f / fh + 1.0f);
        v[7] = 0.0f;
        v[8] = halfW;
        v[9] = halfH + 1.0f;
        v[10] = 1.0f / fw + 1.0f;
        v[11] = 1.0f / fh + 1.0f;
        v[12] = 0.0f;
        v[13] = halfW + 1.0f;
        v[14] = halfH;
        v[15] = 1.0f / fw + 1.0f;
        v[16] = -(1.0f / fh + 1.0f);
        v[17] = 0.0f;
        v[18] = halfW + 1.0f;
        v[19] = halfH + 1.0f;

        FrameBufferEffects::s_fullScreenQuadVertexBuffer =
            FrameBufferEffects::s_driver->CreateVertexStream(v, sizeof(v), 2, 1, false, false);

        ECBase::ECDynArray<VertexStreamEntry> streams(0);
        VertexStreamEntry binding;
        binding.stream = FrameBufferEffects::s_fullScreenQuadVertexBuffer;
        binding.byteOffset = 0;
        binding.offset = 0;
        binding.stride = 20;
        streams.push_back(binding);

        FrameBufferEffects::s_fullScreenQuad = FrameBufferEffects::s_driver->CreateBatch(&streams, 4, 1, 0, elems, 0);
    }
}

extern CClientOptions *g_ClientOptions;

extern bool g_lowEndHardwareMode;

void SetGraphicsDetailLevel(int level);

// FUNCTION: 0x00457DF0
Renderer::FrameBufferEffect *Renderer::LoadFBEffectFromGFF(void *gffStruct)
{
    Gff4::StructReader *reader = static_cast<Gff4::StructReader *>(gffStruct);
    FrameBufferEffect *effect = 0;
    unsigned int index = 0;
    unsigned int noString;
    unsigned int typeWord;
    unsigned int type;
    Gff4::TemplateView fileNameView;

    Gff4::Field *fileNameField = reader->GetTemplateView(&fileNameView)->FindFieldById(0x1590);
    const wchar_t *fileNameText = static_cast<const wchar_t *>(reader->ReadStringPtr(fileNameField, &index));
    ECBase::ECString fileName(fileNameText);
    index = 0;
    Gff4::Field *effectNameField;
    {
        Gff4::TemplateView view;
        effectNameField = reader->GetTemplateView(&view)->FindFieldById(0x1591);
    }
    const wchar_t *effectNameText = static_cast<const wchar_t *>(reader->ReadStringPtr(effectNameField, &index));
    ECBase::ECString effectName(effectNameText);

    if (fileName.size() != 0 && effectName.size() != 0)
    {
        ECBase::ECDynArray<FrameBufferEffect *> effects(0);
        if (LoadFrameBufferEffects(fileName, &effects) != 0)
        {
            unsigned int count = effects.InlineSize();
            unsigned int i = 0;
            if (count > 0)
            {
                for (; i < count; ++i)
                {
                    if (effectName.EqualsNoCase(effects[i]->GetName()) == true)
                    {
                        effect = effects[i];
                        effects.RemoveAt(i);
                        break;
                    }
                }
            }
            effects.DeleteAll(false);
            if (effect != 0)
            {
                ECBase::ECString resourceName;
                union {
                    Gff4::TemplateView listView;
                    Gff4::ValueRef value;
                };
                Gff4::Field *field = reader->GetTemplateView(&listView)->FindFieldById(0x1592);
                Gff4::ListReader list;
                reader->ReadList(&list, field);
                unsigned int elementCount = list.first != 0 ? *list.first : 0;
                index = 0;
                if (elementCount > 0)
                {
                    noString = 0;
                    do
                    {
                        Gff4::StructReader element = list.GetStructElement(index);
                        Gff4::TemplateView nameView;
                        field = element.GetTemplateView(&nameView)->FindFieldById(0x1593);
                        const wchar_t *name = static_cast<const wchar_t *>(element.ReadStringPtr(field, &noString));
                        resourceName.Assign(name);
                        FrameBufferResource *resource = effect->FindResource(&resourceName);
                        if (resource != 0)
                        {
                            Gff4::TemplateView valueView;
                            field = element.GetTemplateView(&valueView)->FindFieldById(0x1594);
                            type = *element.GetFieldTypeWord(&typeWord, field);
                            unsigned int raw = element.GetFieldRawDword(field);
                            Gff4::ImageHeader *image = element.image;
                            unsigned int imageSize = element.imageSize;
                            value.offset = raw;
                            int kind = resource->kind;
                            value.block = reinterpret_cast<Gff4::ValueBlock *>(image);
                            value.imageSize = imageSize;
                            value.type = type;
                            switch (kind)
                            {
                            case 3:
                                static_cast<FBFloat32Resource *>(resource)->SetValue(value.ReadFloat());
                                break;
                            case 4: {
                                Math::VectorUA4f v(reinterpret_cast<const Math::VectorUA4f &>(value.ReadVector4()));
                                reinterpret_cast<Math::VectorUA4f *>(
                                    static_cast<FBVector4fResource *>(resource)->vecRaw)
                                    ->Math::VectorUA4f::VectorUA4f(&v);
                                break;
                            }
                            }
                        }
                        ++index;
                    } while (index < elementCount);
                }
            }
        }
    }
    return effect;
}

#define __forceinline __declspec(noinline)
#define throw(x)
#undef __forceinline
#undef throw

namespace Renderer
{

void __cdecl LoadFBEffectFileByName(void *fileName);

} // namespace Renderer

// FUNCTION: 0x00458190
void __cdecl Renderer::LoadFBEffectFileByName(void *fileName)
{
    bool isDefault = ((ECBase::ECString *)fileName)->operator==(g_emptyString);
    ECBase::ECString copy(isDefault ? (const ECBase::ECString &)ECBase::ECString(L"da_init")
                                    : *(const ECBase::ECString *)fileName);
    QueueFBEffectRequest(0, copy, copy);
    ProcessFBEffectRequests();
}

namespace Renderer
{
// FUNCTION: 0x00458260
FrameBufferEffects::~FrameBufferEffects()
{
    DeleteAll();
}

} // namespace Renderer

// From src/Rendering/0x004582B0_Renderer_FrameBufferEffects_LoadFile.cpp
// FUNCTION: 0x004582B0
void ::Renderer::FrameBufferEffects::LoadFile(Resources *resource, FrameBufferEffects *manager)
{
    Resources *res = (Resources *)resource;
    unsigned int size = (unsigned int)res->Size();
    void *data = res->Data();
    Gff4::ImageView view;
    view.data = data;
    view.size = size;
    if (data != 0 && size > 0x1c && ((int *)data)[0] == 0x20464647 && ((int *)data)[1] == 0x302e3456)
    {
        Gff4::StructReader reader;
        view.GetRootStructReader(&reader);
        Gff4::StructReader elem;
        Gff4::Field *f = reader.GetTemplateView(&elem)->FindFieldById(0xbcf);
        if (f != 0)
        {
            Gff4::StructReader sub = reader.GetStructField(f);
            FrameBufferEffect *p = ::Renderer::LoadFBEffectFromGFF(&sub);
            if (p != 0)
            {
                ((::Renderer::FrameBufferEffect *)p)->SetEnabled(true);
                ((FrameBufferEffects *)manager)->Add(p, 1);
            }
        }
        else
        {
            Gff4::ListReader list;
            Gff4::Field *g = reader.GetTemplateView(&elem)->FindFieldById(0xbd2);
            if (g != 0)
            {
                int idx = *(int *)(reader.dataPtr + g->offset);
                if (idx != -1)
                {
                    SetList(list, (char *)((int)reader.image + idx + *(int *)((char *)reader.image + 0x18)),
                            reader.image, reader.imageSize, *(unsigned short *)&g->typeWord);
                    if (list.base != 0)
                    {
                        unsigned int count = *(unsigned int *)list.base;
                        unsigned int i = 0;
                        if (count > 0)
                        {
                            do
                            {
                                (list.*reinterpret_cast<Gff4::StructReader *(Gff4::ListReader::*)(Gff4::StructReader *,
                                                                                                  unsigned int)>(
                                           &Gff4::ListReader::GetStructElement))(&elem, i);
                                FrameBufferEffect *p = ::Renderer::LoadFBEffectFromGFF(&elem);
                                if (p != 0)
                                {
                                    ((::Renderer::FrameBufferEffect *)p)->SetEnabled(true);
                                    ((FrameBufferEffects *)manager)->Add(p, 0);
                                }
                                i++;
                            } while (i < count);
                        }
                        ((FrameBufferEffects *)manager)->Sort();
                    }
                }
            }
        }
    }
}

// FUNCTION: 0x00458470
void __cdecl String::ToFloat(const ECBase::ECString &text, float *value)
{
    std::wstringstream stream;
    text.WriteTo(stream);
    stream >> *value;
}

// From
// src/Rendering/0x00458620_Renderer_FBRenderTargetResource_FBRenderTargetResource.cpp
// FUNCTION: 0x00458620
Renderer::FBRenderTargetResource::FBRenderTargetResource(const ECBase::ECString &name)
    : IFBGenericSurfaceResource(name, 0), textureHandle(0)
{
    const Math::PointUA4f &o = Math::PointUA4f::GetOrigin();
    autoClearColor = *(const Vec4Field *)&o;
    clearFlags = 1;
    // Preserve the cleanup state when InitFields is defined in this translation
    // unit.
    void (FBRenderTargetResource::*initialize)() = &FBRenderTargetResource::InitFields;
    (this->*initialize)();
}

// From src/Rendering/0x00458720_Renderer_FrameBufferEffects_Shutdown.cpp
// FUNCTION: 0x00458720
void ::Renderer::FrameBufferEffects::Shutdown()
{
    if (g_mainRenderTarget != 0)
    {
        Graphics::GraphicsDriver *drv = Graphics::GetSubmitDriver();
        drv->DestroyRenderTarget(g_mainRenderTarget);
        g_mainRenderTarget = 0;
    }
    if (s_preallocatedResources != 0)
    {
        if (s_preallocatedResources[0] != 0)
        {
            FBRenderTargetResource *e = s_preallocatedResources[0];
            if (e != 0)
            {
                delete e;
            }
        }
        ::operator delete(s_preallocatedResources);
        s_preallocatedResources = 0;
    }
    if (s_fullScreenQuad != 0)
    {
        Graphics::GraphicsDriver *drv = Graphics::GetSubmitDriver();
        drv->DestroyBatch((Graphics::Batch *)s_fullScreenQuad);
        s_fullScreenQuad = 0;
    }
    if (s_fullScreenQuadVertexBuffer != 0)
    {
        Graphics::GraphicsDriver *drv = Graphics::GetSubmitDriver();
        drv->DestroyStream((Graphics::RenderStream *)s_fullScreenQuadVertexBuffer);
        s_fullScreenQuadVertexBuffer = 0;
    }
    g_loadedFrameBufferEffects.DeleteAll();
    ECBase::ECDynArray<unsigned int> *p = ::Renderer::s_pendingFBEffectRequests;
    delete p;
    ::Renderer::s_sharedTargets.map.clear();
    g_loadedFrameBufferEffects.DeleteAll();
    g_screenFrameBufferEffects.DeleteAll();
    ::Renderer::g_areaColorCurveTexture = static_cast<void *>(0);
    ::Renderer::g_defaultColorCurveTexture = static_cast<void *>(0);
    s_started = 0;
    g_frameEffectsEnabled = 0;
}

// From
// src/Rendering/0x00458850_Renderer_FrameBufferEffects_CreatePreallocatedResource.cpp
// FUNCTION: 0x00458850
void ::Renderer::FrameBufferEffects::CreatePreallocatedResource()
{
    s_preallocatedResources = (FBRenderTargetResource **)::operator new(4);
    int a = g_mainRenderTarget->GetWidth();
    int b = g_mainRenderTarget->GetHeight();
    FBRenderTargetResource *r =
        new FBRenderTargetResource(static_cast<const ECBase::ECString &>(L"PreallocatedResource"));
    r->width = a;
    r->height = b;
    r->SetFormat(3);
    if (r->Create())
    {
        *s_preallocatedResources = r;
        r->SetTextureParam8(1.0f);
        r->SetTextureParamC(1.0f);
        return;
    }
    delete r;
    *s_preallocatedResources = 0;
}

namespace Renderer
{
// FUNCTION: 0x00458990
void FrameBufferEffects::SetAreaColorCurve(void *name)
{
    reinterpret_cast<Multithreading::SynchSafePointer<Graphics::Texture> &>(g_areaColorCurveTexture)
        .operator=(TexManager::TextureManager::Get()->Load(*static_cast<const ECBase::ECString *>(name), 1, 0));
}

// FUNCTION: 0x00458A10
void FrameBufferEffects::ClearAreaColorCurve(void)
{
    g_areaColorCurveTexture = static_cast<void *>(0);
}

} // namespace Renderer

// From src/Rendering/0x00458B10_Renderer_FrameBufferEffects_Startup.cpp
// The names reach their callees as const ECString& temporaries (a named local
// adds a /GS buffer cookie).
static __forceinline void RegisterTokenObject(const ECBase::ECString &name, void *object)
{
    SmartData::TokenManager *tm = SmartData::TokenManager::Get();
    tm->RegisterToken(name, static_cast<SmartData::SmartObject *>(object));
}

namespace Renderer
{
// The frame buffer's token object (0x00C1E8D8, 0x58 bytes): built at startup by the initializer table
// (0x00ACE550 calls SmartData::SmartObject's constructor on it), so this unit's object, not a function-local static
SmartData::SmartObject s_smartObject;
} // namespace Renderer
typedef char Renderer__s_smartObject_size[sizeof(SmartData::SmartObject) == 0x58 ? 1 : -1];

// FUNCTION: 0x00458B10
void ::Renderer::FrameBufferEffects::Startup(void *device, void *initialEffects)
{
    if (s_started == 0)
    {
        s_driver = (Graphics::GraphicsDriver *)device;
        g_renderTargetMutex.Lock(-1);
        s_boundTargets.Resize(5);
        Graphics::RenderTarget **slot = s_boundTargets.count <= 0 ? &FixedArray<Graphics::RenderTarget *>::s_default
                                                                  : (Graphics::RenderTarget **)s_boundTargets.data;
        *slot = 0;
        slot = s_boundTargets.count <= 1 ? &FixedArray<Graphics::RenderTarget *>::s_default
                                         : (Graphics::RenderTarget **)s_boundTargets.data + 1;
        *slot = 0;
        slot = s_boundTargets.count <= 2 ? &FixedArray<Graphics::RenderTarget *>::s_default
                                         : (Graphics::RenderTarget **)s_boundTargets.data + 2;
        *slot = 0;
        slot = s_boundTargets.count <= 3 ? &FixedArray<Graphics::RenderTarget *>::s_default
                                         : (Graphics::RenderTarget **)s_boundTargets.data + 3;
        *slot = 0;
        slot = s_boundTargets.count <= 4 ? &FixedArray<Graphics::RenderTarget *>::s_default
                                         : (Graphics::RenderTarget **)s_boundTargets.data + 4;
        *slot = 0;
        g_renderTargetMutex.Unlock();

        g_mainRenderTarget = s_driver->CreateBackBufferRenderTarget(0, 1);
        g_mainRenderTarget->widthScale = 1.0f;
        g_mainRenderTarget->heightScale = 1.0f;

        CreatePreallocatedResource();
        s_pendingFBEffectRequests = new ECBase::ECDynArray<unsigned int>(0);

        CreateFullScreenQuad();

        RegisterTokenObject(L"FrameBuffer", &::Renderer::s_smartObject);

        LoadFBEffectFileByName(initialEffects);
        reinterpret_cast<Multithreading::SynchSafePointer<Graphics::Texture> &>(g_defaultColorCurveTexture) =
            TexManager::TextureManager::Get()->Load(static_cast<const ECBase::ECString &>(L"da_defaultcc"), 1, 0);
        s_started = 1;
        g_frameEffectsEnabled = 1;
    }
}

namespace Renderer
{
// FUNCTION: 0x00458E50
void RegisterSharedTarget(const ECBase::ECString &name, Multithreading::SynchSafePointer<int> *handle)
{
    if (handle->target != 0)
    {
        Multithreading::SynchSafePointer<int> &entry = s_sharedTargets.map[name];
        entry = *handle;
    }
}

// FUNCTION: 0x00458E80
void *__cdecl GetSharedTarget(void *name)
{
    return &s_sharedTargets.map[*static_cast<const ECBase::ECString *>(name)];
}

} // namespace Renderer

unsigned char Renderer::g_effectPassFlag = 1;

Graphics::GraphicsDriver *Renderer::FrameBufferEffects::s_driver;

void *Renderer::FrameBufferEffects::s_fullScreenQuad;

unsigned char Renderer::FrameBufferEffects::s_started;

void *Renderer::FrameBufferEffects::s_fullScreenQuadVertexBuffer;

Renderer::FBRenderTargetResource **Renderer::FrameBufferEffects::s_preallocatedResources;

ECBase::ECDynArray<unsigned int> *Renderer::s_pendingFBEffectRequests;

WStringMap<Multithreading::SynchSafePointer<int> > Renderer::s_sharedTargets(Multithreading::SynchSafePointer<int>(0));

Renderer::FrameBufferEffects g_loadedFrameBufferEffects(3);

Renderer::FrameBufferEffects g_screenFrameBufferEffects(3);

ECBase::ECDynArray<void *> g_autoClearResources(0);

Multithreading::SynchSafePointer<void> Renderer::g_areaColorCurveTexture(0);
Multithreading::SynchSafePointer<void> Renderer::g_defaultColorCurveTexture(0);

namespace Renderer
{
// FUNCTION: 0x00458E90
void SetMultisampleRequest(int level)
{
    if (g_multisampleRequest != level)
    {
        g_multisampleRequest = level;
    }
}

} // namespace Renderer

// FUNCTION: 0x00458EB0
void SetGraphicsDetailLevel(int level)
{
    g_graphics->WaitForRenderThread();
    if (g_lowEndHardwareMode)
        level = 0;
    g_graphicsDetailLevel = level;
    float uVar1;
    switch (level)
    {
    case 0:
        g_emitterLodDistance0[0] = 100.0f;
        g_emitterLodDistance0[1] = 25.0f;
        g_emitterLodDistance0[2] = 5.0f;
        Renderer::ShadowMaps::SetEnabled(0);
        g_treeLodFactor = 0.5f;
        uVar1 = 30.0f;
        break;
    case 1:
        g_emitterLodDistance0[0] = 1000.0f;
        g_emitterLodDistance0[1] = 40.0f;
        g_emitterLodDistance0[2] = 15.0f;
        Renderer::ShadowMaps::SetEnabled(1);
        g_treeLodFactor = 1.0f;
        uVar1 = 35.0f;
        break;
    case 3:
        g_emitterLodDistance0[0] = 1000.0f;
        g_emitterLodDistance0[1] = 80.0f;
        g_emitterLodDistance0[2] = 30.0f;
        Renderer::ShadowMaps::SetEnabled(1);
        g_treeLodFactor = 1.5f;
        uVar1 = 60.0f;
        break;
    default:
        g_emitterLodDistance0[0] = 1000.0f;
        g_emitterLodDistance0[1] = 60.0f;
        g_emitterLodDistance0[2] = 30.0f;
        Renderer::ShadowMaps::SetEnabled(1);
        g_treeLodFactor = 1.2f;
        uVar1 = 50.0f;
        break;
    }
    Graphics::MaterialManager::Get()->RebindMaterials();
    Graphics::MaterialObjectManager::Get()->ReloadAll();
    if (g_graphics)
        g_graphics->ApplyLightQuality();
    Renderer::ShadowMaps::SetDetailLevel(level);
    float s = 0.0f;
    if (g_graphicsDetailLevel == 0)
        s = 0.2f;
    float *vs = (float *)((char *)Renderer::GetViewState() + 0xc0);
    vs[0] = s;
    vs[1] = s;
    vs[2] = s;
    vs[3] = 1.0f;
    g_creatureShowDistance = uVar1;
    if (g_clientExoApp)
        g_clientExoApp->RemakeTreeBounds();
}

namespace Homogeneous
{
using Math::Vector4f;

}

class PositionedEntity
{
  public:
    char pad0[0x10];
    __declspec(align(16)) Math::Vector4f position;
    void TransformPositionInPlace(float *matrix);
};

// From src/Rendering/0x0053AD20_MaskedFlagsDiffer.cpp
// Candidate for 0x0053AD20 MaskedFlagsDiffer. Check: python tools/daocheck.py
// <this file> Put the declarations it needs above (classes, callees, globals),
// then the function.

// From src/Rendering/0x0053DF30_RandomSignedUnitFloat.cpp
// Candidate for 0x0053DF30 RandomSignedUnitFloat.

extern unsigned int g_randomState; // 0x00C31994

namespace GraphicsStructures
{
extern unsigned int ClothWindRandomSeed;

}

#include "GraphicsStructures/ObjectNode.h" // verified class header (tools/adopt.py)

namespace GraphicsStructures
{
void __cdecl AddNodeTreeRenderFlags(ObjectNode *node, unsigned int flags);

}

namespace Renderer
{
void SetLowEndHardwareMode(bool lowEnd);

}

extern unsigned char g_textureManagerCreated;

extern int g_textureQuality;

// FUNCTION: 0x00459060
void __cdecl SetTextureQuality(int level)
{
    g_graphics->WaitForRenderThread();
    g_textureQuality = level;
    if (g_textureManagerCreated != 0)
    {
        EclipseGame::Get()->SetTextureQuality(level);
        int skip = 2 + ((level != 0) ? -1 : 0);
        TexManager::TextureManager::Get()->SetMipSkip(skip);
        TexManager::TextureManager::Get()->ReloadTextures(false);
    }
}

// From src/Rendering/0x004590B0_Renderer_AutoDetectVideoSettings.cpp
// Candidate for 0x004590B0 Renderer::AutoDetectVideoSettings.

class OptionValue
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void Set(int value);
};

class BoolOptionValue
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void Set(bool value);
};

extern CClientOptions *g_ClientOptionsDefaults;

void __cdecl SetTextureQuality(int level);

void __cdecl SetGraphicsDetailLevel(int level);

namespace Renderer
{
void __cdecl AutoDetectVideoSettings();

}

// FUNCTION: 0x004590B0
void __cdecl Renderer::AutoDetectVideoSettings()
{
    CClientOptions *g = g_ClientOptions;
    bool apply = true;
    if (g != 0)
    {
        if (g->videoSettingsLoaded)
            apply = false;
        bool fx = true;
        unsigned int mem = D3DDriver::D3DGraphicsDriverManager::Get()->vf24();
        int level;
        int detail;
        if (mem > 0x100)
        {
            level = 2;
            detail = (mem > 0x200) + 2;
        }
        else if (mem < 0x100)
        {
            detail = 0;
            level = 0;
            fx = false;
        }
        else
        {
            detail = 1;
            level = 1;
        }
        if (apply)
        {
            SetTextureQuality(level);
            SetGraphicsDetailLevel(detail);
            g_frameEffectsEnabled = fx;
            g->graphicsDetailLevel.Set(detail);
            g->texturePack.Set(level);
            g->enableFrameBufferEffects.Set(fx);
        }
        CClientOptions *d = g_ClientOptionsDefaults;
        d->graphicsDetailLevel.Set(detail);
        d->texturePack.Set(level);
        d->enableFrameBufferEffects.Set(fx);
        d->antialiasingLevel.Set(false);
    }
}

// FUNCTION: 0x004591C0
void Renderer::SetLowEndHardwareMode(bool lowEnd)
{
    CClientOptions *options = g_ClientOptions;
    g_lowEndHardwareMode = lowEnd;
    if (lowEnd)
    {
        SetGraphicsDetailLevel(0);
        if (options != 0)
        {
            options->graphicsDetailLevel.Set(0);
            options->forceLowSettings.Set(true);
            return;
        }
    }
    else if (options != 0)
    {
        options->forceLowSettings.Set(false);
    }
}

namespace Renderer
{
void ProcessFBEffectRequests();

void SetDepthPassColorWrite(unsigned char enable);

void SelectDepthPath();

} // namespace Renderer

static __forceinline Renderer::FrameBufferEffect *FindEffectByName(const ECBase::ECString &name)
{
    return Renderer::FindFrameBufferEffect(const_cast<ECBase::ECString *>(&name));
}

// FUNCTION: 0x00459230
void Renderer::SelectDepthPath()
{
    FrameBufferEffect *fx;
    {
        fx = FindEffectByName(L"da_depth");
    }
    if (fx == 0)
    {
        {
            QueueFBEffectRequest(reinterpret_cast<FrameBufferEffect *>(fx), L"da_depth", L"da_depth");
        }
        ProcessFBEffectRequests();
        {
            fx = FindEffectByName(L"da_depth");
        }
        if (fx == 0)
        {
            return;
        }
    }
    D3DDriver::D3DGraphicsDriverManager *m = D3DDriver::D3DGraphicsDriverManager::Get();
    Graphics::GraphicsDriver *dev = m->GetCurrentDriver();
    Graphics::GraphicsCapabilitiesDriver *caps = dev->GetCapabilities();
    bool cond = (g_ClientOptions != 0) && g_ClientOptions->disableMRT.Get();
    if ((g_multisampleRequest > 0u || cond || caps->aaOverrideEnabled != 0) == true)
    {
        SetDepthPassColorWrite(1);
        fx->SetEnabled(false);
    }
    else
    {
        SetDepthPassColorWrite(0);
        fx->SetEnabled(true);
    }
}

namespace Renderer
{
void ReleaseDriverManagerObject();

}

// FUNCTION: 0x004593C0
void Renderer::ReleaseDriverManagerObject()
{
    D3DDriver::D3DGraphicsDriverManager::Get()->DestroyDriver();
}

// FUNCTION: 0x004593D0
void Renderer::Renderer::Destroy(void *obj)
{
    delete static_cast<Renderer *>(obj);
}

// FUNCTION: 0x004593F0
void Renderer::Renderer::SetClearFlags(unsigned int *flags)
{
    clearFlags = *flags;
}

// FUNCTION: 0x00459400
void Renderer::Renderer::RecoverDevice()
{
    device->ResetDevice();
    TexManager::TextureManager::Get()->ReloadTextures(true);
    CreateMainRenderTarget(1);
    if (g_graphics != 0)
    {
        g_graphics->MarkMixGuiMoviesDirty();
    }
}

// FUNCTION: 0x00459440
void Renderer::Renderer::PresentSurface()
{
    if (surface0C != 0)
    {
        static_cast<Graphics::GraphicsDriver *>(Graphics::GetCurrentDriver())->PresentSurface(surface0C);
    }
}

// FUNCTION: 0x00459460
void Renderer::Renderer::PresentSurfaceRect(int a, int b, int c, int d, int e)
{
    if (surface0C != 0)
    {
        device->PresentSurfaceRect(surface0C, a, b, c, d, e);
    }
    if (!g_graphics->GetFlag_0xCB())
    {
        TexManager::TextureManager::Get()->ReloadTextures(true);
        Graphics::MaterialManager::Get()->ReloadShaders();
    }
}

// FUNCTION: 0x004594D0
void Renderer::Renderer::ResetDisplay()
{
    if (GetMoviePlayer() != 0)
    {
        GetMoviePlayer()->SetHidden(true);
    }
    device->ToggleFullscreen();
    TexManager::TextureManager::Get()->ReloadTextures(true);
    CreateMainRenderTarget(2);
    if (g_graphics != 0)
    {
        g_graphics->MarkMixGuiMoviesDirty();
    }
    Graphics::MaterialManager::Get()->ReloadShaders();
    if (GetMoviePlayer() != 0)
    {
        GetMoviePlayer()->OnDeviceReset();
        GetMoviePlayer()->SetHidden(false);
    }
}

// FUNCTION: 0x00459570
bool Renderer::Renderer::AttachWindow(void *hwnd, int *width, int *height, int flag)
{
    Graphics::GetSubmitDriver()->DestroySwapChain((Graphics::SwapChain *)surface0C);
    g_graphics->WaitForRenderThread();
    surface0C = 0;
    ShowWindow((HWND)hwnd, 1);
    if (flag46 == 0)
    {
        device->SetDisplayMode(width, height, *reinterpret_cast<bool *>(&flag));
        TexManager::TextureManager::Get()->ReloadTextures(true);
    }
    if (flag46 == 1)
    {
        surface0C = device->CreateSwapChain((HWND__ *)hwnd, *width, *height, 1, 1, 0);
    }
    else
    {
        surface0C = device->CreateDefaultSwapChain(0);
    }
    return true;
}

// FUNCTION: 0x00459610
void Renderer::Renderer::AddFrameBufferEffect(void *effect)
{
    frameEffects.Add(effect, 1);
}

// FUNCTION: 0x00459630
void Renderer::Renderer::DrawPhysicsDebug()
{
    Physics::PhysicsManager *mgr = Physics::PhysicsManager::Get();
    if (mgr->IsDebugVisualizationEnabled())
    {
        void *context = ::Renderer::GetViewState();
        Physics::DebugLineBatch::Get()->Draw(physicsDebugMaterial, context);
    }
}

// From src/Rendering/0x00459660_Renderer_ResolveCamera.cpp
class SceneNode
{
  public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void slot19();
    virtual void slot20();
    virtual void slot21();
    virtual void slot22();
    virtual void slot23();
    virtual void slot24();
    virtual void slot25();
    virtual int GetNodeKind();
    void *camera; // 0x04
};

namespace Renderer
{
void *ResolveCamera(void *node);

}

// FUNCTION: 0x00459660
void *__cdecl Renderer::ResolveCamera(void *node)
{
    SceneNode *n = (SceneNode *)node;
    void *result = 0;
    if (n != 0)
    {
        if (n->GetNodeKind() != 0 && n->GetNodeKind() != 1)
        {
            if (n->GetNodeKind() == 2)
            {
                result = n->camera;
            }
        }
        else
        {
            result = n;
        }
    }
    return result;
}

// FUNCTION: 0x004597B0
void Renderer::Renderer::SetClearColor(const ClearColor &rgba)
{
    clearColor = rgba;
}

// FUNCTION: 0x004597D0
void Renderer::Renderer::ApplyCamera(void *camera, void *viewState)
{
    ICameraInternal *cam = static_cast<ICameraInternal *>(camera);
    cam->ApplyViewport();
    SpeedTree::SetCameraAndLodFactor(cam);

    RenderContext *context = static_cast<RenderContext *>(viewState);
    Math::Matrix4x4f buffer;
    // VC8 returns the projection in caller storage and returns the storage
    // address in EAX.
    typedef Math::Matrix4x4f *(__thiscall * ProjectionGetter)(ICameraInternal *, Math::Matrix4x4f *);
    ProjectionGetter *slots = *reinterpret_cast<ProjectionGetter **>(cam);
    Math::Matrix4x4f *projection = slots[34](cam, &buffer);
    context->projection[0] = projection->row[0];
    context->projection[1] = projection->row[1];
    context->projection[2] = projection->row[2];
    context->projection[3] = projection->row[3];
    context->SetViewMatrix(cam->GetViewMatrix(buffer.m));
    static_cast<ICameraInternal *>(viewState)->ICameraInternal::SetFloat13C(cam->GetFloat138());
}

// FUNCTION: 0x00459860
void Renderer::Renderer::CollectResourceFootprint(int arg)
{
    if (synch14.IsValid())
    {
        static_cast<Graphics::Texture *>(synch14.Get())->CollectResourceFootprint(arg);
    }
    if (synch20.IsValid())
    {
        static_cast<Graphics::Texture *>(synch20.Get())->CollectResourceFootprint(arg);
    }
}

// FUNCTION: 0x004598A0
void Renderer::Renderer::Clear()
{
    if (clearFlags != 0)
    {
        Graphics::GraphicsDriver *drv = (Graphics::GraphicsDriver *)Graphics::GetCurrentDriver();
        drv->SetClearColor(clearColor.r, clearColor.g, clearColor.b, clearColor.a);
        drv = (Graphics::GraphicsDriver *)Graphics::GetCurrentDriver();
        drv->Clear(clearFlags);
    }
}

// FUNCTION: 0x004598F0
void Renderer::Renderer::EndRender(void *camera)
{
    if (camera != 0)
    {
        g_currentFrameBufferEffects = savedFrameEffects;
        if (flag45 != 0)
        {
            void *resolved = ResolveCamera(camera);
            ApplyCamera(resolved, GetViewState());
            DrawPhysicsDebug();
        }
    }
    if (r10 != 0)
    {
        r10->MarkUnbound();
        if (r10 != 0)
        {
            r10->vf18();
        }
    }
    g_lastAppliedMaterialPass = 0;
}

// FUNCTION: 0x00459B00
void Renderer::Renderer::BeginRender(void *camera)
{
    Graphics::GraphicsDriver *drv = static_cast<Graphics::GraphicsDriver *>(Graphics::GetCurrentDriver());
    g_rendererSceneEnabled = flag7C;
    void *cam = ResolveCamera(camera);
    if (surface0C != 0)
    {
        drv->BindSwapSurface(surface0C);
    }
    else
    {
        drv->SetRenderTargetTexture(r10, 0, true, true);
    }
    if (camera != 0)
    {
        ApplyCamera(cam, GetViewState());
        savedFrameEffects = g_currentFrameBufferEffects;
        FrameBufferEffects *fe = &frameEffects;
        unsigned count = fe->effects.RawLast() - fe->effects.RawFirst();
        if (fe->effects.RawFirst() != 0 && count > 0)
        {
            g_currentFrameBufferEffects = fe;
        }
    }
}

// FUNCTION: 0x00459B90
void Renderer::Renderer::RenderMovieFrame()
{
    if (moviePlayer78 != 0)
    {
        moviePlayer78->Update(false);
        BeginRender(0);
        moviePlayer78->Draw();
        EndRender(0);
    }
}

// FUNCTION: 0x00459D90
void Renderer::Renderer::RemoveFrameBufferEffect(void *effect)
{
    FrameBufferEffect *value = static_cast<FrameBufferEffect *>(effect);
    frameEffects.effects.RemoveValue(value);
}

// FUNCTION: 0x0045A3B0
Renderer::ShaderParameterList::ShaderParameterList(unsigned int count)
{
    if (count > 0)
    {
        resize(count);
    }
}

// FUNCTION: 0x0045A410
void Renderer::ShaderParameterList::Clear(bool releaseMemory)
{
    if (releaseMemory)
    {
        erase(begin(), end());
        std::vector<ShaderParameter>().swap(*this);
    }
    else
    {
        if (!empty())
        {
            resize(0);
        }
    }
}

// FUNCTION: 0x0045A4F0
void Renderer::Renderer::QueueScreenshot(const ShaderParameter &param)
{
    vec2C.push_back(param);
}

namespace Renderer
{
static __forceinline const ShaderParameter &ScreenshotAt(const ShaderParameterList &queue, unsigned index)
{
    if (index < queue.size())
        return queue[index];
    return VectorAtOrEmpty<ShaderParameter>::s_default;
}

static __forceinline void SaveRenderTarget(Renderer *renderer, Graphics::GraphicsDriver *driver, unsigned i,
                                           const ECBase::ECString &name)
{
    driver->SaveToFileOther(renderer->GetRenderTarget(), name, ScreenshotAt(renderer->vec2C, i).imageFormat,
                            ScreenshotAt(renderer->vec2C, i).crop, ScreenshotAt(renderer->vec2C, i).imageInfo);
}

// FUNCTION: 0x0045A500
void Renderer::SaveQueuedScreenshots()
{
    for (unsigned i = 0; i < vec2C.size(); ++i)
    {
        Graphics::GraphicsDriver *driver = static_cast<Graphics::GraphicsDriver *>(Graphics::GetCurrentDriver());
        if (GetRenderTarget())
        {
            SaveRenderTarget(this, driver, i, ScreenshotAt(vec2C, i).name.c_str());
        }
        else
        {
            driver->SaveToFile(GetSwapChain(), ScreenshotAt(vec2C, i).name, ScreenshotAt(vec2C, i).imageFormat,
                               ScreenshotAt(vec2C, i).captureMode, ScreenshotAt(vec2C, i).crop,
                               ScreenshotAt(vec2C, i).imageInfo, ScreenshotAt(vec2C, i).saveAsynchronously);
        }
    }
    vec2C.Clear(false);
}

} // namespace Renderer

// FUNCTION: 0x0045A7E0
Renderer::Renderer::Renderer(Graphics::GraphicsDriver *dev, int a2, int a3, int a4, unsigned char a5, unsigned char a6,
                             unsigned char a7, unsigned char a8, bool a9)
    : device(dev), synch14(0), synch20(0), physicsDebugMaterial(0), vec2C(0), consoleFont(0), flag41(1), flag44(1),
      flag45(a5), flag46(a6), frameEffects((InitializeClearColor(clearColor), 3)), savedFrameEffects(0),
      moviePlayer78(0), flag7C(1)
{
    driverManager = D3DDriver::D3DGraphicsDriverManager::Get();
    if (driverManager != 0 && device != 0)
    {
        if (flag46 == 1)
        {
            surface0C = device->CreateSwapChain(reinterpret_cast<HWND>(a2), a3, a4, true, 1, a9);
        }
        else
        {
            surface0C = device->CreateDefaultSwapChain(a9);
        }
        clearFlags = 1;
        if (a7 != 0)
        {
            clearFlags = 3;
            device->SetClearDepth(1.0f);
        }
        if (a8 != 0)
        {
            clearFlags |= 4;
            device->SetClearStencil(0x7f);
        }
        synch14 = static_cast<void *>(0);
        r10 = 0;
        synch20 = static_cast<void *>(0);
        unk1C = 0;
        flag40 = true;
        if (device != 0 && a5 == 1)
        {
            Graphics::MaterialObjectManager *manager = Graphics::MaterialObjectManager::Get();
            delete physicsDebugMaterial;
            physicsDebugMaterial =
                static_cast<Graphics::MaterialObjectInstance *>(manager->CreateInstance(&s_physicsMaterialName));
            if (physicsDebugMaterial != 0)
            {
                reinterpret_cast<MaterialObjectRef *>(physicsDebugMaterial)->SelectSemantic(&s_physicsSemanticName);
            }
            moviePlayer78 = new MoviePlayerInternal(device);
        }
    }
}

// FUNCTION: 0x0045A9C0
bool Renderer::Renderer::IsValid()
{
    return flag40;
}

// FUNCTION: 0x0045A9D0
bool Renderer::Renderer::IsFullScreen()
{
    const DisplaySettings *s = &static_cast<const DisplaySettings &>(device->GetDisplaySettings());
    return s->windowed == false;
}

// FUNCTION: 0x0045A9F0
Renderer::Renderer::Renderer(Graphics::GraphicsDriver *dev, Multithreading::SynchSafePointer<void> target)
    : driverManager(0), device(dev), surface0C(0), r10(0), synch14(target), unk1C(0), synch20(0),
      physicsDebugMaterial(0), vec2C(0), consoleFont(0), flag40(false), flag41(1), flag42(0), flag43(0), flag44(1),
      flag45(0), flag46(0), clearFlags(3), unk4C(0), frameEffects((InitializeClearColor(clearColor), 3)),
      moviePlayer78(0), flag7C(1)
{
    r10 =
        device->CreateTextureRenderTarget(static_cast<Graphics::Texture *>(synch14.Get())->GetNativeTexture(), 2, 0x1c);
    device->SetClearDepth(1.0f);
    flag40 = true;
}

// FUNCTION: 0x0045AB20
Renderer::Renderer::Renderer(void *dev)
    : driverManager(0), device(static_cast<Graphics::GraphicsDriver *>(dev)), synch14(0), unk1C(0), synch20(0),
      physicsDebugMaterial(0), vec2C(0), consoleFont(0), flag40(true), flag41(0), flag42(1), flag43(1), flag44(0),
      flag45(0), frameEffects((InitializeClearColor(clearColor), 3))
{
    moviePlayer78 = 0;
    flag7C = 1;
    clearFlags = 6;
    r10 = device->CreateBackBufferRenderTarget(0, 0);
    surface0C = device->CreateDefaultSwapChain(false);
    consoleFont = new GraphicsStructures::Font(device, r10->GetHeight(), r10->GetWidth());
    static_cast<Console::Console *>(Console::Console::Get())->SetFont(consoleFont);
}

// FUNCTION: 0x0045AC70
Renderer::Renderer::~Renderer()
{
    if (moviePlayer78 != 0)
    {
        delete moviePlayer78;
        moviePlayer78 = 0;
    }
    delete physicsDebugMaterial;
    physicsDebugMaterial = 0;
    if (surface0C != 0)
    {
        Graphics::GetSubmitDriver()->DestroySwapChain(surface0C);
    }
    Graphics::GetSubmitDriver()->DestroyRenderTarget(r10);
    Graphics::GetSubmitDriver()->DestroyRenderTarget(unk1C);
    r10 = 0;
    synch14 = static_cast<void *>(0);
    unk1C = 0;
    synch20 = static_cast<void *>(0);
    delete consoleFont;
    device = 0;
}

// FUNCTION: 0x0045AD90
void *Renderer::Renderer::GetTargetTexture(void *out)
{
    volatile int dummy = 0;
    Multithreading::SynchSafePointer<void> *p = (Multithreading::SynchSafePointer<void> *)out;
    p->CopyFrom(synch14);
    return out;
}

namespace Renderer
{
// FUNCTION: 0x0045ADB0
Renderer *__cdecl CreateRenderer(Graphics::GraphicsDriver *driver, void *window, void *name, int width, int height,
                                 int unused1, int unused2, int depth, int stencil, int offscreen, bool flags)
{
    Renderer *renderer =
        new Renderer(driver, reinterpret_cast<int>(window), width, height, 1, offscreen, depth, stencil, flags);
    if (!renderer->IsValid())
    {
        delete renderer;
        return 0;
    }
    return renderer;
}

} // namespace Renderer

// FUNCTION: 0x0045AE70
::Renderer::Renderer *__cdecl Renderer::Renderer::CreateForTexture(
    Graphics::GraphicsDriver *device, const Multithreading::SynchSafePointer<void> &smartPtr)
{
    ::Renderer::Renderer *r = new ::Renderer::Renderer(device, smartPtr);
    if (!r->IsValid())
    {
        delete r;
        return 0;
    }
    return r;
}

namespace Renderer
{
// FUNCTION: 0x0045AF20
Renderer *__cdecl CreateOverlayRenderer(Renderer *mainRenderer)
{
    Renderer *renderer = new Renderer(mainRenderer->device);
    if (!renderer->IsValid())
    {
        delete renderer;
        return 0;
    }
    return renderer;
}

// FUNCTION: 0x0045AFE0
unsigned int GetMinOfLimits(void)
{
    unsigned int a = g_multisampleLimit;
    unsigned int b = g_multisampleRequest;
    if (a < b)
        return a;
    return b;
}

// FUNCTION: 0x0045B000
inline __declspec(noinline) void *__cdecl GetViewState()
{
    return &g_viewState;
}

} // namespace Renderer

extern bool g_umbraInitialized;

extern bool g_umbraDrawDisabled;

extern Renderer::IUmbraRenderer *g_pUmbraRenderer;

extern Renderer::EclipseUmbraServices *g_umbraServices;

namespace Renderer
{
SubmissionQueue *g_umbraSubmissionQueue;

extern bool g_umbraSkippedForMultiGpu;

void InitUmbra(bool toolset);

void ShutdownUmbra();

} // namespace Renderer

// FUNCTION: 0x0045B010
void Renderer::ShutdownUmbra()
{
    if (g_umbraInitialized != false)
    {
        g_umbraInitialized = false;
        Umbra::Library::exit();
        Graphics::GraphicsDriver *dev = D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver();

        dev->DestroyUmbraRenderer(g_pUmbraRenderer);
        g_pUmbraRenderer = 0;
        if (g_umbraServices != 0)
        {
            delete g_umbraServices;
        }
        g_umbraServices = 0;
        if (g_umbraSubmissionQueue != 0)
        {
            delete g_umbraSubmissionQueue;
        }
        g_umbraSubmissionQueue = 0;
    }
}

// From src/Core/0x0045B080_Math_Vector4f_DistanceSquared.cpp
// FUNCTION: 0x0045B080
float Math::Vector4f::DistanceSquared(const Vector4f *a, const Vector4f *b)
{
    __m128 va = _mm_load_ps(&a->x);
    __m128 vb = _mm_load_ps(&b->x);
    __m128 d = _mm_sub_ps(va, vb);
    __declspec(align(16)) float r[4];
    _mm_store_ps(r, d);
    float s = (r[1] * r[1] + r[0] * r[0]) + r[2] * r[2];
    return s;
}

namespace Renderer
{
// FUNCTION: 0x0045B0F0
bool NodePositionDistanceLess::operator()(Graphics::IRenderableNode *a, Graphics::IRenderableNode *b)
{
    Vec4 pb;
    Vec4 ref;
    Vec4 pa;
    ref.x = x;
    ref.y = y;
    ref.z = z;
    pa.x = 0.0f;
    pa.y = 0.0f;
    pa.z = 0.0f;
    pb.x = 0.0f;
    pb.y = 0.0f;
    pb.z = 0.0f;
    a->GetWorldPosition(&pa.x);
    b->GetWorldPosition(&pb.x);
    __m128 r = *(__m128 *)&ref;
    *(__m128 *)&ref = _mm_sub_ps(*(__m128 *)&pa, r);
    *(__m128 *)&pb = _mm_sub_ps(*(__m128 *)&pb, r);
    float dA = (ref.y * ref.y + ref.x * ref.x) + ref.z * ref.z;
    float dB = (pb.y * pb.y + pb.x * pb.x) + pb.z * pb.z;
    return dA > dB;
}

// FUNCTION: 0x0045B1E0
void __cdecl ResolveUmbraDepthPassIds(bool flag)
{
    g_umbraDrawDisabled = flag;
    ECBase::ECString depthWrite(L"DepthWrite");
    ECBase::ECString opaque(L"OpaqueDepthWrite");
    ECBase::ECString lowLod(L"DepthWriteLowLOD");
    int a = Graphics::MaterialSemantic::NameToId(depthWrite);
    int b = Graphics::MaterialSemantic::NameToId(opaque);
    int c = Graphics::MaterialSemantic::NameToId(lowLod);
    static_cast<SubmissionQueueNULL *>(g_umbraSubmissionQueue)->f8 = a;
    static_cast<SubmissionQueueNULL *>(g_umbraSubmissionQueue)->fC = b;
    static_cast<SubmissionQueueNULL *>(g_umbraSubmissionQueue)->f10 = c;
}

} // namespace Renderer

// From src/Rendering/0x0045B3B0_Renderer_TransformDistanceLess_operator.cpp
// FUNCTION: 0x0045B3B0
bool Renderer::TransformDistanceLess::operator()(Graphics::IRenderableNode *a, Graphics::IRenderableNode *b)
{
    DistanceVec4 self(x, y, z);
    DistanceVec4 pa3 = TranslationOf(a->GetWorldMatrix());
    DistanceVec4 pa;
    pa.x = pa3.x;
    pa.y = pa3.y;
    pa.z = pa3.z;
    DistanceVec4 pb3 = TranslationOf(b->GetWorldMatrix());
    DistanceVec4 pb;
    pb.x = pb3.x;
    pb.y = pb3.y;
    pb.z = pb3.z;
    __m128 da = _mm_sub_ps(*(__m128 *)&pa, *(__m128 *)&self);
    __m128 db = _mm_sub_ps(*(__m128 *)&pb, *(__m128 *)&self);
    DistanceVec4 va;
    DistanceVec4 vb;
    *(__m128 *)&va = da;
    *(__m128 *)&vb = db;
    float la = va.x * va.x + va.y * va.y + va.z * va.z;
    float lb = vb.x * vb.x + vb.y * vb.y + vb.z * vb.z;
    return la < lb;
}

// FUNCTION: 0x0045B4D0
void Renderer::InitUmbra(bool toolset)
{
    if (!g_umbraInitialized)
    {
        Graphics::GraphicsDriver *driver = static_cast<Graphics::GraphicsDriver *>(Graphics::GetDirectDriver());
        g_pUmbraRenderer = static_cast<IUmbraRenderer *>(driver->GetUmbraRenderer());
        if (toolset)
            g_umbraServices = new EclipseToolsetUmbraServices(g_pUmbraRenderer);
        else
            g_umbraServices = new EclipseUmbraServices(g_pUmbraRenderer);
        Umbra::Library::init(static_cast<Umbra::LibraryDefs::MatrixFormat>(0),
                             static_cast<Umbra::LibraryDefs::Configuration>(1), g_umbraServices);
        g_umbraInitialized = true;
        g_umbraSubmissionQueue = new SubmissionQueueNULL();
        ResolveUmbraDepthPassIds(false);
        Graphics::GraphicsCapabilitiesDriver *caps = driver->GetCapabilities();
        g_umbraSkippedForMultiGpu = caps->gpuCount > 1;
    }
    static_cast<Console::Console *>(Console::Console::Get())->SetField_0x7C(reinterpret_cast<int>(&g_viewState));
}

// FUNCTION: 0x0045BDB0
void Renderer::EclipseUmbraCommander::DrawVisible()
{
    if (!g_umbraDrawDisabled)
    {
        unsigned int *begin;
        unsigned int *end;
        Graphics::GraphicsDriver *driver = static_cast<Graphics::GraphicsDriver *>(Graphics::GetCurrentDriver());
        unsigned int samples = g_multisampleLimit;
        if (samples >= g_multisampleRequest)
            samples = g_multisampleRequest;
        if (samples > 0 || driver->GetCapabilities()->aaOverrideEnabled != 0)
            driver->SetRenderState(0x1e, 1);

        Graphics::ISceneInstance *scene = static_cast<Eclipse::IGraphics *>(g_graphics)->GetCurrentScene();
        ICameraInternal *view = static_cast<ICameraInternal *>(ResolveCamera(scene->GetCamera()));
        LightManagerDefault *lights = static_cast<LightManagerDefault *>(scene->GetManager(1));
        lights->BeginUpdate(scene, view);
        v2.GetRange(&begin, &end);
        for (unsigned int *it = begin; it < end; ++it)
            lights->ChooseLightsOf(reinterpret_cast<LightSourceObject *>(*it));
        if (ShadowMaps::IsEnabled())
            ShadowMaps::CollectCasters(&v2);

        SubmissionQueue *queue = view->GetSubmissionQueue(0);
        queue->Clear();
        queue->AddAll(&v2);
        queue->Render(&g_viewState);
        g_pUmbraRenderer->FlushLines();
        driver->SetRenderState(0x1e, 0);
    }
}

// FUNCTION: 0x0045BEE0
void Renderer::EclipseUmbraCommander::DrawVisibleOnDirectDriver()
{
    if (g_finalScenePass)
    {
        Graphics::SelectRenderThreadDriver(true);
    }
    DrawVisible();
}

// From src/Rendering/0x0045C190_Renderer_SetDepthPassColorWrite.cpp
extern unsigned char g_depthPassColorWrite;

namespace Renderer
{
void __cdecl SetDepthPassColorWrite(unsigned char enable);

}

// FUNCTION: 0x0045C190
void __cdecl Renderer::SetDepthPassColorWrite(unsigned char enable)
{
    if (g_depthPassColorWrite != enable)
    {
        g_depthPassColorWrite = enable;
        static ECBase::ECString s_stateNames[3] = {
            ECBase::ECString(L"DepthPass.sta"),
            ECBase::ECString(L"ColorDepthPass.sta"),
            ECBase::ECString(L"ColorDepthPassTwoSided.sta"),
        };
        ECBase::ECString *name = s_stateNames;
        for (int i = 3; i != 0; name++, --i)
        {
            Multithreading::SynchSafePointer<Graphics::MaterialState> local =
                Graphics::MaterialStateManager::Get()->FindOrLoad((ECBase::ECString *)name);
            if (local.target != 0)
            {
                Graphics::DeviceStatePair *d = local.Get()->FindDeviceState(0x20);
                if (d != 0)
                {
                    d->second = g_depthPassColorWrite ? 0xf : 0;
                }
            }
        }
    }
}

// From src/Rendering/0x00472580_Renderer_StripHashComment.cpp
#pragma intrinsic(wcslen)

namespace Renderer
{
bool __stdcall StripHashComment(wchar_t *text);
}

// folded in the exe with Stub::NoOp_4 (0x00455850)
void Renderer::Renderer::vf08(int)
{
}

// folded in the exe with Stub::GetDword_0x10 (0x0041F050)
Graphics::RenderTarget *Renderer::Renderer::GetRenderTarget()
{
    return r10;
}

// folded in the exe with SmartData::Attribute::Get (0x0053CC40)
Graphics::SwapChain *Renderer::Renderer::GetSwapChain()
{
    return surface0C;
}
