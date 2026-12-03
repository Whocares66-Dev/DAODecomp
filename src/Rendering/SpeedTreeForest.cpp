// The original translation unit of the object 0x0052D6D0..0x00537710 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

// Keep this expression at x87 precision until the result is passed to SetLod.
#define SPEEDTREE_LOD_MAX(value, low) ((value) > (low) ? (value) : (low))
#define SPEEDTREE_LOD_MIN(value, high) ((value) < (high) ? (value) : (high))
#ifndef WIN32
#define WIN32
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include "VC8StringOperations.h"
#include <vector>
#include "Graphics/MaterialTextureDeclaration.h"
// The executable calls this VC8 vector member out of line.
template <> std::vector<Graphics::MaterialTextureDeclaration>::~vector();
#include "SpeedTree.h"
#include "CClientExoApp.h"
#include "CSpeedTreeRT.h"
#include "ECSpeedTreeAllocator.h"
#include "Eclipse/IGraphicsInternal.h"
#include "GraphicsStructures/SceneCamera.h"
#include "Renderer/ICameraInternal.h"
#include "Math/Matrix4x4f.h"
#include "SpeedTree/FartherFromPoint.h"
#include "ECBase/ECString.h"
#include "GraphicsStructures/SpeedTreeInstance.h"
#include "GraphicsStructures/SpeedTreeLibrary.h"
#include "GraphicsStructures/SpeedTreeModel.h"
#include "Math/Float4.h"
#include "Math/Vector3.h"
#include "Math/VectorUA4f.h"
#include <algorithm>
#include <math.h>

ECSpeedTreeAllocator g_speedTreeAllocator;

extern Math::Vector4f g_speedTreeCameraPosition;

Renderer::ICameraInternal *g_speedTreeCamera;

extern unsigned char g_captureMovie;

extern Eclipse::IGraphicsInternal *g_graphics;

extern float g_treeLodFactor;

namespace Math
{
void __cdecl FloatsToHalfFloats(unsigned short *dest, const float *source, unsigned int count);

}

#include <xmmintrin.h>

namespace SpeedTree
{
Math::VectorUA4f CameraAngles(0.0f, 0.0f, 0.0f, 1.0f); // 0x00C31708

}

#include "GraphicsStructures/LeafLod.h"
#include "GraphicsStructures/VertexElement.h"
#include "SmartData/Attribute.h"
#include "Graphics/MaterialSemantic.h" // verified class header (tools/adopt.py)
#include "Graphics/MaterialObjectInstance.h"
#include "Graphics/MaterialObjectManager.h"
#include "Graphics/MaterialPass.h"
#include "Graphics/MaterialTechnique.h"
#include <string.h>
#include "Graphics/GraphicsDriver.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include <d3d9.h>

namespace Math
{
void FloatsToHalfFloats(unsigned short *dest, const float *source, unsigned int count);

}

namespace Graphics
{
unsigned __int64 ParseMaterialCategory(const wchar_t *name);

}

extern float g_cutoffFade;

namespace String
{
void __cdecl StripPathAndExtension(ECBase::ECString *s);

}

namespace
{
__forceinline Graphics::MaterialObjectInstance *CreateMaterialInstance(Graphics::MaterialObjectManager *manager,
                                                                       const ECBase::ECString &name)
{
    return static_cast<Graphics::MaterialObjectInstance *>(
        manager->CreateInstance(const_cast<ECBase::ECString *>(&name)));
}

} // namespace

__forceinline void CopyVector(Math::VectorUA4f *dst, const Math::VectorUA4f &src)
{
    dst->Math::VectorUA4f::VectorUA4f(&src);
}

template __declspec(noinline) void std::vector<Math::Float4>::resize(size_type);

namespace GraphicsStructures
{
void GraphicsStructures::SpeedTreeModel::ScaleExtent(float *colors, float scale)
{
    if (colors)
    {
        colors[3] = scale * colors[3];
        colors[4] = scale * colors[4];
        colors[5] = scale * colors[5];
    }
}

} // namespace GraphicsStructures

#include "CSpeedWind.h"
#include "Resources.h"
#include <windows.h>
#include "GraphicsStructures/SpeedTreeModel/KindGeometry.h"
#include "GraphicsStructures/SpeedTreeModel/LodMeshArray.h"
#include "Renderer/RenderContext.h"

extern const unsigned int DAT_00AF046C;

bool g_inUmbraDepthPass;

__declspec(noinline) inline void GraphicsStructures::SpeedTreeInstance::GetKindLod(int kind, int *level, float *alpha,
                                                                                   int slot)
{
    switch (kind)
    {
    case 1:
        *level = branchLod;
        *alpha = kindAlpha[0] / 255.0;
        return;
    case 2:
        *level = frondLod;
        *alpha = kindAlpha[1] / 255.0;
        return;
    case 4:
    case 8:
        *level = leafLod[slot];
        *alpha = kindAlpha[slot + 2] / 255.0;
        return;
    }
}

#include "Physics/PhysicsObject.h"
#include "Physics/ShapePrototype.h"
#include "Physics/SphereShapePrototype.h"
#include "Physics/CapsuleShapePrototype.h"
#include "Physics/RigidBodyPrototype.h"
#include "Physics/IPhysicsScene.h"
#include "Physics/BoxShapePrototype.h"

extern float g_treeLodDistances;

extern float DAT_00bf73e4;

extern float DAT_00bf73e8;

extern float DAT_00bf73ec;

namespace Math
{
float __cdecl FastSqrt(float x);

__forceinline Vector4f operator-(const Vector4f &a, const Vector4f &b)
{
    Vector4f r;
    r.v = _mm_sub_ps(a.v, b.v);
    return r;
}

__forceinline Vector4f operator+(const Vector4f &a, const Vector4f &b)
{
    Vector4f r;
    r.v = _mm_add_ps(_mm_load_ps(&a.x), _mm_load_ps(&b.x));
    return r;
}

__forceinline Vector4f operator*(const Vector4f &a, double s)
{
    Vector4f r;
    r.x = a.x * s;
    r.y = a.y * s;
    r.z = a.z * s;
    return r;
}

__forceinline Vector4f operator*(const Vector4f &a, float s)
{
    Vector4f r;
    r.x = s * a.x;
    r.y = s * a.y;
    r.z = s * a.z;
    return r;
}

} // namespace Math


struct __declspec(align(16)) V3
{
    float x, y, z;
    __forceinline void Set(float a, float b, float c)
    {
        x = a;
        y = b;
        z = c;
    }
};

struct V4
{
    float x, y, z, w;
    __forceinline void Set(float a, float b, float c)
    {
        x = a;
        y = b;
        z = c;
    }
};

struct __declspec(align(16)) A16
{
    float v[4];
};

extern "C"
{
    __int64 __cdecl _time64(__int64 *timer);

    void __cdecl srand(unsigned int seed);

    int __cdecl rand();
}

#include "Stub.h"

float g_treeLodDistances = 15.0f;

float DAT_00bf73e4 = 20.0f;

float DAT_00bf73e8 = 35.0f;

float DAT_00bf73ec = 120.0f;

unsigned int GraphicsStructures::SpeedTreeInstance::s_windCounter;

#include "dao_vc8_intrin.h"
#include "Graphics/Batch.h"
#include "Renderer/ObjectNodeLightReference.h"
#include "GraphicsStructures/SpeedTreeForest.h"
#include "D3DDriver/D3DVertexStreamDriver.h"
#include "D3DDriver/D3DIndexStreamDriver.h"
#include "GraphicsStructures/ObjectNodeLightProbe.h"
#include "Graphics/ISceneInstance.h"
#include "Renderer/LightManagerDefault.h"
#include "Renderer/LightSlot.h"
#include "Renderer/VertexStreamList.h"
#include "String/String.h"
#include "GraphicsStructures/BillboardVertex.h"

// The forest destructor inlines the array destructor and calls vector::_Tidy.
template __declspec(noinline) __declspec(nothrow) void std::vector<
    GraphicsStructures::SpeedTreeForest::ModelGroup *>::_Tidy();

template <> __forceinline ECBase::ECDynArray<GraphicsStructures::SpeedTreeForest::ModelGroup *>::~ECDynArray()
{
}

// The exe calls these out of line (empty 0x0086BEE0, folded across pointer
// element types).
template __declspec(noinline) bool std::vector<GraphicsStructures::SpeedTreeInstance *>::empty() const;

extern ECBase::ECDynArray<GraphicsStructures::SpeedTreeInstance *> g_fadedTreeInstances;

namespace
{
__forceinline int GetLightKind(GraphicsStructures::ILight *light)
{
    typedef int(__thiscall * LightKind)(GraphicsStructures::ILight *);
    return (*reinterpret_cast<LightKind **>(light))[4](light);
}

template <class T> __forceinline T *GetData(ECBase::ECDynArray<T> &a)
{
    return a.size() ? &*a.begin() : 0;
}

} // namespace

// Out-of-line bodies of SpeedTreeInstance's accessors: Cull's register use
// relies on them being in this unit.
__declspec(noinline) bool GraphicsStructures::SpeedTreeInstance::IsActive()
{
    return unk8;
}

__declspec(noinline) void GraphicsStructures::SpeedTreeInstance::SetVisible(bool visible)
{
    if (visible)
    {
        flags |= 2;
        return;
    }
    flags &= ~2u;
}

Math::Vector4f g_speedTreeCameraPosition;

extern Renderer::ICameraInternal *g_speedTreeCamera;

unsigned char g_captureMovie;

extern bool g_inUmbraDepthPass;

extern unsigned char g_depthPassColorWrite;

extern bool g_shadowPartitionActive;

__declspec(noinline) void GraphicsStructures::SpeedTreeInstance::WriteBillboardLod(void *vertices)
{
    float *v = static_cast<float *>(vertices);
    v[0x1C / 4] = billboardFade;
    v[0x6C / 4] = billboardFade;
    v[0xBC / 4] = billboardFade;
    v[0x10C / 4] = billboardFade;
}

#include <new>
#include "GraphicsStructures/SpeedTreeWorld.h"
#include "Math/Vector4f.h"

// Storage stays with the caller if construction throws. VC8 otherwise emits
// an unwind handler for the standard placement delete.

namespace
{
enum InPlace
{
    inPlace
};

} // namespace

__forceinline void *operator new(size_t, void *storage, InPlace) throw()
{
    return storage;
}

extern float g_debugSpeedTreeWorldTime;

#include "GraphicsStructures/SpeedTreeWorld/WindProxy.h"
#include "Quaternion.h"
#include "Math/Vector3f.h"

static __forceinline float TwiceDiffTimes(float a, float b, float c)
{
    return (a - b) * 2.0 * c;
}

__forceinline void *operator new(unsigned int, Math::Vector4f *storage)
{
    return storage;
}

struct __declspec(align(16)) QuatCrossVec
{
    float x, y, z, w;
};

static __forceinline float RotationDot(const Quaternion &a, const Quaternion &b)
{
    const double ax = a.x;
    const double bw = b.w;
    return ax * b.x + a.y * b.y + a.z * b.z + a.w * bw;
}

static __forceinline void BlendRotations(Quaternion *out, const Quaternion *a, const Quaternion *b, float fromWeight,
                                         float toWeight)
{
    const double aX = fromWeight * a->x;
    const double bX = b->x * toWeight;
    out->x = bX + aX;
    out->y = fromWeight * a->y + toWeight * b->y;

    const double bZ = toWeight * b->z;
    out->z = a->z * fromWeight + bZ;

    const float &aW = a->w;
    const double bW = toWeight * b->w;
    out->w = bW + fromWeight * aW;
}

#include <sstream>
#include <vector>
#include "GraphicsStructures/Mesh.h"

extern ECBase::ECString g_emptyString;

typedef std::basic_stringstream<char, std::char_traits<char>, std::allocator<char> > SS;

template __declspec(noinline) void std::vector<Math::Float4>::resize(unsigned int n);

template __declspec(noinline) void std::vector<Math::VectorUA4f>::resize(unsigned int n);

template __declspec(noinline) void std::vector<float>::resize(unsigned int n);

template __declspec(noinline) void std::vector<GraphicsStructures::SpeedTreeModel *>::_Tidy() throw();

template <> __forceinline ECBase::ECDynArray<GraphicsStructures::SpeedTreeModel *>::~ECDynArray()
{
}

template __declspec(noinline) void std::vector<Renderer::VertexStreamEntry>::_Tidy() throw();

template <> __forceinline ECBase::ECDynArray<Renderer::VertexStreamEntry>::~ECDynArray()
{
}

template <class T> static __forceinline T *VectorData(std::vector<T> &values)
{
    if (!values.empty())
        return &*values.begin();
    return 0;
}

inline __declspec(noinline) Math::Sphere::Sphere() : center(0.0f, 0.0f, 0.0f)
{
    radius = 1.0f;
    Math::Vector4f t(0.0f, 0.0f, 0.0f);
    _mm_store_ps(&center.x, _mm_load_ps(&t.x));
}

inline __declspec(noinline) void Math::Sphere::Set(const __m128 *c, const float *r)
{
    radius = *r;
    _mm_store_ps(&center.x, *c);
}

inline __declspec(noinline) float __cdecl Math::Vector4f::Distance(const Vector4f &a, const Vector4f &b)
{
    __m128 d = _mm_sub_ps(a.v, b.v);
    float s = (d.m128_f32[1] * d.m128_f32[1] + d.m128_f32[0] * d.m128_f32[0]) + d.m128_f32[2] * d.m128_f32[2];
    return sqrtf(s);
}

inline __declspec(noinline) Math::Sphere &Math::Sphere::operator=(const Sphere &other)
{
    if (&other != this)
    {
        radius = other.radius;
        _mm_store_ps(&center.x, _mm_load_ps(&other.center.x));
    }
    return *this;
}

#include "Renderer/ISubmissionOperation.h"
#include "Renderer/SOSemanticOverride.h"
#include "Renderer/SOMaterialSort.h"
#include "Renderer/SOSMStartPartition.h"
#include "Renderer/SOSMStopPartition.h"
#include "Renderer/SOSMRenderFadedSpeedTrees.h"
#include "Renderer/SOSMBlurPartition.h"
#include "Renderer/SOSMBindBackbuffer.h"
#include "Renderer/SOSMResetInvisibles.h"
#include "Renderer/SOMaterialObjectInstanceOverride.h"
#include "Renderer/SOFBEffectEventTrigger.h"
#include "Renderer/SOFBEffectStage.h"
#include "Renderer/SODistanceSort.h"
#include "Graphics/IRenderableNode.h"
#include "MaterialObjectRef.h"
#include "SpeedTree/DrawFadedInstances.h"

class EffectName : public ECBase::ECString
{
  public:
    __forceinline EffectName(const wchar_t *s) : ECBase::ECString(s)
    {
    }
};

namespace Graphics
{
class RenderObject
{
  public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual MaterialObjectInstance *GetMaterialObjectInstance();
};

} // namespace Graphics

namespace Renderer
{
class RenderObject
{
  public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual MaterialObjectRef *GetMaterialObjectRef();
};

} // namespace Renderer

struct Matrix44
{
    float m[4][4];
};

class IRenderable
{
  public:
    virtual void Slot0();
    virtual void Slot1();
    virtual Matrix44 *GetTransform();
};

void __cdecl _invalid_parameter_noinfo();

class EyeTarget
{
  public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void SetEye(Vector3 *eye);
};

namespace Renderer
{
class ISortable
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual Graphics::MaterialObjectInstance *GetMaterial();
};

struct SOMaterialSortNodes
{
    int unk0;
    SQObject **first;
    SQObject **last;
};

namespace ShadowMaps
{
void StartPartition(void *partition);

void StopPartition();

void BlurPartition(void *partition);

void BindBackbuffer();

} // namespace ShadowMaps

void *GetViewState();

} // namespace Renderer

#include <stddef.h>

namespace
{
typedef Renderer::SOMaterialObjectInstanceOverride StdLayoutClass0;

typedef char StdOffset0_instanceOverride[offsetof(StdLayoutClass0, instanceOverride) == 0xC ? 1 : -1];

typedef char StdOffset0_enabled[offsetof(StdLayoutClass0, enabled) == 0x10 ? 1 : -1];

} // namespace

#include "GraphicsStructures/ObjectNode.h"
#include "Renderer/EclipseUmbraScene.h"
#include "GraphicsStructures/ObjectNodeMesh.h"
#include "GraphicsStructures/ObjectNodeCloth.h"
#include "Graphics/MaterialObject.h"
#include "Graphics/Material.h"
#include "Graphics/MaterialArtParameter.h"
#include "Graphics/MaterialArtTexture.h"
#include "ECBase/ECDynArray.h"

bool __cdecl MaskedFlagsDiffer(unsigned int mask, unsigned int a, unsigned int b);

#include <intrin.h>

__declspec(noinline) bool GraphicsStructures::SpeedTreeInstance::IsVisible()
{
    return visible;
}

__declspec(noinline) bool GraphicsStructures::SpeedTreeModel::IsEnabled() const
{
    unsigned char r = (unsigned char)(flags >> 0x1a);
    r = ~r;
    r = r & 1;
    return r;
}

using namespace GraphicsStructures;

ECBase::ECDynArray<GraphicsStructures::SpeedTreeInstance *> g_fadedTreeInstances(0);

using GraphicsStructures::SpeedTreeInstance;

using GraphicsStructures::SpeedTreeModel;

#include <NxPhysics.h>
#include "Achievement.h"
#include "AnimationEvent.h"
#include "AddInItem.h"
#include "AddInRecord.h"
#include "CCModule.h"
#include "ConversationRecord.h"
#include "CreatureProperty.h"
#include "CSAreaList.h"
#include "DADM/PacketBuffer.h"
#include "GameModePartyPicker.h"
#include "GameModeRequest.h"
#include "EC/Cutscene/Actor.h"
#include "GraphicsStructures/AgeMapKey.h"
#include "Graphics/MaterialShader.h"
#include <vector>
#include "Graphics/MaterialTextureDeclaration.h"
#include "GraphicsStructures/ModelExport.h"
#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/ObjectNodeEmitter.h"
#include "GraphicsStructures/ObjectNodeEmitterBlueprint.h"
#include "GUI/GUIPaperdoll.h"
#include "GUI/GUIScreenshotInfo.h"
#include "GUI/HeadPreset.h"
#include "HttpManager.h"
#include "LockerDownloadRequest.h"
#include "MapLocationConnection.h"
#include "MapTrailPoint.h"
#include "Math/CollisionOutputParameter.h"
#include "Multithreading/SynchSafePointer.h"
#include "Graphics/MaterialState.h"
#include "GraphicsStructures/Morph.h"
#include "Multithreading/TaskQueue.h"
#include "Offer.h"
#include "Online/DatedRecord.h"
#include "CameraControllerExplore.h"
#include "PartyMemberRecord.h"
#include "TintBlock.h"
#include "PRCDownloadingContent.h"
#include "PrereqItem.h"
#include "RIMTreeManager.h"
#include "ScriptVariableTable.h"
#include "TlkString.h"
#include "VfxManager.h"
#include "Animation/BlendNode.h"
#include "Animation/ClipContribution.h"
#include "GraphicsStructures/ExportValue.h"
#include "Multithreading/Thread.h"
#include "Renderer/FrameBufferFilter.h"
#include <utility>
using namespace Math;

class AchievementRecord;

class AbilityInstance;

class Alert;

class ArmyInfo;

class CCVisualEffect;

class Command;

class SaveFileInfo;

class IconFloaty;

class MessageFloaty;

class OffscreenIndicatorFloaty;

class ActionBarFloaty;

class StatsFloaty;

class SoundEventInstance;

class DebugWorldSpaceTextFloaty;

class PartyTacticEntry;

class PRCOffer;

class CGameEffect;

class SubAction;

namespace EC
{
class ChunkViewer;

}

namespace Graphics
{
class MaterialBuilderTemp;

}

namespace GraphicsStructures
{
class Mesh;

class ObjectBlueprint;

class ObjectNodeCrust;

class StreamDataXMLBuilder;

class XMLBuilder;

} // namespace GraphicsStructures

namespace Multithreading
{
class Thread;

}

namespace Renderer
{
struct LightState;

}

namespace Physics
{
template <class T> class PhysicsNxActorVariableSet;

template <class T> class PhysicsNxClothVariableSet;

} // namespace Physics

using ECBase::ECDynArray;

using ECBase::ECString;

using Multithreading::TaskQueue;

using SmartData::Attribute;

typedef Attribute<AbilityInstance *, SmartData::PointerMemberLookup> AbilityAttribute;

typedef Multithreading::SynchSafePointer<GraphicsStructures::ObjectBlueprint> BlueprintPointer;

typedef Multithreading::SynchSafePointer<Graphics::MaterialShader> ShaderPointer;

typedef Multithreading::SynchSafePointer<GraphicsStructures::Mesh> MeshPointer;

typedef std::pair<int, int> Resolution;

typedef std::pair<unsigned int, float> LodBand;

typedef std::pair<unsigned int, unsigned int> IdPair;

typedef VfxManager::KeptEffect VisualEffectEntry;

typedef std::pair<ECString, ECString> StringPair;

typedef GraphicsStructures::EmitterAttachmentShape AttachmentShape;

typedef GraphicsStructures::ExportValue ExportValue;

// The executable calls these VC8 vector members out of line.
template <> std::vector<ECString>::~vector();

template <>
std::vector<Graphics::MaterialTextureDeclaration> &std::vector<Graphics::MaterialTextureDeclaration>::operator=(
    const std::vector<Graphics::MaterialTextureDeclaration> &other);

template <>
std::vector<Attribute<TlkString> > &std::vector<Attribute<TlkString> >::operator=(
    const std::vector<Attribute<TlkString> > &other);

template <> std::vector<PrereqItem> &std::vector<PrereqItem>::operator=(const std::vector<PrereqItem> &other);

template <> std::pair<unsigned int, float>::pair();

template <> void std::vector<Resources>::resize(size_type, Resources);

template <> unsigned int &ECBase::ECDynArray<unsigned int>::operator[](unsigned int);

extern unsigned int DAT_00c33ae4;

template <> void std::vector<unsigned int>::push_back(const unsigned int &value);

template <> std::vector<BlueprintPointer>::iterator std::vector<BlueprintPointer>::erase(iterator first, iterator last);

template <> bool std::operator==(const std::vector<Attribute<ECString> > &, const std::vector<Attribute<ECString> > &);

template <class T> unsigned int ECBase::ECDynArray<T>::GetCount()
{
    return this->size();
}

template <class T> unsigned int ECBase::ECDynArray<T>::GetSize()
{
    return this->size();
}

template <class T> void ECBase::ECDynArray<T>::RemoveAt(unsigned int index)
{
    if (this->RawFirst() && index < this->size())
    {
        this->erase(this->begin() + index, this->begin() + index + 1);
    }
}

template <class T> int ECBase::ECDynArray<T>::IndexOf(const T &value)
{
    typename std::vector<T>::iterator it = std::find(this->begin(), this->end(), value);
    if (it == this->end())
    {
        return -1;
    }
    return it - this->begin();
}

template <class T> void ECBase::ECDynArray<T>::InsertAt(const T &value, unsigned int index)
{
    if (index < this->size())
    {
        this->insert(this->begin() + index, value);
    }
    else
    {
        this->push_back(value);
    }
}

template <class T> bool ECBase::ECDynArray<T>::IsEmpty()
{
    return this->InlineSize() == 0;
}

template <class T> void ECBase::ECDynArray<T>::ReserveIfAboveSize(unsigned int n)
{
    if (n > this->size())
    {
        this->reserve(n);
    }
}

template <class T> void ECBase::ECDynArray<T>::Reserve(unsigned int n)
{
    if (n > this->size())
    {
        this->reserve(n);
    }
}

template <class T> void *ECBase::ECDynArray<T>::GetAt(unsigned int index)
{
    if (index < this->size())
    {
        return &this->CheckedAt(index);
    }
    return &s_default;
}

template <class T> void ECBase::ECDynArray<T>::Resize(unsigned int count)
{
    this->resize(count);
}

struct Driver
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void DestroyBatch(void *b);
};

// FUNCTION: 0x0052D6D0
void SpeedTree::SetLightDirection(const float *param_1)
{
    struct __declspec(align(16)) VectorStorage
    {
        Vector3 xyz;
        float w;
    };
    VectorStorage in;
    in.xyz.x = param_1[0];
    in.xyz.y = param_1[1];
    in.xyz.z = param_1[2];
    VectorStorage out;
    Vector3 *n = Vector3::Normalized(&out.xyz, &in.xyz);
    *(__m128 *)&in = *(__m128 *)n;
    LightDirection.Set(in.xyz.x, in.xyz.y, in.xyz.z, 1.0f);
    float az = (float)atan2((double)LightDirection.y, (double)LightDirection.x);
    LightAzimuth = az * 57.29582595825195;
    float el = (float)asin((double)LightDirection.z);
    LightElevation = -el * 57.29582595825195;
}

// FUNCTION: 0x0052D780
void __cdecl SpeedTree::SetShaderMatrices(void *matrixA, void *matrixB, void *matrixC)
{
    __m128 *a = (__m128 *)matrixA;
    __m128 *b = (__m128 *)matrixB;
    __m128 *c = (__m128 *)matrixC;
    *reinterpret_cast<__m128 *>(&s_lightProbeIrradiance[0]) = a[0];
    *reinterpret_cast<__m128 *>(&s_lightProbeIrradiance[1]) = a[1];
    *reinterpret_cast<__m128 *>(&s_lightProbeIrradiance[2]) = a[2];
    *reinterpret_cast<__m128 *>(&s_lightProbeIrradiance[3]) = a[3];
    *reinterpret_cast<__m128 *>(&s_lightProbeIrradiance[4]) = b[0];
    *reinterpret_cast<__m128 *>(&s_lightProbeIrradiance[5]) = b[1];
    *reinterpret_cast<__m128 *>(&s_lightProbeIrradiance[6]) = b[2];
    *reinterpret_cast<__m128 *>(&s_lightProbeIrradiance[7]) = b[3];
    *reinterpret_cast<__m128 *>(&s_lightProbeIrradiance[8]) = c[0];
    *reinterpret_cast<__m128 *>(&s_lightProbeIrradiance[9]) = c[1];
    *reinterpret_cast<__m128 *>(&s_lightProbeIrradiance[10]) = c[2];
    *reinterpret_cast<__m128 *>(&s_lightProbeIrradiance[11]) = c[3];
}

namespace SpeedTree
{
// From src/Rendering/0x0052D810_SpeedTree_UpdateCameraAngles.cpp
// FUNCTION: 0x0052D810
void UpdateCameraAngles()
{
    float azimuth;
    float pitch;
    CSpeedTreeRT::GetCameraAngles(azimuth, pitch);
    if (azimuth < 0.0f)
    {
        azimuth = azimuth + 360.0;
    }
    CameraAngles.x = azimuth * 0.017453279346227646;
    CameraAngles.y = pitch * 0.017453279346227646;
    CameraAngles.z = 0.0f;
    CameraAngles.w = 0.0f;
}

} // namespace SpeedTree

namespace GraphicsStructures
{
static const unsigned int leafElementSize = 4 * sizeof(unsigned short);

}

// FUNCTION: 0x0052D870
bool GraphicsStructures::SpeedTreeModel::CreateMaterials()
{
    Graphics::MaterialObjectManager *mgr = Graphics::MaterialObjectManager::Get();
    if (branchMaterial)
    {
        delete branchMaterial;
    }
    branchMaterial = CreateMaterialInstance(mgr, L"SPT_Branch");
    if (!branchMaterial)
    {
        return false;
    }
    field_0xD14 = branchMaterial->FindSemantic(L"PSSM");
    field_0xD20 = branchMaterial->FindSemantic(L"DepthWrite");
    if (frondMaterial)
    {
        delete frondMaterial;
    }
    frondMaterial = CreateMaterialInstance(mgr, L"SPT_Fronds");
    if (!frondMaterial)
    {
        return false;
    }
    if (((Graphics::MaterialSemantic *)frondMaterial->GetSemantic()))
    {
        if (((Graphics::MaterialSemantic *)frondMaterial->GetSemantic())->GetTechnique())
        {
            if (((Graphics::MaterialTechnique *)((Graphics::MaterialSemantic *)frondMaterial->GetSemantic())
                     ->GetTechnique())
                    ->GetPass(0))
            {
                field_0xD4C =
                    ((Graphics::MaterialPass *)((Graphics::MaterialTechnique *)((Graphics::MaterialSemantic *)
                                                                                    frondMaterial->GetSemantic())
                                                    ->GetTechnique())
                         ->GetPass(0))
                        ->FindStateBlockEntry(9);
            }
        }
    }
    if (leafCardMaterial)
    {
        delete leafCardMaterial;
    }
    leafCardMaterial = CreateMaterialInstance(mgr, L"SPT_LeafCards");
    if (!leafCardMaterial)
    {
        return false;
    }
    if (((Graphics::MaterialSemantic *)leafCardMaterial->GetSemantic()))
    {
        if (((Graphics::MaterialSemantic *)leafCardMaterial->GetSemantic())->GetTechnique())
        {
            if (((Graphics::MaterialTechnique *)((Graphics::MaterialSemantic *)leafCardMaterial->GetSemantic())
                     ->GetTechnique())
                    ->GetPass(0))
            {
                field_0xD50 = (unsigned int *)((Graphics::MaterialPass *)((Graphics::MaterialTechnique
                                                                               *)((Graphics::MaterialSemantic *)
                                                                                      leafCardMaterial->GetSemantic())
                                                                              ->GetTechnique())
                                                   ->GetPass(0))
                                  ->FindStateBlockEntry(9);
            }
        }
    }
    field_0xD18 = leafCardMaterial->FindSemantic(L"PSSM");
    field_0xD24 = leafCardMaterial->FindSemantic(L"DepthWrite");
    if (leafMeshMaterial)
    {
        delete leafMeshMaterial;
    }
    leafMeshMaterial = CreateMaterialInstance(mgr, L"SPT_LeafMeshes");
    if (!leafMeshMaterial)
    {
        return false;
    }
    field_0xD1C = leafMeshMaterial->FindSemantic(L"PSSM");
    {
        Graphics::MaterialStateOverride *so = &leafCardMaterial->stateOverride;
        so->Reset(2);
        so->AddState(0xb, 1);
        so->AddState(5, 0xc);
        so->AddState(6, 0xd);
        so->AddState(3, 0);
    }
    {
        Graphics::MaterialStateOverride *so = &leafMeshMaterial->stateOverride;
        so->Reset(2);
        so->AddState(0xb, 1);
        so->AddState(5, 0xc);
        so->AddState(6, 0xd);
        so->AddState(3, 0);
    }
    {
        Graphics::MaterialStateOverride *so = &frondMaterial->stateOverride;
        so->Reset(2);
        so->AddState(0xb, 1);
        so->AddState(5, 0xc);
        so->AddState(6, 0xd);
        so->AddState(3, 0);
    }
    {
        Graphics::MaterialStateOverride *so = &branchMaterial->stateOverride;
        so->Reset(2);
        so->AddState(0xb, 1);
        so->AddState(5, 0xc);
        so->AddState(6, 0xd);
        so->AddState(3, 0);
    }
    return true;
}

namespace GraphicsStructures
{
// FUNCTION: 0x0052DD20
void SpeedTreeModel::ReleaseAllGeometry()
{
    ReleaseGeometry(1);
    ReleaseGeometry(2);
    ReleaseGeometry(4);
    ReleaseGeometry(8);
    ReleaseGeometry(0x100);
}

// FUNCTION: 0x0052DD60
bool SpeedTreeModel::SelectKind(int kind)
{
    void *mat;
    KindGeometry *geo;
    selectedKind = kind;
    if (!(kindMask & kind))
    {
        currentGeometry = 0;
        return false;
    }
    switch (kind)
    {
    case 1:
        mat = branchMaterial;
        geo = &branchGeometry;
        break;
    case 2:
        mat = frondMaterial;
        geo = &frondGeometry;
        break;
    default:
        goto check;
    case 4:
        mat = leafCardMaterial;
        geo = &leafCardGeometry;
        break;
    case 8:
        mat = leafMeshMaterial;
        geo = &leafMeshGeometry;
        break;
    }
    currentGeometry = geo;
    selectedMaterial = (Graphics::MaterialObjectInstance *)(mat);
check:
    if (!currentGeometry->indices.count)
    {
        currentGeometry = 0;
        return false;
    }
    return true;
}

typedef SpeedTreeModel::KindGeometry KindGeometry;

typedef SpeedTreeModel::LodMeshArray LodMeshArray;

static __forceinline void *GetLeafLodAt(LodMeshArray &meshes, unsigned int index)
{
    if (index >= meshes.count)
        return &LodMeshArray::s_default;
    return meshes.data + index;
}

static __forceinline LodMeshArray &GetLodMeshes(KindGeometry *geometry)
{
    return reinterpret_cast<LodMeshArray &>(geometry->indices);
}

// From src/Rendering/0x0052DE10_GraphicsStructures_SpeedTreeModel_DrawLeafInstance.cpp
// FUNCTION: 0x0052DE10
void SpeedTreeModel::DrawLeafInstance(SpeedTreeInstance *instance, void *drawArg)
{
    if (g_inUmbraDepthPass)
    {
        return;
    }
    float alpha = 0.0f;
    int level = 0;
    instance->GetKindLod(selectedKind, &level, &alpha, 0);
    KindGeometry *geom = currentGeometry;
    unsigned int count = geom->indices.count;
    if (level >= (int)count)
    {
        level = count - 1;
    }
    if (level > -1)
    {
        void *value = *static_cast<void **>(GetLeafLodAt(GetLodMeshes(geom), level));
        if (value != 0)
        {
            if (field_0xD50 != 0)
            {
                double d = alpha * 255.0;
                unsigned int v = (unsigned int)d;
                field_0xD50[1] = v;
                Graphics::GraphicsDriver *drv = Graphics::GetCurrentDriver();
                drv->SetRenderState(9, v);
            }
            selectedMaterial->Render(value, drawArg, reinterpret_cast<void *>(1));
        }
    }

    instance->GetKindLod(selectedKind, &level, &alpha, 1);
    geom = currentGeometry;
    count = geom->indices.count;
    if (level >= (int)count)
    {
        level = count - 1;
    }
    if (level > -1)
    {
        void *value = *static_cast<void **>(GetLeafLodAt(GetLodMeshes(geom), level));
        if (value != 0)
        {
            Graphics::GraphicsDriver *drv = Graphics::GetCurrentDriver();
            double d = alpha * 255.0;
            drv->SetRenderState(9, (unsigned int)d);
            selectedMaterial->Render(value, drawArg, reinterpret_cast<void *>(1));
        }
    }
}

// FUNCTION: 0x0052DFA0
void SpeedTreeModel::SetInstanceConstants(void *instance)
{
    const SpeedTreeInstance *src = static_cast<const SpeedTreeInstance *>(instance);
    windMatrixOffset = src->windMatrixOffset;
    treeScale = src->scale;
    Math::Float4 local;
    local.x = src->position.x;
    local.y = src->position.y;
    local.z = src->position.z;
    local.w = 1.0f;
    ((Math::VectorUA4f *)treePos)->Math::VectorUA4f::VectorUA4f(*(const Math::VectorUA4f *)&local);
    treePos[3] = src->yaw;
    *(__m128 *)m0cc0 = src->renderTransform[0];
    *(__m128 *)m0cd0 = src->renderTransform[1];
    *(__m128 *)m0ce0 = src->renderTransform[2];
    *(__m128 *)m0cf0 = src->renderTransform[3];
    ((Math::VectorUA4f *)rotationTrigValues)->Math::VectorUA4f::VectorUA4f(src->yawVector);

    switch (selectedKind)
    {
    case 1:
        colorMultiplier.Set(src->tint.x, src->tint.y, src->tint.z, src->tint.w);
        return;
    case 2:
        colorMultiplier.Set(src->tintFrond.x, src->tintFrond.y, src->tintFrond.z, src->tintFrond.w);
        return;
    case 4:
    case 8:
    case 0x100:
        colorMultiplier.Set(src->tintLeaf.x, src->tintLeaf.y, src->tintLeaf.z, src->tintLeaf.w);
        return;
    }
}

} // namespace GraphicsStructures

// From
// src/Rendering/0x0052E0D0_GraphicsStructures_SpeedTreeInstance_SpeedTreeInstance.cpp
// FUNCTION: 0x0052E0D0
GraphicsStructures::SpeedTreeInstance::~SpeedTreeInstance()
{
    ReleasePhysics();
    CSpeedWind *w = (CSpeedWind *)ownedBuffer;
    if (w != 0)
    {
        w->~CSpeedWind();
        operator delete(w);
        ownedBuffer = 0;
    }
}

// From
// src/Rendering/0x0052E150_GraphicsStructures_SpeedTreeInstance_FindSimulatableNodeByName.cpp
// FUNCTION: 0x0052E150
Physics::ISimulatableNode *GraphicsStructures::SpeedTreeInstance::FindSimulatableNodeByName(
    const ECBase::ECString *name)
{
    return simulatableNode;
}

// From
// src/Rendering/0x0052E160_GraphicsStructures_SpeedTreeInstance_GetBillboardParams.cpp
// FUNCTION: 0x0052E160
void GraphicsStructures::SpeedTreeInstance::GetBillboardParams(float *outPosition, float *outYaw, float *outScale,
                                                               float *outTint, int *drawDistance)
{
    *(__m128 *)outPosition = *(__m128 *)&position;
    *outYaw = yaw;
    *outScale = scale;
    float fVar1 = tint.y;
    float fVar2 = tint.z;
    float fVar3 = tint.w;
    *outTint = tint.x;
    outTint[1] = fVar1;
    outTint[2] = fVar2;
    outTint[3] = fVar3;
    *drawDistance = (int)(char)drawDistanceStep;
}

// From
// src/Rendering/0x0052E1D0_GraphicsStructures_SpeedTreeInstance_SetTint.cpp
// FUNCTION: 0x0052E1D0
void GraphicsStructures::SpeedTreeInstance::SetTint(const float *tint)
{
    Math::Vector4f v(tint[0], tint[1], tint[2], tint[3]);
    this->tint = v;
    this->tintFrond = v;
    this->tintLeaf = v;
}

// From
// src/Rendering/0x0052E260_GraphicsStructures_SpeedTreeInstance_SetLodDistances.cpp
// FUNCTION: 0x0052E260
void GraphicsStructures::SpeedTreeInstance::SetLodDistances()
{
    static const float s_maxLodSize = 30.0f;
    static const double s_sizeRange = 28.0;
    static const float s_nearDistanceScaleByDrawDistance[4] = {1.0f, 1.5f, 2.0f, 0.001f};
    static const float s_farDistanceScaleByDrawDistance[4] = {1.0f, 1.5f, 2.0f, 0.004f};

    float fVar1 = size;
    float local8 = (fVar1 > 2.0f) ? fVar1 : 2.0f;
    if (local8 < 30.0)
    {
        if (!(fVar1 > 2.0f))
        {
            fVar1 = 2.0f;
        }
    }
    else
    {
        fVar1 = s_maxLodSize;
    }
    float t = (float)(((double)fVar1 - 2.0) / s_sizeRange);
    float nearLerp = (DAT_00bf73e4 - g_treeLodDistances) * t + g_treeLodDistances;
    float nearD = nearLerp * s_nearDistanceScaleByDrawDistance[drawDistanceStep];
    float farLerp = (DAT_00bf73ec - DAT_00bf73e8) * t + DAT_00bf73e8;
    float farD = farLerp * s_farDistanceScaleByDrawDistance[drawDistanceStep];
    nearDistanceSquared = nearD * nearD;
    farDistanceSquared = farD * farD;
}

// From
// src/Rendering/0x0052E350_GraphicsStructures_SpeedTreeInstance_DetachFromPhysicsScene.cpp
// FUNCTION: 0x0052E350
bool GraphicsStructures::SpeedTreeInstance::DetachFromPhysicsScene(void *scene)
{
    ReleasePhysics();
    return true;
}

// From
// src/Rendering/0x0052E360_GraphicsStructures_SpeedTreeInstance_UpdateBoundingSphere.cpp
// FUNCTION: 0x0052E360
void GraphicsStructures::SpeedTreeInstance::UpdateBoundingSphere()
{
    float box[6];
    ((CSpeedTreeRT *)model)->GetBoundingBox(box);
    Vector4f mn(box[0], box[1], box[2]);
    Vector4f mx(box[3], box[4], box[5]);
    Vector4f half = (mx - mn) * 0.5;
    _mm_store_ps(&sphereCenter.x, (position + (mn + half) * scale).v);
    Vector4f e = half * scale;
    size = FastSqrt(e.x * e.x + e.y * e.y + e.z * e.z);
}

// From
// src/Rendering/0x0052E490_GraphicsStructures_SpeedTreeInstance_UpdateYawVector.cpp
// FUNCTION: 0x0052E490
void GraphicsStructures::SpeedTreeInstance::UpdateYawVector()
{
    float angle = yaw;
    float zero = 0.0f;
    if (angle < zero)
    {
        angle = (float)fmod((double)angle, 6.2831854820251465) + 6.2831854820251465;
    }
    float s;
    float c;
    DAO_SinCos(angle, &s, &c);
    yawVector[0] = s;
    yawVector[1] = c;
    yawVector[2] = -s;
    yawVector[3] = 0.0f;
}

namespace GraphicsStructures
{
// FUNCTION: 0x0052E520
void SpeedTreeForest::UpdateCameraMoved()
{
    unsigned int flags = this->drawFlags;
    if ((flags & 0x10000) != 0)
    {
        this->drawFlags = flags | 1;
        return;
    }
    __m128 d = _mm_sub_ps(g_speedTreeCameraPosition.v, this->cameraPos.v);
    this->drawFlags = flags & 0xfffffffe;
    float dist = (d.m128_f32[0] * d.m128_f32[0] + d.m128_f32[1] * d.m128_f32[1]) + d.m128_f32[2] * d.m128_f32[2];
    if (dist > 0.001f)
    {
        this->drawFlags |= 1;
    }
    this->cameraPos.v = g_speedTreeCameraPosition.v;
}

// FUNCTION: 0x0052E5A0
void SpeedTreeWorld::Update()
{
    float now = g_debugSpeedTreeWorldTime;
    volatile float diff = now - unk8;
    if (diff > 0.001f && windWorld != 0)
    {
        float pos[3];
        float dir[3];
        CSpeedTreeRT::GetCamera(pos, dir);
        Math::Vector4f v;
        v.x = pos[0];
        v.y = pos[1];
        v.z = pos[2];
        windWorld->Advance(now, &v, true, true);
        unk8 = now;
    }
}

} // namespace GraphicsStructures

// From
// src/Rendering/0x0052E630_GraphicsStructures_SpeedTreeWorld_WindProxy_WindProxy.cpp
// FUNCTION: 0x0052E630
GraphicsStructures::SpeedTreeWorld::WindProxy::WindProxy(GraphicsStructures::SpeedTreeWorld *world, void *position)
{
    this->world = world;
    wind = 0;
    float *p = (float *)position;
    this->position[0] = p[0];
    this->position[1] = p[1];
    this->position[2] = p[2];
    fraction = (float)rand() / 32767.0;
}

// From
// src/Rendering/0x0052E680_GraphicsStructures_SpeedTreeWorld_WindProxy_SetPosition.cpp
// FUNCTION: 0x0052E680
void GraphicsStructures::SpeedTreeWorld::WindProxy::SetPosition(void *pos)
{
    if (Vector3::NotEquals((const Vector3 *)pos, (const Vector3 *)&position[0]))
    {
        wind = world->GetWindByFraction(pos, fraction);
        *(__m128 *)&position[0] = *(__m128 *)pos;
    }
}

// From src/Core/0x0052E6D0_Quaternion_FromYawPitchRoll.cpp
// FUNCTION: 0x0052E6D0
Quaternion *Quaternion::FromYawPitchRoll(Quaternion *__restrict out, float x, float y, float z)
{
    static unsigned s_guard2;
    static float s_axisX2[3];
    static float s_axisY2[3];
    static float s_axisZ2[3];
    if ((s_guard2 & 1) == 0)
    {
        s_axisX2[0] = 1.0f;
        s_guard2 |= 1;
        s_axisX2[1] = 0.0f;
        s_axisX2[2] = 0.0f;
    }
    if ((s_guard2 & 2) == 0)
    {
        s_axisY2[0] = 0.0f;
        s_axisY2[2] = 0.0f;
        s_guard2 |= 2;
        s_axisY2[1] = 1.0f;
    }
    if ((s_guard2 & 4) == 0)
    {
        s_axisZ2[0] = 0.0f;
        s_axisZ2[1] = 0.0f;
        s_guard2 |= 4;
        s_axisZ2[2] = 1.0f;
    }
    out->FromAxisAngle(s_axisX2, x);
    Quaternion qY;
    qY.FromAxisAngle(s_axisY2, y);
    Quaternion qZ;
    qZ.FromAxisAngle(s_axisZ2, z);
    Quaternion *result = out;
    Quaternion product;
    *result = *Quaternion::Multiply(&product, *result, qY);
    *result = *Quaternion::Multiply(&product, *result, qZ);
    return result;
}

// FUNCTION: 0x0052E8F0
void SpeedTree::SetCameraAndLodFactor(Graphics::ICamera *camera)
{
    Math::Matrix4x4f matrix;
    Math::Matrix4x4f scratch;
    if (camera->vf68() != 3)
    {
        camera->GetPosition(&g_speedTreeCameraPosition.x);
        Renderer::ICameraInternal *active = 0;
        if (camera->vf68() == 0 || camera->vf68() == 1)
        {
            active = static_cast<Renderer::ICameraInternal *>(camera);
            float *view = active->GetViewMatrix(scratch.Floats());
            matrix.row[2] = reinterpret_cast<const Math::Matrix4x4f *>(view)->row[2];
            g_speedTreeCamera = active;
        }
        else
        {
            if (camera->vf68() == 2)
            {
                active = static_cast<GraphicsStructures::SceneCamera *>(camera)->innerCamera;
                if (active == 0)
                {
                    return;
                }
                float *view = active->GetViewMatrix(scratch.Floats());
                matrix = *reinterpret_cast<const Math::Matrix4x4f *>(view);
                g_speedTreeCamera = active;
            }
        }
        if (!g_captureMovie && active != 0)
        {
            if (g_graphics->IsGameRenderingEnabled())
            {
                float lod = g_treeLodFactor;
                int mode = g_clientExoApp->GetGameMode();
                if (mode == 0 || mode == 1)
                {
                    s_lodFactorSquared = lod * lod;
                }
                else
                {
                    float normalizedFov = (float)(active->GetFieldOfView() / 1.0471967458724976);
                    double inverseFov = 1.0 / normalizedFov;
                    if (3.0 < inverseFov)
                    {
                        inverseFov = 3.0;
                    }
                    float lodMultiplier = (float)inverseFov;
                    float adjustedLod = lodMultiplier * lod;
                    s_lodFactorSquared = adjustedLod * adjustedLod;
                }
            }
            else
            {
                s_lodFactorSquared = 1.0f;
            }
        }
        if (GraphicsStructures::SpeedTreeModel::s_instanceCount > 0)
        {
            Vector3 dir;
            dir.x = matrix.row2.x;
            dir.y = matrix.row2.y;
            dir.z = matrix.row2.z;
            CSpeedTreeRT::SetCamera(&g_speedTreeCameraPosition.x, &dir.x);
        }
        SpeedTree::UpdateCameraAngles();
    }
}

// FUNCTION: 0x0052EA80
void __cdecl SpeedTree::GetShaderMatrices(ECBase::ECDynArray<Math::Float4> *dest)
{
    reinterpret_cast<Math::VectorUA4f *>(&(*dest)[0])
        ->Math::VectorUA4f::VectorUA4f(&Math::VectorUA4f(&s_lightProbeIrradiance[0]));
    reinterpret_cast<Math::VectorUA4f *>(&(*dest)[1])
        ->Math::VectorUA4f::VectorUA4f(&Math::VectorUA4f(&s_lightProbeIrradiance[1]));
    reinterpret_cast<Math::VectorUA4f *>(&(*dest)[2])
        ->Math::VectorUA4f::VectorUA4f(&Math::VectorUA4f(&s_lightProbeIrradiance[2]));
    reinterpret_cast<Math::VectorUA4f *>(&(*dest)[3])
        ->Math::VectorUA4f::VectorUA4f(&Math::VectorUA4f(&s_lightProbeIrradiance[3]));
    reinterpret_cast<Math::VectorUA4f *>(&(*dest)[4])
        ->Math::VectorUA4f::VectorUA4f(&Math::VectorUA4f(&s_lightProbeIrradiance[4]));
    reinterpret_cast<Math::VectorUA4f *>(&(*dest)[5])
        ->Math::VectorUA4f::VectorUA4f(&Math::VectorUA4f(&s_lightProbeIrradiance[5]));
    reinterpret_cast<Math::VectorUA4f *>(&(*dest)[6])
        ->Math::VectorUA4f::VectorUA4f(&Math::VectorUA4f(&s_lightProbeIrradiance[6]));
    reinterpret_cast<Math::VectorUA4f *>(&(*dest)[7])
        ->Math::VectorUA4f::VectorUA4f(&Math::VectorUA4f(&s_lightProbeIrradiance[7]));
    reinterpret_cast<Math::VectorUA4f *>(&(*dest)[8])
        ->Math::VectorUA4f::VectorUA4f(&Math::VectorUA4f(&s_lightProbeIrradiance[8]));
    reinterpret_cast<Math::VectorUA4f *>(&(*dest)[9])
        ->Math::VectorUA4f::VectorUA4f(&Math::VectorUA4f(&s_lightProbeIrradiance[9]));
    reinterpret_cast<Math::VectorUA4f *>(&(*dest)[10])
        ->Math::VectorUA4f::VectorUA4f(&Math::VectorUA4f(&s_lightProbeIrradiance[10]));
    reinterpret_cast<Math::VectorUA4f *>(&(*dest)[11])
        ->Math::VectorUA4f::VectorUA4f(&Math::VectorUA4f(&s_lightProbeIrradiance[11]));
}

// FUNCTION: 0x0052ED30
void __cdecl SpeedTree::GetInstanceLeafAngles(GraphicsStructures::SpeedTreeInstance *instance, void **outData,
                                              unsigned int *outSize)
{
    GraphicsStructures::SpeedTreeLibrary *library =
        static_cast<GraphicsStructures::SpeedTreeLibrary *>(instance->model->library);
    *outData = &library->leafAngles[instance->slotIndex][0];
    *outSize = 0x140;
}

// FUNCTION: 0x0052ED90
void GraphicsStructures::SpeedTreeLibrary::UpdateWinds(float dt)
{
    static bool s_windsEnabled = true;
    if (!s_windsEnabled)
        return;
    field1C += dt;
    for (unsigned i = 0; i < 5; i++)
    {
        CSpeedWind *wind = &winds[i];
        Vector3 camera, direction;
        CSpeedTreeRT::GetCamera(&camera.x, &direction.x);
        float *windOffset = &windPhases[i];
        wind->Advance(*windOffset + field1C, true, false, direction.x, direction.y, direction.z);
        int n = wind->GetNumWindMatrices();
        for (int j = 0; j < n; j++)
        {
            Math::Matrix4x4f m;
            m = wind->GetWindMatrix(j);
            windMatrices[i][j * 4].Math::VectorUA4f::VectorUA4f(static_cast<const void *>(&Math::VectorUA4f(&m.row0)));
            windMatrices[i][j * 4 + 1].Math::VectorUA4f::VectorUA4f(
                static_cast<const void *>(&Math::VectorUA4f(&m.row1)));
            windMatrices[i][j * 4 + 2].Math::VectorUA4f::VectorUA4f(
                static_cast<const void *>(&Math::VectorUA4f(&m.row2)));
            const void *row3 = &m.row3;
            windMatrices[i][j * 4 + 3].Math::VectorUA4f::VectorUA4f((const void *)&Math::VectorUA4f(row3));
        }
        for (unsigned j = n; j < 7; j++)
        {
            windMatrices[i][j * 4].Math::VectorUA4f::VectorUA4f((const void *)&Math::VectorUA4f(1, 0, 0, 0));
            windMatrices[i][j * 4 + 1].Math::VectorUA4f::VectorUA4f((const void *)&Math::VectorUA4f(0, 1, 0, 0));
            windMatrices[i][j * 4 + 2].Math::VectorUA4f::VectorUA4f((const void *)&Math::VectorUA4f(0, 0, 1, 0));
            windMatrices[i][j * 4 + 3].Math::VectorUA4f::VectorUA4f((const void *)&Math::VectorUA4f(0, 0, 0, 1));
        }
        wind->GetNumLeafAngleMatrices();
        wind->GetRockAngles(&rockAngles[i][0]);
        wind->GetRustleAngles(&rustleAngles[i][0]);
        int count = wind->GetNumLeafAngleMatrices();
        for (int j = count; j < 20; j++)
        {
            rustleAngles[i][j] = 0.0;
            rockAngles[i][j] = 0.0;
        }
        windSwayTime[i] += (float)pow(wind->GetFinalStrength(), 1.0f) * 40.0 * dt;
        float t = windSwayTime[i];
        reinterpret_cast<Math::VectorUA4f &>(windSway[i])
            .Math::VectorUA4f::VectorUA4f((const void *)&Math::VectorUA4f(
                cos((float)(t * 0.05000000074505806)) * (sin((float)(t * 0.07500000298023224)) * 0.001500000013038516),
                cos((float)(t * 0.10000000149011612)) * 0.001500000013038516, 0, 0));
        count = wind->GetNumLeafAngleMatrices();
        float *out = &leafAngles[i][0].x;
        for (int j = 0; j < count; j++)
        {
            *out++ = rockAngles[i][j] * 0.017453279346227646;
            *out = rustleAngles[i][j] * 0.017453279346227646;
            out += 3;
        }
        memset(out, 0, 0x50 - count);
    }
}

namespace GraphicsStructures
{
// FUNCTION: 0x0052F400
void SpeedTreeModel::SetBranchMaterialMaps(void *mapBank)
{
    const CSpeedTreeRT::SMapBank &bank = *static_cast<const CSpeedTreeRT::SMapBank *>(mapBank);
    ECBase::ECString path;
    {
        ECBase::ECString tmp(bank.branchMaps[0]);
        path = tmp;
    }
    String::StripPathAndExtension(&path);
    if (path.size() != 0)
    {
        ECBase::ECString name(L"smpDiffuseMap");
        branchMaterial->SetTextureParameter(name, path);
    }
    else
    {
        ECBase::ECString defaultName(L"SPT_Default_Diffuse");
        ECBase::ECString name(L"smpDiffuseMap");
        branchMaterial->SetTextureParameter(name, defaultName);
    }
    {
        ECBase::ECString tmp(bank.branchMaps[2]);
        path = tmp;
    }
    String::StripPathAndExtension(&path);
    if (path.size() != 0)
    {
        ECBase::ECString name(L"smpNormalMap");
        branchMaterial->SetTextureParameter(name, path);
    }
    else
    {
        ECBase::ECString defaultName(L"Default_FlatNM");
        ECBase::ECString name(L"smpNormalMap");
        branchMaterial->SetTextureParameter(name, defaultName);
    }
    {
        ECBase::ECString tmp(bank.branchMaps[1]);
        path = tmp;
    }
    String::StripPathAndExtension(&path);
    if (path.size() != 0)
    {
        ECBase::ECString name(L"smpDetailMap");
        branchMaterial->SetTextureParameter(name, path);
    }
    else
    {
        ECBase::ECString defaultName(L"SPT_Default_Detail");
        ECBase::ECString name(L"smpDetailMap");
        branchMaterial->SetTextureParameter(name, defaultName);
    }
}

// FUNCTION: 0x0052F6D0
void SpeedTreeModel::SetFrondMaterialMaps(void *mapBank)
{
    const CSpeedTreeRT::SMapBank &bank = *static_cast<const CSpeedTreeRT::SMapBank *>(mapBank);
    ECBase::ECString path;
    {
        ECBase::ECString tmp(bank.compositeMaps[0]);
        path = tmp;
    }
    String::StripPathAndExtension(&path);
    if (path.size() != 0)
    {
        {
            ECBase::ECString name(L"smpDiffuseMap");
            frondMaterial->SetTextureParameter(name, path);
        }
        {
            ECBase::ECString name(L"smpDiffuseMap");
            leafCardMaterial->SetTextureParameter(name, path);
        }
        {
            ECBase::ECString name(L"smpDiffuseMap");
            leafMeshMaterial->SetTextureParameter(name, path);
        }
    }
    else
    {
        {
            ECBase::ECString tmp(bank.leafMaps[0][0]);
            path = tmp;
        }
        String::StripPathAndExtension(&path);
        if (path.size() == 0)
            path.Assign(L"SPT_Default_Diffuse");
        {
            ECBase::ECString name(L"smpDiffuseMap");
            leafCardMaterial->SetTextureParameter(name, path);
        }
        if (bank.leafMapCount >= 3)
        {
            {
                ECBase::ECString tmp(bank.leafMaps[2][0]);
                path = tmp;
            }
            String::StripPathAndExtension(&path);
            if (path.size() == 0)
                path.Assign(L"SPT_Default_Diffuse");
        }
        {
            ECBase::ECString name(L"smpDiffuseMap");
            leafMeshMaterial->SetTextureParameter(name, path);
        }
        {
            ECBase::ECString tmp(bank.frondMaps[0][0]);
            path = tmp;
        }
        String::StripPathAndExtension(&path);
        if (path.size() == 0)
            path.Assign(L"SPT_Default_Diffuse");
        {
            ECBase::ECString name(L"smpDiffuseMap");
            frondMaterial->SetTextureParameter(name, path);
        }
    }
}

} // namespace GraphicsStructures

namespace SpeedTree
{
extern Math::VectorUA4f CameraAngles;

}

namespace
{
__forceinline const Math::VectorUA4f &ShaderVector(const float (&components)[4])
{
    return reinterpret_cast<const Math::VectorUA4f &>(components);
}

__forceinline const Math::VectorUA4f &ShaderVector(const Math::VectorUA4f &value)
{
    return value;
}

// VC8 places these strings in two different regions of the EH frame.
// The storage element types retain the original /GS classification.
template <class Unit> class StackMaterialString
{
  public:
    __forceinline StackMaterialString()
    {
        Get().ECBase::ECString::ECString();
    }
    explicit __forceinline StackMaterialString(const wchar_t *text)
    {
        Get().ECBase::ECString::ECString(text);
    }
    explicit __forceinline StackMaterialString(const char *text)
    {
        Get().ECBase::ECString::ECString(text);
    }
    __forceinline ~StackMaterialString()
    {
        Get().~ECString();
    }
    __forceinline ECBase::ECString &Get()
    {
        return *reinterpret_cast<ECBase::ECString *>(storage);
    }

  private:
    StackMaterialString(const StackMaterialString &);
    StackMaterialString &operator=(const StackMaterialString &);
    Unit storage[sizeof(ECBase::ECString) / sizeof(Unit)];
};

} // namespace

namespace GraphicsStructures
{
// FUNCTION: 0x0052F9C0
bool SpeedTreeModel::SetupMaterials()
{
    if (!CreateMaterials())
        return false;
    CSpeedTreeRT::SMapBank map;
    GetMapBank(map);
    SetBranchMaterialMaps(&map);
    if (map.shadow)
    {
        StackMaterialString<wchar_t> path;
        {
            StackMaterialString<unsigned int> temp(map.shadow);
            path.Get() = temp.Get();
        }
        String::StripPathAndExtension(&path.Get());
        if (!path.Get().size())
            path.Get().Assign(L"SPT_Default_Shadow");
        {
            StackMaterialString<unsigned int> name(L"smpSelfShadowMap");
            branchMaterial->SetTextureParameter(name.Get(), path.Get());
        }
        {
            StackMaterialString<unsigned int> name(L"smpSelfShadowMap");
            frondMaterial->SetTextureParameter(name.Get(), path.Get());
        }
    }
    SetFrondMaterialMaps(&map);
    {
        StackMaterialString<unsigned int> name(L"g_fWindMatrixOffset");
        branchMaterial->SetFloatParameter(&name.Get(), &windMatrixOffset, true);
    }
    {
        StackMaterialString<unsigned int> name(L"g_vLightDir");
        branchMaterial->SetParameter(name.Get(), ShaderVector(lightDirection), true);
    }
    {
        StackMaterialString<unsigned int> name(L"g_vLightDiffuse");
        branchMaterial->SetParameter(name.Get(), ShaderVector(lightDiffuse), true);
    }
    {
        StackMaterialString<unsigned int> name(L"g_fTreeScale");
        branchMaterial->SetFloatParameter(&name.Get(), &treeScale, true);
    }
    {
        StackMaterialString<unsigned int> name(L"g_vTreePos");
        branchMaterial->SetParameter(name.Get(), ShaderVector(treePos), true);
    }
    {
        StackMaterialString<unsigned int> name(L"g_fAlphaMultiplier");
        branchMaterial->SetFloatParameter(&name.Get(), &alphaMultiplier, true);
    }
    {
        StackMaterialString<unsigned int> name(L"g_vRotationTrigValues");
        branchMaterial->SetParameter(name.Get(), ShaderVector(rotationTrigValues), true);
    }
    {
        StackMaterialString<unsigned int> name(L"g_vColorMultiplier");
        branchMaterial->SetParameter(name.Get(), ShaderVector(colorMultiplier), true);
    }
    {
        StackMaterialString<unsigned int> name(L"g_mIrradianceParams");
        branchMaterial->SetVector4ArrayParameter(&name.Get(), &irradianceParams, true);
    }
    {
        StackMaterialString<unsigned int> name(L"g_fWindMatrixOffset");
        frondMaterial->SetFloatParameter(&name.Get(), &windMatrixOffset, true);
    }
    {
        StackMaterialString<unsigned int> name(L"g_vLightDir");
        frondMaterial->SetParameter(name.Get(), ShaderVector(lightDirection), true);
    }
    {
        StackMaterialString<unsigned int> name(L"g_vLightDiffuse");
        frondMaterial->SetParameter(name.Get(), ShaderVector(lightDiffuse), true);
    }
    {
        StackMaterialString<unsigned int> name(L"g_fTreeScale");
        frondMaterial->SetFloatParameter(&name.Get(), &treeScale, true);
    }
    {
        StackMaterialString<unsigned int> name(L"g_vTreePos");
        frondMaterial->SetParameter(name.Get(), ShaderVector(treePos), true);
    }
    {
        StackMaterialString<unsigned int> name(L"g_fAlphaMultiplier");
        frondMaterial->SetFloatParameter(&name.Get(), &alphaMultiplier, true);
    }
    {
        StackMaterialString<unsigned int> name(L"g_vRotationTrigValues");
        frondMaterial->SetParameter(name.Get(), ShaderVector(rotationTrigValues), true);
    }
    {
        StackMaterialString<unsigned int> name(L"g_vColorMultiplier");
        frondMaterial->SetParameter(name.Get(), ShaderVector(colorMultiplier), true);
    }
    {
        StackMaterialString<unsigned int> name(L"g_mIrradianceParams");
        frondMaterial->SetVector4ArrayParameter(&name.Get(), &irradianceParams, true);
    }
    {
        StackMaterialString<unsigned int> name(L"g_fWindMatrixOffset");
        leafMeshMaterial->SetFloatParameter(&name.Get(), &windMatrixOffset, true);
    }
    {
        StackMaterialString<unsigned int> name(L"g_vLightDir");
        leafMeshMaterial->SetParameter(name.Get(), ShaderVector(lightDirection), true);
    }
    {
        StackMaterialString<unsigned int> name(L"g_vLightDiffuse");
        leafMeshMaterial->SetParameter(name.Get(), ShaderVector(lightDiffuse), true);
    }
    {
        StackMaterialString<unsigned int> name(L"g_fTreeScale");
        leafMeshMaterial->SetFloatParameter(&name.Get(), &treeScale, true);
    }
    {
        StackMaterialString<unsigned int> name(L"g_vTreePos");
        leafMeshMaterial->SetParameter(name.Get(), ShaderVector(treePos), true);
    }
    {
        StackMaterialString<unsigned int> name(L"g_vRotationTrigValues");
        leafMeshMaterial->SetParameter(name.Get(), ShaderVector(rotationTrigValues), true);
    }
    {
        StackMaterialString<unsigned int> name(L"g_fAlphaMultiplier");
        leafMeshMaterial->SetFloatParameter(&name.Get(), &alphaMultiplier, true);
    }
    {
        StackMaterialString<unsigned int> name(L"g_mIrradianceParams");
        leafMeshMaterial->SetVector4ArrayParameter(&name.Get(), &irradianceParams, true);
    }
    {
        StackMaterialString<unsigned int> name(L"g_vLeafAngleScalars");
        leafMeshMaterial->SetParameter(name.Get(), ShaderVector(leafAngleScalars), true);
    }
    {
        StackMaterialString<unsigned int> name(L"g_vColorMultiplier");
        leafMeshMaterial->SetParameter(name.Get(), ShaderVector(colorMultiplier), true);
    }
    {
        StackMaterialString<unsigned int> name(L"g_fWindMatrixOffset");
        leafCardMaterial->SetFloatParameter(&name.Get(), &windMatrixOffset, true);
    }
    {
        StackMaterialString<unsigned int> name(L"g_vCameraAngles");
        leafCardMaterial->SetParameter(name.Get(), ShaderVector(SpeedTree::CameraAngles), true);
    }
    {
        StackMaterialString<unsigned int> name(L"g_vLightDir");
        leafCardMaterial->SetParameter(name.Get(), ShaderVector(lightDirection), true);
    }
    {
        StackMaterialString<unsigned int> name(L"g_vLightDiffuse");
        leafCardMaterial->SetParameter(name.Get(), ShaderVector(lightDiffuse), true);
    }
    {
        StackMaterialString<unsigned int> name(L"g_fTreeScale");
        leafCardMaterial->SetFloatParameter(&name.Get(), &treeScale, true);
    }
    {
        StackMaterialString<unsigned int> name(L"g_vTreePos");
        leafCardMaterial->SetParameter(name.Get(), ShaderVector(treePos), true);
    }
    {
        StackMaterialString<unsigned int> name(L"g_vRotationTrigValues");
        leafCardMaterial->SetParameter(name.Get(), ShaderVector(rotationTrigValues), true);
    }
    {
        StackMaterialString<unsigned int> name(L"g_fAlphaMultiplier");
        leafCardMaterial->SetFloatParameter(&name.Get(), &alphaMultiplier, true);
    }
    {
        StackMaterialString<unsigned int> name(L"g_mIrradianceParams");
        leafCardMaterial->SetVector4ArrayParameter(&name.Get(), &irradianceParams, true);
    }
    {
        StackMaterialString<unsigned int> name(L"g_vLeafAngleScalars");
        leafCardMaterial->SetParameter(name.Get(), ShaderVector(leafAngleScalars), true);
    }
    {
        StackMaterialString<unsigned int> name(L"g_vColorMultiplier");
        leafCardMaterial->SetParameter(name.Get(), ShaderVector(colorMultiplier), true);
    }
    branchMaterial->SetParameter(StackMaterialString<wchar_t>(L"g_vMaterialAmbient").Get(), ShaderVector(branchAmbient),
                                 true);
    branchMaterial->SetParameter(StackMaterialString<wchar_t>(L"g_vMaterialDiffuse").Get(), ShaderVector(branchDiffuse),
                                 true);
    branchMaterial->SetParameter(StackMaterialString<wchar_t>(L"g_vDiffuseScale").Get(),
                                 ShaderVector(branchDiffuseScale), true);
    branchMaterial->SetFloatParameter(&StackMaterialString<wchar_t>(L"g_fLeafLightingAdjust").Get(),
                                      &leafLightingAdjust, true);
    frondMaterial->SetParameter(StackMaterialString<wchar_t>(L"g_vMaterialAmbient").Get(), ShaderVector(frondAmbient),
                                true);
    frondMaterial->SetParameter(StackMaterialString<wchar_t>(L"g_vMaterialDiffuse").Get(), ShaderVector(frondDiffuse),
                                true);
    frondMaterial->SetParameter(StackMaterialString<wchar_t>(L"g_vDiffuseScale").Get(), ShaderVector(frondDiffuseScale),
                                true);
    frondMaterial->SetFloatParameter(&StackMaterialString<wchar_t>(L"g_fLeafLightingAdjust").Get(), &leafLightingAdjust,
                                     true);
    leafMeshMaterial->SetParameter(StackMaterialString<wchar_t>(L"g_vMaterialAmbient").Get(),
                                   ShaderVector(leafMeshAmbient), true);
    leafMeshMaterial->SetParameter(StackMaterialString<wchar_t>(L"g_vMaterialDiffuse").Get(),
                                   ShaderVector(leafMeshDiffuse), true);
    leafMeshMaterial->SetParameter(StackMaterialString<wchar_t>(L"g_vDiffuseScale").Get(),
                                   ShaderVector(leafMeshDiffuseScale), true);
    leafMeshMaterial->SetFloatParameter(&StackMaterialString<wchar_t>(L"g_fLeafLightingAdjust").Get(),
                                        &leafLightingAdjust, true);
    leafCardMaterial->SetParameter(StackMaterialString<wchar_t>(L"g_vMaterialAmbient").Get(),
                                   ShaderVector(leafCardAmbient), true);
    leafCardMaterial->SetParameter(StackMaterialString<wchar_t>(L"g_vMaterialDiffuse").Get(),
                                   ShaderVector(leafCardDiffuse), true);
    leafCardMaterial->SetParameter(StackMaterialString<wchar_t>(L"g_vDiffuseScale").Get(),
                                   ShaderVector(leafCardDiffuseScale), true);
    leafCardMaterial->SetFloatParameter(&StackMaterialString<wchar_t>(L"g_fLeafLightingAdjust").Get(),
                                        &leafLightingAdjust, true);
    return true;
}

// FUNCTION: 0x00530960
void SpeedTreeModel::CreateLeafCardLodMeshes(void *buffer, unsigned int baseOffset)
{
    unsigned int count = GetNumLeafLodLevels();
    Graphics::GraphicsDriver *driver = D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver();
    int running = 0;
    leafCardGeometry.indices.Resize(count);
    unsigned int i = 0;
    if (count > 0)
    {
        do
        {
            int n = lodCounts[i];
            void *r = 0;
            if (n != 0)
            {
                r = driver->CreateBatch(buffer, n * 3, 0, baseOffset + running, leafCardGeometry.vertexElements, 0);
            }
            running += lodCounts[i] * 3;
            void **p;
            if (i >= leafCardGeometry.indices.count)
            {
                p = &LodMeshArray::s_default;
            }
            else
            {
                p = (void **)leafCardGeometry.indices.data + i;
            }
            i = i + 1;
            *p = r;
        } while (i < count);
    }
}

} // namespace GraphicsStructures

// FUNCTION: 0x00530A20
void GraphicsStructures::SpeedTreeModel::FillBillboardInstance(void *instancePtr, void *outPtr)
{
    SpeedTreeModel *model = this;
    SpeedTreeInstance *instance = static_cast<SpeedTreeInstance *>(instancePtr);
    Math::VectorUA4f *&out = reinterpret_cast<Math::VectorUA4f *&>(outPtr);
    float yaw;
    float scale;
    __declspec(align(16)) Math::Vector4f pos;
    Math::Vector4f tint;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    tint.x = 0.0f;
    tint.y = 0.0f;
    tint.z = 0.0f;
    tint.w = 0.0f;
    {
        int drawDistance;
        instance->GetBillboardParams(&pos.x, &yaw, &scale, &tint.x, &drawDistance);
    }

    const float &xLighting = model->lightShaderParams.billboardScalarX;
    const float &globalLighting = model->lightShaderParams.lightScalarGlobal;
    const float &yLighting = model->lightShaderParams.billboardScalarY;
    unsigned int i = 0;
    do
    {
        // The vertical billboard block starts at 0xC8 in the SDK geometry.
        const CSpeedTreeRT::SGeometry &billboard = model->billboardGeometry.sdkGeometry;
        float corner = static_cast<float>(i);
        CopyVector(out, Math::VectorUA4f(pos.x, pos.y, pos.z, corner));
        out[1].x = billboard.billboardWidth;
        out[1].y = billboard.billboardHeight;
        out[1].z = 0.0f;
        out[1].w = 0.0f;
        out[2].x = billboard.billboardScale;
        out[2].y = (float)(unsigned int)model->index;
        out[2].z = (float)(int)billboard.billboardCount;
        out[2].w = yaw;
        float scalar = globalLighting;
        out[3].x = scalar * xLighting;
        out[3].y = yLighting * globalLighting;
        out[3].z = model->lightShaderParams.billboardScalarZ;
        out[3].w = scale;
        out[4].x = tint.x;
        out[4].y = tint.y;
        out[4].z = tint.z;
        out[4].w = tint.w;
        ++i;
        out += 5;
    } while (i < 4);
}

namespace GraphicsStructures
{
namespace
{
struct BillboardTexCoord
{
    float u0, v0, u1, v1;
};

} // namespace

// FUNCTION: 0x00530B70
void SpeedTreeModel::AppendBillboardTexCoords(SpeedTreeLibrary *library)
{
    unsigned int texCoordIndex = library->billboardTexCoordCount;
    SpeedTreeLibrary *billboards = library;
    index = texCoordIndex;
    if (billboardGeometry.sdkGeometry.billboardCount > 0)
    {
        unsigned int outputOffset = texCoordIndex * sizeof(Math::Float4);
        unsigned int inputOffset = 0;
        // Reuse the incoming argument's stack slot for the countdown in VC8.
        library = reinterpret_cast<SpeedTreeLibrary *>(billboardGeometry.sdkGeometry.billboardCount);
        do
        {
            Math::VectorUA4f *dst;
            BillboardTexCoord coords;
            const char *dataBytes = reinterpret_cast<const char *>(billboardGeometry.sdkGeometry.billboardData);
            const float *data = reinterpret_cast<const float *>(dataBytes + inputOffset);
            coords.u0 = data[4];
            Math::Float4 *begin = billboards->billboardTexCoords.RawFirst();
            coords.v0 = data[5];
            coords.u1 = data[0];
            coords.v1 = data[1];
            int available = billboards->billboardTexCoords.RawLast() - begin;
            if (begin == 0 || texCoordIndex >= static_cast<unsigned int>(available))
            {
                dst = &ECBase::ECDynArray<Math::VectorUA4f>::s_default;
            }
            else
            {
                dst = reinterpret_cast<Math::VectorUA4f *>(reinterpret_cast<char *>(begin) + outputOffset);
            }
            texCoordIndex = texCoordIndex + 1;
            outputOffset = outputOffset + sizeof(Math::Float4);
            dst->VectorUA4f::VectorUA4f(static_cast<const void *>(&coords));
            billboards->billboardTexCoordCount = billboards->billboardTexCoordCount + 1;
            inputOffset += 8 * sizeof(float);
            library = reinterpret_cast<SpeedTreeLibrary *>(reinterpret_cast<size_t>(library) - 1);
        } while (library != 0);
    }
}

} // namespace GraphicsStructures

// From
// src/Rendering/0x00530C20_GraphicsStructures_SpeedTreeModel_DrawInstance.cpp
// FUNCTION: 0x00530C20
void GraphicsStructures::SpeedTreeModel::DrawInstance(void *instance, void *drawArg)
{
    void *drawArg_00 = drawArg;
    void *pvVar4 = instance;
    if (g_inUmbraDepthPass && g_cutoffFade < 1.0f)
    {
        return;
    }
    static_cast<Renderer::RenderContext *>(drawArg_00)->speedTreeInstance = static_cast<SpeedTreeInstance *>(pvVar4);
    if (currentGeometry == 0)
    {
        return;
    }
    SetInstanceConstants(instance);
    int kind = selectedKind;
    if (kind == 4 || kind == 8)
    {
        DrawLeafInstance((SpeedTreeInstance *)instance, drawArg);
        return;
    }
    float alpha = 0.0f;
    int level = 0;
    ((SpeedTreeInstance *)pvVar4)->GetKindLod(kind, &level, &alpha, 0);
    SpeedTreeModel::KindGeometry *geom = currentGeometry;
    int count = geom->indices.count;
    if (level >= count)
    {
        level = count - 1;
    }
    if ((float)level >= 0.0f)
    {
        void **mesh = (void **)reinterpret_cast<SpeedTreeModel::LodMeshArray &>(geom->indices).GetAt(level);
        void *meshVal = *mesh;
        if (meshVal != 0)
        {
            if ((flags & 0x20000000) == 0)
            {
                selectedMaterial->SetSemanticOverride(0, 0);
            }
            if (g_inUmbraDepthPass)
            {
                void *ov = (selectedKind == 1) ? field_0xD20 : field_0xD24;
                if (ov == 0)
                {
                    return;
                }
                selectedMaterial->SetSemanticOverride(ov, 1);
            }
            if (selectedKind == 2 && field_0xD4C != 0)
            {
                int v = (int)(unsigned)(alpha * 255.0);
                ((int *)field_0xD4C)[1] = v;
                Graphics::GraphicsDriver *drv = Graphics::GetCurrentDriver();
                drv->SetRenderState(9, v);
            }
            selectedMaterial->Render(meshVal, drawArg_00, reinterpret_cast<void *>(1));
        }
    }
}

extern Math::Vector4f g_treeColorLevelTint;

// FUNCTION: 0x00530DB0
void GraphicsStructures::SpeedTreeModel::UpdateShaderConstants()
{
    reinterpret_cast<Math::VectorUA4f *>(lightDirection)->VectorUA4f::VectorUA4f(&SpeedTree::LightDirection);
    reinterpret_cast<Math::VectorUA4f *>(lightDiffuse)->VectorUA4f::VectorUA4f(&SpeedTree::LightDiffuse);
    SpeedTree::GetShaderMatrices(&irradianceParams);
    Math::VectorUA4f tint(&g_treeColorLevelTint);
    tint.x = tint.w * tint.x;
    tint.y = tint.y * tint.w;
    tint.z = tint.w * tint.z;
    reinterpret_cast<Math::VectorUA4f *>(branchDiffuseScale)->VectorUA4f::VectorUA4f((const void *)&tint);
    reinterpret_cast<Math::VectorUA4f *>(frondDiffuseScale)->VectorUA4f::VectorUA4f((const void *)&tint);
    reinterpret_cast<Math::VectorUA4f *>(leafMeshDiffuseScale)->VectorUA4f::VectorUA4f((const void *)&tint);
    reinterpret_cast<Math::VectorUA4f *>(leafCardDiffuseScale)->VectorUA4f::VectorUA4f((const void *)&tint);
    reinterpret_cast<Math::VectorUA4f *>(branchAmbient)
        ->Set(branchMaterialColors[3], branchMaterialColors[4], branchMaterialColors[5], 0.0f);
    float scale = lightShaderParams.lightScalarBranch * lightShaderParams.lightScalarGlobal;
    static_cast<volatile float &>(branchDiffuseScale[0]) = scale * static_cast<volatile float &>(branchDiffuseScale[0]);
    this->branchDiffuseScale[1] = this->branchDiffuseScale[1] * scale;
    this->branchDiffuseScale[2] = scale * this->branchDiffuseScale[2];
    reinterpret_cast<Math::VectorUA4f *>(frondAmbient)
        ->Set(frondMaterialColors[3], frondMaterialColors[4], frondMaterialColors[5], 0.0f);
    frondDiffuseScale[0] *= (double)(float)(lightShaderParams.lightScalarFrond * lightShaderParams.lightScalarGlobal);
    const double frondScale = (double)(float)(lightShaderParams.lightScalarFrond * lightShaderParams.lightScalarGlobal);
    frondDiffuseScale[1] *= frondScale;
    frondDiffuseScale[2] *= frondScale;
    Vector3 cameraPosition, cameraDirection;
    CSpeedTreeRT::GetCamera(&cameraPosition.x, &cameraDirection.x);
    __declspec(align(16)) Vector3 cameraVector;
    cameraVector.x = cameraDirection.x;
    cameraVector.y = cameraDirection.y;
    cameraVector.z = cameraDirection.z;
    cameraDirection.x = -cameraDirection.x;
    cameraDirection.y = -cameraDirection.y;
    cameraDirection.z = -cameraDirection.z;
    float cameraX = cameraDirection.x, cameraY = cameraDirection.y;
    scale = (float)atan2((double)cameraY, (double)cameraX);
    cameraAzimuth = scale;
    if (scale < 0.0f)
    {
        cameraAzimuth = (float)(scale + 6.2831854820251465);
    }
    else if (scale >= 6.2831854820251465)
    {
        volatile float wrapped = (float)fmod((double)scale, 6.2831854820251465);
        cameraAzimuth = wrapped;
    }
    __declspec(align(16)) Vector3 lightXY, cameraXY;
    __declspec(align(16)) Vector3 normalized;
    Vector3::Normalized(&cameraXY, &cameraVector);
    lightXY.x = lightDirection[0];
    lightXY.y = lightDirection[1];
    lightXY.z = 0.0f;
    cameraXY.x = cameraVector.x;
    cameraXY.y = cameraVector.y;
    cameraXY.z = 0.0f;
    Vector3::Normalized(&normalized, &lightXY);
    Vector3::Normalized(&normalized, &cameraXY);
    float zero = 0.0f;
    float dot = lightXY.x * cameraVector.x + lightXY.y * cameraVector.y + zero * zero;
    float half = (float)((dot + 1.0f) * 0.5);
    lightDiffuse[3] = 1.0f - half;
    CSpeedTreeRT::SGeometry::S360Billboard billboard;
    CSpeedTreeRT::UpdateBillboardLighting(billboard);
    float *p = billboard.normals;
    billboardNormals[0] = p[0];
    billboardNormals[1] = p[1];
    billboardNormals[2] = p[2];
    billboardNormals[3] = 0.0f;
    billboardNormals[4] = p[3];
    billboardNormals[5] = p[4];
    billboardNormals[6] = p[5];
    billboardNormals[7] = 0.0f;
    billboardNormals[8] = p[6];
    billboardNormals[9] = p[7];
    billboardNormals[10] = p[8];
    billboardNormals[11] = 0.0f;
    billboardNormals[12] = p[9];
    billboardNormals[13] = p[10];
    billboardNormals[14] = p[11];
    billboardNormals[15] = 0.0f;
    p = billboard.binormals;
    billboardBinormals[0] = p[0];
    billboardBinormals[1] = p[1];
    billboardBinormals[2] = p[2];
    billboardBinormals[3] = 0.0f;
    billboardBinormals[4] = p[3];
    billboardBinormals[5] = p[4];
    billboardBinormals[6] = p[5];
    billboardBinormals[7] = 0.0f;
    billboardBinormals[8] = p[6];
    billboardBinormals[9] = p[7];
    billboardBinormals[10] = p[8];
    billboardBinormals[11] = 0.0f;
    billboardBinormals[12] = p[9];
    billboardBinormals[13] = p[10];
    billboardBinormals[14] = p[11];
    billboardBinormals[15] = 0.0f;
    p = billboard.tangents;
    billboardTangents[0] = p[0];
    billboardTangents[1] = p[1];
    billboardTangents[2] = p[2];
    billboardTangents[3] = 0.0f;
    billboardTangents[4] = p[3];
    billboardTangents[5] = p[4];
    billboardTangents[6] = p[5];
    billboardTangents[7] = 0.0f;
    billboardTangents[8] = p[6];
    billboardTangents[9] = p[7];
    billboardTangents[10] = p[8];
    billboardTangents[11] = 0.0f;
    billboardTangents[12] = p[9];
    billboardTangents[13] = p[10];
    billboardTangents[14] = p[11];
    billboardTangents[15] = 0.0f;
    UpdateAlphaMultiplier();
    leafLightingAdjust = GetLeafLightingAdjustment();
    reinterpret_cast<Math::VectorUA4f *>(leafMeshAmbient)
        ->Set(leafMaterialColors[3], leafMaterialColors[4], leafMaterialColors[5], 0.0f);
    reinterpret_cast<Math::VectorUA4f *>(leafMeshDiffuse)
        ->Set(leafMaterialColors[0], leafMaterialColors[1], leafMaterialColors[2], 0.0f);
    reinterpret_cast<Math::VectorUA4f *>(leafCardAmbient)
        ->Set(leafMaterialColors[3], leafMaterialColors[4], leafMaterialColors[5], 0.0f);
    reinterpret_cast<Math::VectorUA4f *>(leafCardDiffuse)
        ->Set(leafMaterialColors[0], leafMaterialColors[1], leafMaterialColors[2], 0.0f);
    scale = lightShaderParams.lightScalarLeaf * lightShaderParams.lightScalarGlobal;
    leafMeshDiffuseScale[0] = scale * leafMeshDiffuseScale[0];
    leafMeshDiffuseScale[1] = leafMeshDiffuseScale[1] * scale;
    leafMeshDiffuseScale[2] = scale * leafMeshDiffuseScale[2];
    static_cast<volatile float &>(leafCardDiffuseScale[0]) =
        static_cast<volatile float &>(leafCardDiffuseScale[0]) * scale;
    leafCardDiffuseScale[1] = leafCardDiffuseScale[1] * scale;
    leafCardDiffuseScale[2] = scale * leafCardDiffuseScale[2];
    reinterpret_cast<Math::VectorUA4f *>(leafAngleScalars)->Set(leafRockScalar, leafRustleScalar, 0.0f, 0.0f);
}

// From
// src/Rendering/0x005313C0_GraphicsStructures_SpeedTreeInstance_SetDrawDistance.cpp
// FUNCTION: 0x005313C0
void GraphicsStructures::SpeedTreeInstance::SetDrawDistance(int step)
{
    drawDistanceStep = static_cast<unsigned char>(step);
    SetLodDistances();
}

// From
// src/Rendering/0x005313E0_GraphicsStructures_SpeedTreeInstance_CreatePhysicsActor.cpp
// FUNCTION: 0x005313E0
void GraphicsStructures::SpeedTreeInstance::CreatePhysicsActor()
{
    if (physicsObject && !physicsActor)
    {
        int n = model->GetNumCollisionObjects();
        if (n != 0)
        {
            Physics::RigidBodyPrototype proto;
            V4 p;
            float dim[3];
            CSpeedTreeRT::ECollisionObjectType type;
            V3 dims;
            float pos[3];
            float rot[3];
            A16 q2;
            A16 q;
            dims.x = 0.0f;
            dims.y = 0.0f;
            dims.z = 0.0f;
            Physics::ShapePrototype *shape = 0;
            proto.bodyType = 2;
            proto.collisionGroup = 5;
            for (int i = 0; i < n; i++)
            {
                model->GetCollisionObject(i, type, pos, dim, rot);
                switch (type)
                {
                case 2: {
                    dims.Set(scale * dim[0], scale * dim[1], scale * dim[2]);
                    shape = new Physics::BoxShapePrototype(&dims.x);
                    break;
                }
                case 0:
                    shape = new Physics::SphereShapePrototype(scale * dim[0]);
                    break;
                case 1:
                    shape = new Physics::CapsuleShapePrototype(scale * dim[0], scale * dim[1]);
                    break;
                }
                if (shape)
                {
                    p.Set(scale * pos[0], scale * pos[1], scale * pos[2]);
                    p.w = 1.0f;
                    shape->SetPose(*(const IntVec4 *)&p,
                                   *(const Math::Vec4a *)SpeedTree::QuaternionFromAngles(
                                       (Quaternion *)&q, (float)(rot[0] * 0.017453279346227646),
                                       (float)(rot[1] * 0.017453279346227646), (float)(rot[2] * 0.017453279346227646)));
                    shape->collisionMask = 0x1001020;
                    ((Eclipse::IGraphicsInternal *)&proto)
                        ->Eclipse::IGraphicsInternal::RegisterObject((Graphics::IBaseObject *)shape);
                    shape = 0;
                }
            }
            SpeedTree::QuaternionFromAngles((Quaternion *)&q2, 0.0f, 0.0f, yaw);
            p.x = position.x;
            p.y = position.y;
            p.z = position.z;
            p.w = 1.0f;
            __declspec(align(16)) Math::VectorUA4f vec(&p);
            simulatableNode = new CInstancePhysicsNode((CInstance *)this, *(const Math::Vector3f *)&vec, &q2);
            Physics::PhysicsObject *object = physicsObject;
            CSpeedTreeRT *tree = model;
            const ECBase::ECString &name = *reinterpret_cast<const ECBase::ECString *>((char *)tree + 0x1c8);
            physicsActor = object->CreateActor(&proto, name, false);
            UpdateBoundingSphere();
        }
    }
}

// From
// src/Rendering/0x005317A0_GraphicsStructures_SpeedTreeInstance_UpdateRenderTransform.cpp
// FUNCTION: 0x005317A0
void GraphicsStructures::SpeedTreeInstance::UpdateRenderTransform()
{
    UpdateBoundingSphere();
    if (physicsActor != 0)
    {
        Math::Matrix4x4f m;
        Quaternion q;
        SpeedTree::QuaternionFromAngles(&q, 0.0f, 0.0f, yaw);
        Math::Matrix4x4f::FromQuaternionTranslation(&m, &q, &position);
        physicsActor->SetGlobalPose((const float *)&m);
    }
}

// From
// src/Rendering/0x00531810_GraphicsStructures_SpeedTreeInstance_SetPosition.cpp
// FUNCTION: 0x00531810
void GraphicsStructures::SpeedTreeInstance::SetPosition(void *pos)
{
    __m128 v = _mm_load_ps((float *)pos);
    _mm_store_ps((float *)&position, v);
    UpdateRenderTransform();
    UpdateYawVector();
}

// From
// src/Rendering/0x00531840_GraphicsStructures_SpeedTreeInstance_SetOrientation.cpp
// FUNCTION: 0x00531840
void GraphicsStructures::SpeedTreeInstance::SetOrientation(Quaternion *quaternion)
{
    yaw = (float)(Quaternion::Yaw(quaternion) * 0.017453279346227646);
    UpdateRenderTransform();
    UpdateYawVector();
}

// From
// src/Rendering/0x00531870_GraphicsStructures_SpeedTreeInstance_SetScale.cpp
// FUNCTION: 0x00531870
void GraphicsStructures::SpeedTreeInstance::SetScale(float s)
{
    scale = s;
    if (physicsActor != 0)
    {
        physicsObject->ReleaseActor(physicsActor);
        SimulatableNode *node = simulatableNode;
        if (node != 0)
        {
            delete node;
        }
        physicsActor = 0;
        simulatableNode = 0;
        CreatePhysicsActor();
    }
    UpdateBoundingSphere();
    SetLodDistances();
    UpdateYawVector();
}

// From
// src/Rendering/0x005318E0_GraphicsStructures_SpeedTreeInstance_BuildBillboardData.cpp
// FUNCTION: 0x005318E0
void GraphicsStructures::SpeedTreeInstance::BuildBillboardData(void *out, unsigned short id)
{
    billboardId = id;
    model->FillBillboardInstance(this, out);
}

// FUNCTION: 0x00531AC0
void GraphicsStructures::SpeedTreeLibrary::DeleteTransientData(ECBase::ECDynArray<SpeedTreeModel *> &trees)
{
    const unsigned int count = trees.InlineSize();
    for (unsigned int i = 0; i < count; ++i)
        (*trees.GetOrDefault(i))->DeleteTransientData();
}

// FUNCTION: 0x00531B20
GraphicsStructures::SpeedTreeModel *GraphicsStructures::SpeedTreeLibrary::GetModel(unsigned int index)
{
    if (index >= models.InlineSize())
        return 0;
    return *models.GetOrDefault(index);
}

// From src/Rendering/0x00531B80_GraphicsStructures_SpeedTreeModel_LoadTree.cpp
// FUNCTION: 0x00531B80
bool GraphicsStructures::SpeedTreeModel::LoadTree(const ECBase::ECString &name, CSpeedWind *speedWind, float width,
                                                  float height)
{
    if ((flags & 0x1000000) != 0)
    {
        return false;
    }
    this->name = name;
    ECBase::ECString path(name);
    EnsureSptExtension(&path);
    Resources res = Resources::Find(&path, DAT_00AF046C);
    if (!res.resource)
    {
        return false;
    }
    if (speedWind)
    {
        CSpeedTreeRT::SetNumWindMatrices(speedWind->GetNumWindMatrices());
    }
    unk1C0 = width;
    unk1C4 = height;
    bool failed = false;
    if (CSpeedTreeRT::LoadTree(static_cast<const unsigned char *>(res.Data()), res.Size()))
    {
        failed = !SetupMaterials();
    }
    else
    {
        failed = true;
    }
    if (failed)
    {
        ECBase::ECString err(CSpeedTreeRT::GetCurrentError());
        return false;
    }
    flags |= 0x1000000;
    return true;
}

// From
// src/Rendering/0x00531D00_GraphicsStructures_SpeedTreeInstance_SpeedTreeInstance.cpp
// FUNCTION: 0x00531D00
GraphicsStructures::SpeedTreeInstance::SpeedTreeInstance(SpeedTreeModel *m, int id)
    : model(m), flags(3), serial(id), ownedBuffer(0), yaw(0), scale(1), windMatrixOffset(0), drawBillboard(0),
      billboardFade(1), lod(0), branchLod(0), frondLod(0), physicsObject(0), physicsActor(0), simulatableNode(0),
      billboardId(0xffff)
{
    reinterpret_cast<Stub *>(field120)->ClearDword_0x0();
    unsigned int counter = s_windCounter;
    slotIndex = counter % 5;
    (volatile float &)tint.x = 1.0;
    tint.y = 1.0;
    s_windCounter = counter + 1;
    tint.z = 1.0;
    tint.w = 1.0;
    tintFrond.x = 1.0;
    tintFrond.y = 1.0;
    tintFrond.z = 1.0;
    tintFrond.w = 1.0;
    tintLeaf.x = 1.0;
    tintLeaf.y = 1.0;
    tintLeaf.z = 1.0;
    tintLeaf.w = 1.0;
    srand((unsigned int)_time64(0));
    windMatrixOffset = (float)(rand() % 10) / 10.0;
    SetDrawDistance(0);
    UpdateYawVector();
}

// From
// src/Rendering/0x00531E90_GraphicsStructures_SpeedTreeInstance_AttachToPhysicsScene.cpp
// FUNCTION: 0x00531E90
bool GraphicsStructures::SpeedTreeInstance::AttachToPhysicsScene(void *scene)
{
    if (scene == 0)
    {
        return false;
    }
    Physics::IPhysicsScene *s = (Physics::IPhysicsScene *)scene;
    if (s->IsStaticPhysicsLoaded())
    {
        return false;
    }
    Physics::PhysicsObject *newObject = s->CreatePhysicsObject((const float *)&position, this);
    if (physicsObject != 0)
    {
        if (physicsActor != 0)
        {
            physicsObject->ReleaseActor(physicsActor);
        }
        delete physicsObject;
        physicsObject = 0;
    }
    physicsObject = newObject;
    CreatePhysicsActor();
    return true;
}

namespace GraphicsStructures
{
// FUNCTION: 0x00531F10
void *SpeedTreeForest::GetMaterialInstance()
{
    if (this->modelGroups.size() != 0)
    {
        SpeedTreeForest::ModelGroup *g = this->modelGroups[0];
        if (g->instances.size() != 0)
        {
            GraphicsStructures::SpeedTreeInstance *inst = g->instances[0];
            return inst->model->branchMaterial;
        }
    }
    return 0;
}

// FUNCTION: 0x00531FA0
void SpeedTreeForest::UpdateLightProbe()
{
    Renderer::LightManagerDefault *__restrict mgr =
        (Renderer::LightManagerDefault *)g_graphics->GetCurrentScene()->GetManager(1);
    if (mgr != 0 && stamp350 != (unsigned int)mgr->lightsStamp)
    {
        mgr->ChooseForPoint((float *)&bounds.center, bounds.radius, &lightState, 8);
        Renderer::LightGroup *group = &lightState.probeGroup;
        int begin = (int)group->slots.RawFirst();
        int count = begin == 0 ? 0 : ((int)group->slots.RawLast() - begin) >> 2;
        if (count != 0)
        {
            Renderer::ObjectNodeLightReference *ref = group->SlotAt(0)->light.Get();
            ObjectNodeLightProbe *node = reinterpret_cast<ObjectNodeLightProbe *>(ref->unk18);
            if (GetLightKind(reinterpret_cast<ILight *>(reinterpret_cast<char *>(node) + sizeof(ObjectNode))) == 3)
            {
                SpeedTree::SetShaderMatrices(node->GetIrradianceRed(), node->GetIrradianceGreen(),
                                             node->GetIrradianceBlue());
            }
        }
        else
        {
            Math::Matrix4x4f zero;
            zero = *static_cast<Math::Matrix4x4f *>(Math::Matrix4x4f::GetZero());
            SpeedTree::SetShaderMatrices(&zero, &zero, &zero);
        }

        stamp350 = mgr->lightsStamp;
    }
}

// FUNCTION: 0x005320B0
unsigned int SpeedTreeForest::GetModelGroupCount()
{
    return modelGroups.InlineSize();
}

// FUNCTION: 0x005320D0
SpeedTreeForest::ModelGroup *SpeedTreeForest::GetModelGroupAt(unsigned index)
{
    if (index >= modelGroups.InlineSize())
        return 0;
    return modelGroups[index];
}

} // namespace GraphicsStructures

// FUNCTION: 0x00532120
void GraphicsStructures::SpeedTreeForest::GrowBoundsByInstance(SpeedTreeInstance *inst)
{
    Math::Sphere sphere;
    {
        float instanceRadius = inst->size;
        sphere.Set(&inst->sphereCenter.v, &instanceRadius);
    }

    const float &radius = sphere.radius;
    float minX = sphere.center.x - radius;
    float minY = sphere.center.y - radius;
    float minZ = sphere.center.z - radius;
    float maxX = sphere.center.x + radius;
    float maxY = sphere.center.y + radius;
    float maxZ = sphere.center.z + radius;

    {
        Math::Vector4f lower(cameraBounds.min.x, cameraBounds.min.y, cameraBounds.min.z);
        Math::Vector4f upper(cameraBounds.max.x, cameraBounds.max.y, cameraBounds.max.z);
        if (lower.x > minX)
            lower.x = minX;
        if (lower.y > minY)
            lower.y = minY;
        if (lower.z > minZ)
            lower.z = minZ;
        if (upper.x < maxX)
            upper.x = maxX;
        if (upper.y < maxY)
            upper.y = maxY;
        if (upper.z < maxZ)
            upper.z = maxZ;
        cameraBounds.min.v = lower.v;
        cameraBounds.max.v = upper.v;
    }

    if (modelGroups.size() != 0)
    {
        float distance = Math::Vector4f::Distance(bounds.center, sphere.center);
        if (!(bounds.radius > sphere.radius + distance))
        {
            if (bounds.radius + distance < sphere.radius)
            {
                bounds = sphere;
            }
            else
            {
                float newRadius = (float)((distance + bounds.radius + sphere.radius) * 0.5);
                Math::Vector4f dir;
                {
                    Math::Vector4f delta(_mm_sub_ps(sphere.center.v, bounds.center.v));
                    Vector3::Normalized(&dir, &delta);
                }
                float radiusDifference = sphere.radius - bounds.radius;
                Math::Vector4f scaled(dir.x * radiusDifference, dir.y * radiusDifference, dir.z * radiusDifference);
                Math::Vector4f c;
                {
                    Math::Vector4f sum(_mm_add_ps(_mm_add_ps(bounds.center.v, scaled.v), sphere.center.v));
                    Vector3::DivideScalar(&c, &sum, 2.0f);
                }
                bounds.Set(&c.v, &newRadius);
            }
        }
    }
    else
    {
        bounds = sphere;
    }

    Math::Vector4f position(inst->position.x, inst->position.y, inst->position.z);
    float lodDistance = static_cast<float>(::sqrt(static_cast<double>(inst->farDistanceSquared))) * g_treeLodFactor;
    Math::Vector4f extent(lodDistance, lodDistance, lodDistance);
    Math::Vector4f lo(cameraBounds_4A0.min.x, cameraBounds_4A0.min.y, cameraBounds_4A0.min.z);
    Math::Vector4f hi(cameraBounds_4A0.max.x, cameraBounds_4A0.max.y, cameraBounds_4A0.max.z);
    __m128 minBounds = _mm_min_ps(lo.v, _mm_sub_ps(position.v, extent.v));
    __m128 maxBounds = _mm_max_ps(hi.v, _mm_add_ps(position.v, extent.v));
    _mm_store_ps(&cameraBounds_4A0.min.x, minBounds);
    cameraBounds_4A0.max.v = maxBounds;
}

namespace GraphicsStructures
{
// FUNCTION: 0x005324E0
void SpeedTreeWorld::UpdateWindProxies()
{
    unsigned int count = windProxies.size();
    for (unsigned int i = 0; i < count; ++i)
    {
        windProxies[i]->UpdateWind();
    }
}

// FUNCTION: 0x00532830
void *SpeedTreeModel::CreateInstance()
{
    SpeedTreeInstance *p = new SpeedTreeInstance(this, instanceCount);
    instanceCount = instanceCount + 1;
    return p;
}

// FUNCTION: 0x005328A0
bool SpeedTreeForest::HasNoInstances()
{
    unsigned int index = 0;
    unsigned int count = GetModelGroupCount();
    if (count > 0)
    {
        do
        {
            ModelGroup *g = GetModelGroupAt(index);
            if (g != 0)
            {
                if (!g->instances.empty())
                    return false;
            }
            index = index + 1;
            count = GetModelGroupCount();
        } while (index < count);
    }
    return true;
}

// FUNCTION: 0x005328E0
void SpeedTreeForest::RemakeBounds()
{
    float hi = 1000000.0f;
    float lo = -1000000.0f;
    cameraBounds_4A0.min.x = hi;
    Math::AABB *box = &cameraBounds_4A0;
    box->min.y = hi;
    box->min.z = hi;
    box->UpdateCenter();
    box->max.x = lo;
    box->max.y = lo;
    box->max.z = lo;
    box->UpdateCenter();

    for (unsigned int i = 0; i < modelGroups.size(); ++i)
    {
        SpeedTreeForest::ModelGroup *grp = *modelGroups.GetOrDefault(i);
        // VC8 vector storage: first and last follow the container proxy.
        for (unsigned int j = 0; j < grp->instances.size(); ++j)
        {
            GrowBoundsByInstance(*grp->instances.GetOrDefault(j));
        }
    }
}

} // namespace GraphicsStructures

// From src/Rendering/0x005329C0_GraphicsStructures_SpeedTreeWorld_SetWind.cpp
// FUNCTION: 0x005329C0
void GraphicsStructures::SpeedTreeWorld::SetWind(void *wind)
{
    unk4 = wind;
    UpdateWindProxies();
}

// FUNCTION: 0x00532A10
void GraphicsStructures::SpeedTreeLibrary::UpdateModels()
{
    SpeedTreeModel **end;
    SpeedTreeModel **begin;
    models.GetRange(&begin, &end);
    for (SpeedTreeModel **model = begin; model < end; ++model)
    {
        (*model)->UpdateShaderConstants();
    }
}

namespace GraphicsStructures
{
// FUNCTION: 0x00532A50
__declspec(noinline) void SpeedTreeForest::DrawBillboards(void *context, bool perFrame)
{
    if (g_captureMovie)
    {
        return;
    }
    if (g_inUmbraDepthPass)
    {
        return;
    }
    if (this->sink == 0)
    {
        return;
    }
    int count = 0;
    if (perFrame)
    {
        for (unsigned int i = 0; i < GetModelGroupCount(); ++i)
        {
            ModelGroup *g = GetModelGroupAt(i);
            if (g->model->d58 == 0)
            {
                count += g->thirdList.InlineSize();
            }
        }
        if (count > 0)
        {
            D3DDriver::D3DGraphicsDriverManager *mgr = D3DDriver::D3DGraphicsDriverManager::Get();
            Graphics::GraphicsDriver *dev = mgr->GetCurrentDriver();
            if (this->billboardIndexStream != 0)
            {
                unsigned short *out = (unsigned short *)dev->LockBuffer(this->billboardIndexStream, 0, count * 12, 1);
                int ib = reinterpret_cast<int>(dev->LockBuffer(this->billboardVertexStream, 0, 0, 1));
                for (unsigned int k = 0; k < GetModelGroupCount(); ++k)
                {
                    ModelGroup *g = GetModelGroupAt(k);
                    if (g->model->d58 == 0)
                    {
                        GraphicsStructures::SpeedTreeInstance **begin;
                        GraphicsStructures::SpeedTreeInstance **end;
                        g->thirdList.GetRange(&begin, &end);

                        GraphicsStructures::SpeedTreeInstance **pEnd = end;
                        while (begin < pEnd)
                        {
                            unsigned short v = (*begin)->billboardId;
                            *out++ = v;
                            *out++ = v + 1;
                            *out++ = v + 2;
                            *out++ = v;
                            *out++ = v + 2;
                            *out++ = v + 3;
                            (*begin)->WriteBillboardLod(reinterpret_cast<void *>(static_cast<unsigned>(v) * 0x50 + ib));
                            ++begin;
                        }
                    }
                }
                dev->UnlockBuffer(this->billboardVertexStream);
                dev->UnlockBuffer(this->billboardIndexStream);
            }
        }
    }
    else
    {
        count = this->staticBillboardCount;
    }
    if (0 < count)
    {
        sink->SetElementCount(count * 6);
        billboardMaterial->Render(sink, context, reinterpret_cast<void *>(1));
    }
}

// FUNCTION: 0x00532C70
void SpeedTreeForest::FillStaticBillboards(void *vertices, void *indices)
{
    int total = 0;
    unsigned int index = 0;
    if (GetModelGroupCount() > 0)
    {
        do
        {
            ModelGroup *g = GetModelGroupAt(index);
            if (g->model->d58 == 0)
            {
                int n = g->instances.size();
                total += n;
            }
            ++index;
        } while (index < GetModelGroupCount());
    }
    staticBillboardCount = 0;
    if (total > 0)
    {
        unsigned short id = 0;
        unsigned int local8 = 0;
        if (GetModelGroupCount() > 0)
        {
            unsigned short *puVar6 = (unsigned short *)indices;
            BillboardVertex *out = (BillboardVertex *)vertices;
            do
            {
                ModelGroup *g = GetModelGroupAt(local8);
                if (g->model->d58 == 0)
                {
                    g->instances.GetRange((SpeedTreeInstance ***)&indices, (SpeedTreeInstance ***)&vertices);
                    if ((char *)indices < (char *)vertices)
                    {
                        do
                        {
                            unsigned short uVar5 = (unsigned short)(id + 2);
                            SpeedTreeInstance *inst = *(SpeedTreeInstance **)(void *volatile &)indices;
                            inst->BuildBillboardData(out, id);
                            *puVar6++ = id;
                            *puVar6++ = (unsigned short)(id + 1);
                            *puVar6++ = uVar5;
                            *puVar6++ = id;
                            *puVar6++ = uVar5;
                            *puVar6++ = uVar5 + 1;
                            out[0].attributes[1].w = 1.0f;
                            out[1].attributes[1].w = 1.0f;
                            out[2].attributes[1].w = 1.0f;
                            out[3].attributes[1].w = 1.0f;
                            staticBillboardCount = staticBillboardCount + 1;
                            indices = (char *)indices + 4;
                            id = id + 4;
                            out += 4;
                        } while ((char *)indices < (char *)vertices);
                    }
                }
                ++local8;
            } while (local8 < GetModelGroupCount());
        }
    }
}

} // namespace GraphicsStructures

// FUNCTION: 0x00532E60
GraphicsStructures::SpeedTreeModel *GraphicsStructures::SpeedTreeLibrary::FindModelByName(const ECBase::ECString &name)
{
    unsigned count = models.size();
    SpeedTreeModel **base = VectorData(models);
    for (unsigned i = 0; i < count; ++i)
    {
        ECBase::ECString *modelName = &base[i]->name;
        if (modelName->EqualsNoCase(const_cast<ECBase::ECString *>(&name)))
            return base[i];
    }
    return 0;
}

// FUNCTION: 0x00532EF0
GraphicsStructures::SpeedTreeForest::~SpeedTreeForest()
{
    if (culler != 0)
    {
        delete culler;
    }
    culler = 0;
    if (billboardMaterial != 0)
    {
        delete billboardMaterial;
    }
    VertexElement *declaration = billboardVertexDeclaration;
    billboardMaterial = 0;
    if (declaration != 0)
    {
        delete declaration;
        billboardVertexDeclaration = 0;
    }

    Graphics::GraphicsDriver *driver = Graphics::GetSubmitDriver();
    if (billboardVertexStream != 0)
    {
        driver->DestroyStream(billboardVertexStream);
        billboardVertexStream = 0;
    }
    if (billboardIndexStream != 0)
    {
        driver->DestroyStream(billboardIndexStream);
        billboardIndexStream = 0;
    }
    if (sink != 0)
    {
        driver->DestroyBatch(sink);
        sink = 0;
    }
}

// FUNCTION: 0x00533030
float *GraphicsStructures::SpeedTreeForest::GetWorldMatrix()
{
    return (float *)&matA;
}

// SOFBEffectStage.h limits inline depth for the rest of the unit; the sorts the original compiled here expand fully.
#pragma inline_depth()

template void std::_Sort(Graphics::IRenderableNode **, Graphics::IRenderableNode **, int,
                         Renderer::CameraDistanceGreater);

template void std::_Sort(Renderer::SQObject **, Renderer::SQObject **, int, Renderer::SOMaterialSort::Less);

// FUNCTION: 0x00533040
int Renderer::SOSMResetInvisibles::Get()
{
    return 11;
}

namespace GraphicsStructures
{
// FUNCTION: 0x00533050
void *SpeedTreeForest::GetName()
{
    return &name;
}

} // namespace GraphicsStructures

namespace Graphics
{
// FUNCTION: 0x00533060
void IRenderableNode::GetUserParamName(void *out)
{
    static_cast<ECBase::ECString *>(out)->Assign(L"");
}

} // namespace Graphics

namespace GraphicsStructures
{
using namespace Graphics;

// FUNCTION: 0x00533080
void SpeedTreeForest::SetStaticBillboards(bool enable)
{
    if (this->sink != 0)
    {
        if (this->staticBillboardsEnabled != enable)
        {
            this->staticBillboardsEnabled = enable;
            if (enable)
            {
                Graphics::GraphicsDriver *drv = (Graphics::GraphicsDriver *)Graphics::GetCurrentDriver();
                void *indices = drv->LockBuffer(this->billboardIndexStream, 0, 0, 1);
                void *vertices = drv->LockBuffer(this->billboardVertexStream, 0, 0, 1);
                this->FillStaticBillboards(vertices, indices);
                drv->UnlockBuffer(this->billboardVertexStream);
                drv->UnlockBuffer(this->billboardIndexStream);
                this->sink->SetElementCount(this->staticBillboardCount * 6);
            }
        }
    }
}

} // namespace GraphicsStructures

// From
// src/Rendering/0x00533140_GraphicsStructures_SpeedTreeForest_DrawModelGroup.cpp
// FUNCTION: 0x00533140
void GraphicsStructures::SpeedTreeForest::DrawModelGroup(void *context, ModelGroup *group, int kind)
{
    if (group != 0 && static_cast<SpeedTreeModel *>(group->model)->IsEnabled())
    {
        unsigned count = group->pendingInstances.InlineSize();
        typedef SpeedTreeInstance **(std::vector<SpeedTreeInstance *>::*FirstFn)();
        std::vector<SpeedTreeInstance *> &list = group->pendingInstances;
        SpeedTreeInstance **base =
            (list.*reinterpret_cast<FirstFn>(
                       static_cast<std::vector<SpeedTreeInstance *>::iterator (std::vector<SpeedTreeInstance *>::*)()>(
                           &std::vector<SpeedTreeInstance *>::begin)))();
        if (static_cast<SpeedTreeModel *>(group->model)->SelectKind(kind))
        {
            unsigned i = 0;
            if (count > 0)
            {
                do
                {
                    SpeedTreeInstance *inst = base[i];
                    if (inst->IsVisible())
                        static_cast<SpeedTreeModel *>(group->model)->DrawInstance(inst, context);
                    ++i;
                } while (i < count);
            }
        }
    }
}

// From
// src/Rendering/0x005331C0_GraphicsStructures_SpeedTreeWorld_DestroyWindProxy.cpp
// FUNCTION: 0x005331C0
void GraphicsStructures::SpeedTreeWorld::DestroyWindProxy(WindProxy *proxy)
{
    WindProxy *p = proxy;
    reinterpret_cast<ECBase::ECDynArray<void *> &>(windProxies).RemoveValue(proxy);
    if (p != 0)
    {
        delete p;
    }
}

namespace GraphicsStructures
{
// FUNCTION: 0x00533360
bool SpeedTreeForest::TryDrawStaticBillboards(void *context)
{
    if (g_captureMovie != 0 || this->drawDisabled != 0)
        return false;
    if (this->allBillboards == 0)
    {
        float d = this->cameraBounds_4A0.DistanceSquared(&g_speedTreeCameraPosition);
        this->SetStaticBillboards(d > 0.0f);
        if (this->allBillboards == 0 && !this->staticBillboardsEnabled)
            return false;
    }
    this->DrawBillboards(context, false);
    return true;
}

// FUNCTION: 0x005333D0
void SpeedTreeForest::DrawModels(void *context)
{
    UpdateLightProbe();
    if (!(g_cutoffFade < 1.0f && isPlainForest == 0))
    {
        unsigned int i;
        unsigned int count = modelGroups.size();
        ModelGroup **p = GetData(modelGroups);
        for (i = 0; i < count; ++i)
        {
            if (p[i]->anyVisible)
                DrawModelGroup(context, p[i], 4);
        }
        for (i = 0; i < count; ++i)
        {
            if (p[i]->anyVisible)
                DrawModelGroup(context, p[i], 8);
        }
        for (i = 0; i < count; ++i)
        {
            if (p[i]->anyVisible)
                DrawModelGroup(context, p[i], 2);
        }
        for (i = 0; i < count; ++i)
        {
            if (p[i]->anyVisible)
                DrawModelGroup(context, p[i], 1);
        }
    }
    DrawBillboards(context, true);
}

} // namespace GraphicsStructures

namespace SpeedTree
{
// FUNCTION: 0x005338B0
void __fastcall SortInstancesFarToNear(ECBase::ECDynArray<GraphicsStructures::SpeedTreeInstance *> &instances, void *,
                                       const Vector3 &point)
{
    FartherFromPoint predicate;
    predicate.x = point.x;
    predicate.y = point.y;
    predicate.z = point.z;
    GraphicsStructures::SpeedTreeInstance **last = instances.RawLast();
    if (instances.RawFirst() > last)
        _invalid_parameter_noinfo();
    GraphicsStructures::SpeedTreeInstance **first = instances.RawFirst();
    if (first > instances.RawLast())
        _invalid_parameter_noinfo();
    std::_Sort(first, last, last - first, predicate);
}

} // namespace SpeedTree

namespace GraphicsStructures
{
__forceinline int SetVertexElement(VertexElement &element, int off, int format, int semantic, const int &index = 0)
{
    element.type = format;
    element.usage = semantic;
    element.method = 0;
    element.offset = off;
    element.stream = 0;
    element.usageIndex = index;
    switch (format)
    {
    case 1:
        return 8;
    case 3:
        return 16;
    case 4:
        return 4;
    case 16:
        return 8;
    default:
        return 0;
    }
}

__forceinline int SetTextureVertexElement(VertexElement &element, int off, int format, int semantic, const int &index)
{
    element.method = 0;
    element.stream = 0;
    element.type = format;
    element.usageIndex = index;
    element.usage = semantic;
    element.offset = off;
    return 8;
}

// FUNCTION: 0x005339E0
void SpeedTreeModel::BuildGeometry(int kind)
{
    KindGeometry *geom;
    const CSpeedTreeRT::SGeometry::IndexedGeometry *sdk;
    int texCoord;
    VertexElement *elements;
    VertexElement *elem;
    unsigned int count;
    int size;
    int offset;
    switch ((volatile int &)kind)
    {
    case 1:
        GetGeometry(branchGeometry.sdkGeometry, 1);
        geom = &branchGeometry;
        sdk = &branchGeometry.sdkGeometry.indexed[0];
        goto common;
    case 2:
        GetGeometry(frondGeometry.sdkGeometry, 2);
        geom = &frondGeometry;
        sdk = &frondGeometry.sdkGeometry.indexed[1];
    common:
        geom->vertexSize = 0;
        count = sdk->vertexCount;
        offset = 0;
        texCoord = 0;
        geom->vertexCount = count;
        if (!count)
            break;
        kindMask |= (volatile int &)kind;
        elements = new VertexElement[14];
        count = 0;
        if (sdk->positions)
        {
            size = SetVertexElement(elements[count], offset, 16, 0);
            ++count;
            offset += size;
            geom->vertexSize += size;
        }
        if (GetBranchLightingMethod() == 1)
        {
            size = SetVertexElement(elements[count], offset, 4, 10);
            ++count;
            offset += size;
            geom->vertexSize += size;
        }
        else
        {
            if (sdk->normals)
            {
                size = SetVertexElement(elements[count], offset, 16, 3);
                ++count;
                offset += size;
                geom->vertexSize += size;
            }
            if (sdk->binormals)
            {
                size = SetVertexElement(elements[count], offset, 16, 7);
                ++count;
                offset += size;
                geom->vertexSize += size;
            }
            if (sdk->tangents)
            {
                size = SetVertexElement(elements[count], offset, 16, 6);
                ++count;
                offset += size;
                geom->vertexSize += size;
            }
        }
        if (GetBranchWindMethod() == 0)
        {
            size = SetVertexElement(elements[count], offset, 3, 5);
            ++count;
            offset += size;
            geom->vertexSize += size;
            texCoord = 1;
        }
        if (sdk->texCoords[0])
        {
            size = SetVertexElement(elements[count], offset, 1, 5, texCoord);
            kind = 0;
            geom->elementKinds.Insert(texCoord, kind);
            ++texCoord;
            geom->vertexSize += size;
            ++count;
            offset += size;
        }
        if (sdk->texCoords[2])
        {
            size = SetTextureVertexElement(elements[count], offset, 1, 5, texCoord);
            kind = 2;
            geom->elementKinds.Insert(texCoord, kind);
            ++texCoord;
            geom->vertexSize += size;
            ++count;
            offset += size;
        }
        if (sdk->texCoords[1])
        {
            size = SetTextureVertexElement(elements[count], offset, 1, 5, texCoord);
            kind = 1;
            geom->elementKinds.Insert(texCoord, kind);
            ++texCoord;
            geom->vertexSize += size;
            ++count;
            offset += size;
        }
        elem = elements + count;
        size = SetVertexElement(*elem, offset, 1, 5, texCoord);
        kind = 7;
        geom->elementKinds.Insert(texCoord, kind);
        geom->vertexSize += size;
        elem[1].stream = -1;
        geom->vertexElements = elements;
        break;
    case 4:
        BuildLeafVertexElements(4);
        break;
    case 8:
        BuildLeafVertexElements(8);
        break;
    case 0x100:
        GetGeometry(billboardGeometry.sdkGeometry, 8);
        kindMask |= 0x100;
        break;
    }
}

} // namespace GraphicsStructures

// FUNCTION: 0x00533DA0
bool GraphicsStructures::SpeedTreeModel::Compute(CSpeedTreeRT::ELightingMethod *lightingMethods,
                                                 CSpeedTreeRT::EWindMethod *windMethods)
{
    if (flags & 0x2000000)
    {
        return false;
    }
    SetBranchLightingMethod(lightingMethods[0]);
    SetLeafLightingMethod(lightingMethods[1]);
    SetFrondLightingMethod(lightingMethods[2]);
    SetBranchWindMethod(windMethods[0]);
    SetLeafWindMethod(windMethods[1]);
    SetFrondWindMethod(windMethods[2]);
    SetTreeSize(unk1C0, unk1C4);
    if (CSpeedTreeRT::Compute(0, 1, true))
    {
        memcpy(branchMaterialColors, GetBranchMaterial(), sizeof(branchMaterialColors));
        memcpy(leafMaterialColors, GetLeafMaterial(), sizeof(leafMaterialColors));
        memcpy(frondMaterialColors, GetFrondMaterial(), sizeof(frondMaterialColors));
        GetLightShaderParams(lightShaderParams);
        ScaleExtent(branchMaterialColors, lightShaderParams.materialAmbientScalar);
        ScaleExtent(leafMaterialColors, lightShaderParams.materialAmbientScalar);
        ScaleExtent(frondMaterialColors, lightShaderParams.materialAmbientScalar);
        SetLeafRockingState(true);
        CSpeedTreeRT::SetDropToBillboard(true);
        BuildGeometry(1);
        BuildGeometry(2);
        BuildGeometry(4);
        BuildGeometry(8);
        BuildGeometry(0x100);
        if (GetNumCollisionObjects() != 0)
        {
            flags |= 0x40000000;
        }
        if (name.Find(L"_bsh_", 0) >= 0 || name.Find(L"_gra_", 0) >= 0)
        {
            d58 = 1;
        }
        flags |= 0x2000000;
        return true;
    }
    return false;
}

typedef std::map<int, int>::_Mybase IntMapTree;

template __declspec(noinline) IntMapTree::size_type IntMapTree::count(const int &) const;

namespace GraphicsStructures
{
static __forceinline const VertexElement &ElementAt(const SpeedTreeModel::KindGeometry &geom, int index)
{
    return static_cast<const VertexElement *>(geom.vertexElements)[index];
}

static __forceinline void WriteWindAttribute(void *dest, const SpeedTreeModel::KindGeometry &geom,
                                             const CSpeedTreeRT::SGeometry::IndexedGeometry &sdk, int e)
{
    for (unsigned int i = 0; i < geom.vertexCount; ++i)
    {
        float *v =
            reinterpret_cast<float *>(static_cast<char *>(dest) + (ElementAt(geom, e).offset + geom.vertexSize * i));
        v[0] = static_cast<float>(sdk.windMatrixIndices[0][i]);
        v[1] = sdk.windWeights[0][i];
        v[2] = static_cast<float>(sdk.windMatrixIndices[1][i]);
        v[3] = sdk.windWeights[1][i];
    }
}

static __forceinline void CopyAttribute(void *dest, const SpeedTreeModel::KindGeometry &geom, const void *source,
                                        unsigned int size, int e)
{
    for (unsigned int i = 0; i < geom.vertexCount; ++i)
    {
        memcpy(static_cast<char *>(dest) + (ElementAt(geom, e).offset + geom.vertexSize * i),
               static_cast<const char *>(source) + size * i, size);
    }
}

static __forceinline bool IsMapped(const Map<int, int> &kinds, int index)
{
    return static_cast<unsigned char>(kinds.entries.count(index)) != 0;
}

// Unmapped texture-coordinate elements carry the two wind matrix indices and their weights.
// FUNCTION: 0x00533F70
void SpeedTreeModel::WriteVertices(void *destBuffer, const CSpeedTreeRT::SGeometry::IndexedGeometry *geometry,
                                   KindGeometry *vertexLayout)
{
    void *dest = destBuffer;
    const CSpeedTreeRT::SGeometry::IndexedGeometry *sdk = geometry;
    KindGeometry *geom = vertexLayout;
    const CSpeedTreeRT::SGeometry::IndexedGeometry &indexed = *sdk;
    const KindGeometry &layout = *geom;
    char *vertexBytes = static_cast<char *>(dest);
    if (geom->vertexCount == 0)
    {
        return;
    }
    ECBase::ECDynArray<unsigned short *> packed(0);
    for (int e = 0; ElementAt(*geom, e).stream != -1; ++e)
    {
        if (layout.vertexSize != geom->vertexSize)
        {
            break;
        }
        const void *source;
        unsigned int size;
        switch (ElementAt(*geom, e).usage)
        {
        case D3DDECLUSAGE_POSITION: {
            unsigned short *half = new unsigned short[geom->vertexCount * 4];
            SpeedTree::PackVec3ToHalf4(half, const_cast<float *>(sdk->positions), geom->vertexCount);
            source = half;
            size = 8;
            packed.push_back(half);
            break;
        }
        case D3DDECLUSAGE_COLOR:
            source = sdk->colors;
            size = 4;
            break;
        case D3DDECLUSAGE_NORMAL: {
            unsigned short *half = new unsigned short[geom->vertexCount * 4];
            SpeedTree::PackVec3ToHalf4(half, const_cast<float *>(sdk->normals), geom->vertexCount);
            source = half;
            size = 8;
            packed.push_back(half);
            break;
        }
        case D3DDECLUSAGE_BINORMAL: {
            unsigned short *half = new unsigned short[geom->vertexCount * 4];
            SpeedTree::PackVec3ToHalf4(half, const_cast<float *>(sdk->binormals), geom->vertexCount);
            source = half;
            size = 8;
            packed.push_back(half);
            break;
        }
        case D3DDECLUSAGE_TANGENT: {
            unsigned short *half = new unsigned short[geom->vertexCount * 4];
            SpeedTree::PackVec3ToHalf4(half, const_cast<float *>(sdk->tangents), geom->vertexCount);
            source = half;
            size = 8;
            packed.push_back(half);
            break;
        }
        case D3DDECLUSAGE_TEXCOORD: {
            if (!IsMapped(geom->elementKinds, ElementAt(*geom, e).usageIndex))
            {
                WriteWindAttribute(dest, *geom, *sdk, e);
                continue;
            }
            int slot = ElementAt(*geom, e).usageIndex;
            source = sdk->texCoords[geom->elementKinds.FindValue(slot)];
            size = 8;
            break;
        }
        default:
            continue;
        }
        if (source != 0)
        {
            CopyAttribute(dest, *geom, source, size, e);
        }
    }
    for (unsigned int i = 0; i < packed.InlineSize(); ++i)
    {
        delete[] packed[i];
    }
}

unsigned int __cdecl GetVertexStride(VertexElement *elements); // 0x0053AFF0

static __forceinline void *ParameterName(const ECBase::ECString &name)
{
    return const_cast<ECBase::ECString *>(&name);
}

// FUNCTION: 0x00534230
void SpeedTreeForest::BuildBillboards(bool all)
{
    allBillboards = all;
    if (GetModelGroupCount() == 0)
    {
        return;
    }
    unsigned int count = 0;
    for (unsigned int i = 0; i < GetModelGroupCount(); ++i)
    {
        ModelGroup *group = GetModelGroupAt(i);
        if (!group->model->d58)
        {
            count += group->instances.InlineSize();
        }
    }
    if (count == 0)
    {
        return;
    }
    billboardVertexDeclaration = new VertexElement[6];
    billboardVertexDeclaration[0].type = 3;
    billboardVertexDeclaration[0].usage = 0;
    billboardVertexDeclaration[0].method = 0;
    billboardVertexDeclaration[0].offset = 0;
    billboardVertexDeclaration[0].stream = 0;
    billboardVertexDeclaration[0].usageIndex = 0;
    billboardVertexDeclaration[1].type = 3;
    billboardVertexDeclaration[1].usage = 5;
    billboardVertexDeclaration[1].method = 0;
    billboardVertexDeclaration[1].offset = 16;
    billboardVertexDeclaration[1].stream = 0;
    billboardVertexDeclaration[1].usageIndex = 0;
    billboardVertexDeclaration[2].type = 3;
    billboardVertexDeclaration[2].usage = 5;
    billboardVertexDeclaration[2].method = 0;
    billboardVertexDeclaration[2].offset = 32;
    billboardVertexDeclaration[2].stream = 0;
    billboardVertexDeclaration[2].usageIndex = 1;
    billboardVertexDeclaration[3].type = 3;
    billboardVertexDeclaration[3].usage = 5;
    billboardVertexDeclaration[3].method = 0;
    billboardVertexDeclaration[3].offset = 48;
    billboardVertexDeclaration[3].stream = 0;
    billboardVertexDeclaration[3].usageIndex = 2;
    billboardVertexDeclaration[4].type = 3;
    billboardVertexDeclaration[4].usage = 5;
    billboardVertexDeclaration[4].method = 0;
    billboardVertexDeclaration[4].offset = 64;
    billboardVertexDeclaration[4].stream = 0;
    billboardVertexDeclaration[4].usageIndex = 3;
    billboardVertexDeclaration[5].stream = -1;
    billboardVertexStride = GetVertexStride(billboardVertexDeclaration);

    ModelGroup *first = GetModelGroupAt(0);
    Graphics::MaterialObjectManager *manager = Graphics::MaterialObjectManager::Get();
    if (billboardMaterial)
    {
        delete billboardMaterial;
    }
    billboardMaterial =
        static_cast<Graphics::MaterialObjectInstance *>(manager->CreateInstance(ParameterName(L"SPT_Billboards0")));
    if (!billboardMaterial)
    {
        return;
    }
    SpeedTreeModel *model = first->model;
    billboardMaterial->SetParameter(L"g_vLightDiffuse", *reinterpret_cast<Math::VectorUA4f *>(model->lightDiffuse),
                                    true);
    billboardMaterial->SetParameter(L"g_vCameraAngles", SpeedTree::CameraAngles, true);
    billboardMaterial->SetParameter(L"g_vLightDir", *reinterpret_cast<Math::VectorUA4f *>(model->lightDirection), true);
    billboardMaterial->SetMatrixParameter(ParameterName(L"g_amBBNormals"), model->billboardNormals, true);
    billboardMaterial->SetMatrixParameter(ParameterName(L"g_amBBBinormals"), model->billboardBinormals, true);
    billboardMaterial->SetMatrixParameter(ParameterName(L"g_amBBTangents"), model->billboardTangents, true);
    billboardMaterial->SetVector4ArrayParameter(ParameterName(L"g_v360TexCoords"), &model->library->billboardTexCoords,
                                                true);
    void *irradiance = &modelGroups[0]->model->irradianceParams;
    billboardMaterial->SetVector4ArrayParameter(ParameterName(L"g_mIrradianceParams"), irradiance, true);
    CSpeedTreeRT::SMapBank maps;
    first->model->GetMapBank(maps);

    ECBase::ECString diffuse(maps.billboardMaps[0]);
    String::StripPathAndExtension(&diffuse);
    if (diffuse.size())
    {
        billboardMaterial->SetTextureParameter(L"smpDiffuseMap", diffuse);
    }
    ECBase::ECString normal(maps.billboardMaps[2]);
    String::StripPathAndExtension(&normal);
    if (normal.size())
    {
        billboardMaterial->SetTextureParameter(L"smpNormalMap", normal);
    }
    Graphics::GraphicsDriver *driver = D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver();
    if (billboardVertexStream)
    {
        Graphics::GraphicsDriver *submit = Graphics::GetSubmitDriver();
        submit->DestroyStream(billboardVertexStream);
    }
    if (billboardIndexStream)
    {
        Graphics::GraphicsDriver *submit = Graphics::GetSubmitDriver();
        submit->DestroyStream(billboardIndexStream);
    }
    if (sink)
    {
        Graphics::GraphicsDriver *submit = Graphics::GetSubmitDriver();
        submit->DestroyBatch(sink);
    }
    unsigned int vertexCount = count * 4;
    unsigned int indexCount = count * 6;
    unsigned short *indices = new unsigned short[indexCount];
    BillboardVertex *vertices = new BillboardVertex[vertexCount];
    FillStaticBillboards(vertices, indices);
    billboardVertexStream = driver->CreateVertexStream(vertices, billboardVertexStride * vertexCount, 3, 1, 0, 0);
    if (!billboardVertexStream)
    {
        delete[] vertices;
        delete[] indices;
        return;
    }
    billboardIndexStream = driver->CreateIndexStream(indices, indexCount * 2, 3, 0);
    if (!billboardIndexStream)
    {
        Graphics::GraphicsDriver *submit = Graphics::GetSubmitDriver();
        submit->DestroyStream(billboardVertexStream);
        billboardVertexStream = 0;
        delete[] vertices;
        delete[] indices;
        return;
    }
    Renderer::VertexStreamEntry stream;
    stream.unk8 = 0;
    stream.offset = 0;
    stream.stride = billboardVertexStride;
    stream.stream = billboardVertexStream;
    ECBase::ECDynArray<Renderer::VertexStreamEntry> streams(0);
    streams.push_back(stream);
    sink = driver->CreateIndexedBatch(billboardIndexStream, &streams, indexCount, 0, 0, 0, 0,
                                      billboardVertexDeclaration, vertexCount, 0, 0);
    sink->SetElementCount(staticBillboardCount * 6);
    delete[] vertices;
    delete[] indices;
}

} // namespace GraphicsStructures

// From
// src/Rendering/0x00534C80_GraphicsStructures_SpeedTreeForest_ModelGroup_ModelGroup.cpp
// FUNCTION: 0x00534C80
GraphicsStructures::SpeedTreeForest::ModelGroup::ModelGroup() : model(0)
{
    anyVisible = 0;
}

// FUNCTION: 0x00534CF0
void __cdecl SpeedTree::DrawFadedInstances(void *renderContext)
{
    __declspec(align(16)) Vector3 pos;
    pos.x = g_speedTreeCameraPosition.x;
    pos.y = g_speedTreeCameraPosition.y;
    pos.z = g_speedTreeCameraPosition.z;
    // The executable passes the array in ECX and leaves EDX untouched.
    typedef void(__thiscall * SortInstances)(ECBase::ECDynArray<SpeedTreeInstance *> &, const Vector3 &);
    reinterpret_cast<SortInstances>(&SortInstancesFarToNear)(g_fadedTreeInstances, pos);

    SpeedTreeInstance **begin;
    SpeedTreeInstance **end;
    g_fadedTreeInstances.GetRange(&begin, &end);
    SpeedTreeInstance *inst;
    bool visible;
    if (begin >= end)
        goto finish;

    // Peel the visibility query so VC8 shares the body without loop padding.
    inst = *begin;
    visible = inst->IsVisible();
    goto tested;

    do
    {
        inst = *begin;
        visible = inst->IsVisible();
    tested:
        if (visible)
        {
            SpeedTreeModel *model = inst->model;
            Graphics::MaterialStateOverride *mat;
            if (model->SelectKind(1))
            {
                mat = &model->branchMaterial->stateOverride;
                mat->SetMaterialOpacity(2, -1.0f);
                model->DrawInstance(inst, renderContext);
                mat->dirty = false;
            }
            if (model->SelectKind(2))
            {
                Graphics::MaterialStateOverride *mat = &model->frondMaterial->stateOverride;
                mat->SetMaterialOpacity(2, -1.0f);
                model->DrawInstance(inst, renderContext);
                mat->dirty = false;
            }
            if (model->SelectKind(4))
            {
                Graphics::MaterialStateOverride *mat = &model->leafCardMaterial->stateOverride;
                mat->SetMaterialOpacity(2, -1.0f);
                model->DrawInstance(inst, renderContext);
                mat->dirty = false;
            }
            if (model->SelectKind(8))
            {
                Graphics::MaterialStateOverride *mat = &model->leafMeshMaterial->stateOverride;
                mat->SetMaterialOpacity(2, -1.0f);
                model->DrawInstance(inst, renderContext);
                mat->dirty = false;
            }
        }
        ++begin;
    } while (begin < end);
    // Keep the loop's final comparison separate from the initial range guard.
    _ReadWriteBarrier();
finish:
    g_fadedTreeInstances.Clear(false);
}

template __declspec(noinline) void std::vector<Math::VectorUA4f>::resize(unsigned int count);

namespace SpeedTree
{
using Math::VectorUA4f;

// FUNCTION: 0x00534E80
void __cdecl GetInstanceWindMatrices(void *instanceData, void **outData, unsigned int *outBytes)
{
    GraphicsStructures::SpeedTreeInstance *instance =
        static_cast<GraphicsStructures::SpeedTreeInstance *>(instanceData);
    GraphicsStructures::SpeedTreeModel *model = instance->model;
    GraphicsStructures::SpeedTreeLibrary *library = model->library;
    if (instance->ownedBuffer)
    {
        static ECBase::ECDynArray<VectorUA4f> s_windMatrices(0);
        s_windMatrices.resize(28);
        int count = static_cast<CSpeedWind *>(instance->ownedBuffer)->GetNumWindMatrices();
        for (int i = 0; i < count; ++i)
        {
            Math::Matrix4x4f matrix;
            matrix = static_cast<CSpeedWind *>(instance->ownedBuffer)->GetWindMatrix(i);
            s_windMatrices[4 * i].VectorUA4f::VectorUA4f(static_cast<const void *>(&VectorUA4f(&matrix.row0)));
            s_windMatrices[4 * i + 1].VectorUA4f::VectorUA4f(static_cast<const void *>(&VectorUA4f(&matrix.row1)));
            s_windMatrices[4 * i + 2].VectorUA4f::VectorUA4f(static_cast<const void *>(&VectorUA4f(&matrix.row2)));
            s_windMatrices[4 * i + 3].VectorUA4f::VectorUA4f(static_cast<const void *>(&VectorUA4f(&matrix.row3)));
        }

        for (unsigned i = count; i < 7; ++i)
        {
            s_windMatrices[4 * i].VectorUA4f::VectorUA4f(
                static_cast<const void *>(&VectorUA4f(1.0f, 0.0f, 0.0f, 0.0f)));
            s_windMatrices[4 * i + 1].VectorUA4f::VectorUA4f(
                static_cast<const void *>(&VectorUA4f(0.0f, 1.0f, 0.0f, 0.0f)));
            s_windMatrices[4 * i + 2].VectorUA4f::VectorUA4f(
                static_cast<const void *>(&VectorUA4f(0.0f, 0.0f, 1.0f, 0.0f)));
            s_windMatrices[4 * i + 3].VectorUA4f::VectorUA4f(
                static_cast<const void *>(&VectorUA4f(0.0f, 0.0f, 0.0f, 1.0f)));
        }
        *outData = &s_windMatrices[0];
    }
    else
    {
        *outData = &library->windMatrices[instance->slotIndex][0];
    }
    *outBytes = 28 * sizeof(VectorUA4f);
}

} // namespace SpeedTree

float SpeedTree::s_lodFactorSquared = 1.0f;

float SpeedTree::LightAzimuth;

Math::VectorUA4f SpeedTree::LightDirection(Math::VectorUA4f::Uninitialized);

Math::VectorUA4f SpeedTree::LightDiffuse(Math::VectorUA4f::Uninitialized);

Math::VectorUA4f SpeedTree::s_lightProbeIrradiance[12] = {
    Math::VectorUA4f(Math::VectorUA4f::Uninitialized), Math::VectorUA4f(Math::VectorUA4f::Uninitialized),
    Math::VectorUA4f(Math::VectorUA4f::Uninitialized), Math::VectorUA4f(Math::VectorUA4f::Uninitialized),
    Math::VectorUA4f(Math::VectorUA4f::Uninitialized), Math::VectorUA4f(Math::VectorUA4f::Uninitialized),
    Math::VectorUA4f(Math::VectorUA4f::Uninitialized), Math::VectorUA4f(Math::VectorUA4f::Uninitialized),
    Math::VectorUA4f(Math::VectorUA4f::Uninitialized), Math::VectorUA4f(Math::VectorUA4f::Uninitialized),
    Math::VectorUA4f(Math::VectorUA4f::Uninitialized), Math::VectorUA4f(Math::VectorUA4f::Uninitialized)};

float SpeedTree::LightElevation;

// FUNCTION: 0x00535280 ECBase::ECDynArray<Math::Float4>::`default constructor closure'
void InstantiateFloat4ArrayConstructor()
{
    ECBase::ECDynArray<Math::Float4> arrays[5];
}

// FUNCTION: 0x00535290 ECBase::ECDynArray<float>::`default constructor closure'
void InstantiateFloatArrayConstructor()
{
    ECBase::ECDynArray<float> arrays[5];
}

extern __declspec(selectany) unsigned int &(ECDynArray<unsigned int>::*const g_chunkRecordAccessor)(unsigned int) =
    &ECDynArray<unsigned int>::operator[];

namespace
{
class IdPairMatches
{
  public:
    __forceinline explicit IdPairMatches(const IdPair &value) : value(value)
    {
    }
    __forceinline bool operator()(const IdPair &entry) const
    {
        return entry.second == value.second && entry.first == value.first;
    }

  private:
    const IdPair &value;
};

} // namespace

// CCParty and the exploration camera share this pointer-deleting loop at 0x006352C0.
template <class T> void ECDynArray<T>::DeleteAll(bool release)
{
    const size_t count = size();
    for (size_t i = 0; i < count; ++i)
    {
        T member = ElementAt(i);
        delete member;
    }
    if (release)
    {
        clear();
        std::vector<T>().swap(*this);
    }
    else
    {
        resize(0, 0);
    }
}

template void ECBase::ECDynArray<ActivePartyMember *>::DeleteAll(bool);

template <>
void ECBase::ECDynArray<Multithreading::SynchSafePointer<Graphics::MaterialState> >::RemoveAt(unsigned int index)
{
    if (index < size())
    {
        erase(begin() + index, begin() + index + 1);
    }
}

template <>
void ECBase::ECDynArray<Multithreading::SynchSafePointer<GraphicsStructures::Mesh> >::VectorEraseAt(unsigned int index)
{
    if (index < size())
    {
        erase(begin() + index, begin() + index + 1);
    }
}

template <>
void ECBase::ECDynArray<Multithreading::SynchSafePointer<GraphicsStructures::Morph> >::VectorEraseAt(unsigned int index)
{
    if (index < size())
    {
        erase(begin() + index, begin() + index + 1);
    }
}

template <class Iterator> static __forceinline Iterator AdvanceIterator(Iterator it, unsigned int offset)
{
    it += offset;
    return it;
}

template <class T> void ECBase::ECDynArray<T>::RemoveRange(unsigned int index, unsigned int count)
{
    if (RawFirst() && index < size())
    {
        if (index + count >= size())
            erase(AdvanceIterator(begin(), index), end());
        else
            erase(AdvanceIterator(begin(), index), AdvanceIterator(AdvanceIterator(begin(), index), count));
    }
}

// The executable's folded Clear for 4-byte elements (one body shared by the
// ECDynArray<int>, <unsigned int> and <void *> callers).
template <> void ECBase::ECDynArray<void *>::FUN_005198D0(bool releaseMemory)
{
    if (releaseMemory)
    {
        clear();
        std::vector<void *>().swap(*this);
    }
    else if (!empty())
    {
        resize(0);
    }
}

template <> void ECBase::ECDynArray<int>::FUN_005198D0(bool releaseMemory)
{
    if (releaseMemory)
    {
        clear();
        std::vector<int>().swap(*this);
    }
    else if (!empty())
    {
        resize(0);
    }
}

template <> void ECBase::ECDynArray<unsigned int>::FUN_005198D0(bool releaseMemory)
{
    if (releaseMemory)
    {
        clear();
        std::vector<unsigned int>().swap(*this);
    }
    else if (!empty())
    {
        resize(0);
    }
}

// FUNCTION: 0x005352A0
GraphicsStructures::SpeedTreeLibrary::~SpeedTreeLibrary()
{
    unsigned count = models.size();
    for (unsigned i = 0; i < count; ++i)
    {
        SpeedTreeModel *model = models[i];
        if (model)
            ::delete model;
    }
    models.Clear(false);
}

// From
// src/Rendering/0x00535440_GraphicsStructures_SpeedTreeModel_KindGeometry_KindGeometry.cpp
// FUNCTION: 0x00535440
GraphicsStructures::SpeedTreeModel::KindGeometry::KindGeometry() : indices(0)
{
    vertexElements = 0;
    vertexSize = 0;
    vertexCount = 0;
}

// From
// src/Rendering/0x005354D0_GraphicsStructures_SpeedTreeModel_KindGeometry_KindGeometry.cpp
// FUNCTION: 0x005354D0
GraphicsStructures::SpeedTreeModel::KindGeometry::~KindGeometry()
{
    if (vertexElements != 0)
    {
        operator delete(vertexElements);
    }
    unsigned int n = indices.count;
    int *arr = (int *)((Stub *)&indices)->GetDword_0x0();
    Driver *drv = (Driver *)Graphics::GetSubmitDriver();
    for (unsigned int i = 0; i < n; i++)
    {
        if (arr[i] != 0)
        {
            drv->DestroyBatch((void *)arr[i]);
        }
    }
}

// FUNCTION: 0x005355B0
GraphicsStructures::SpeedTreeModel::SpeedTreeModel(int modelId, SpeedTreeLibrary *lib)
    : library(lib), index(-1), irradianceParams(0), colorMultiplier(1.0f, 1.0f, 1.0f, 1.0f), branchMaterial(0),
      frondMaterial(0), leafCardMaterial(0), leafMeshMaterial(0), selectedMaterial(0), indexBufferHandles(0)
{
    unk1C0 = -1.0f;
    unk1C4 = -1.0f;
    field_0xD4C = 0;
    leafRockScalar = 0.0f;
    field_0xD50 = 0;
    leafRustleScalar = 0.0f;
    d58 = 0;
    cameraAzimuth = 0.0f;
    flags = 0;
    this->modelId = modelId;
    alphaMultiplier = 1.0f;
    instanceCount = 0;
    kindMask = 0;
    field_0xAB8 = 0;
    field_0xABC = 0;
    field_0xAC0 = 0;
    lodCounts = 0;
    currentGeometry = 0;
    windMatrixOffset = 0.0f;
    treeScale = 0.0f;
    field_0xD14 = 0;
    field_0xD18 = 0;
    field_0xD1C = 0;
    field_0xD20 = 0;
    field_0xD24 = 0;
    CopyVector(reinterpret_cast<Math::VectorUA4f *>(branchDiffuseScale), Math::VectorUA4f(1.0f, 1.0f, 1.0f, 1.0f));
    CopyVector(reinterpret_cast<Math::VectorUA4f *>(frondDiffuseScale), Math::VectorUA4f(1.0f, 1.0f, 1.0f, 1.0f));
    CopyVector(reinterpret_cast<Math::VectorUA4f *>(leafMeshDiffuseScale), Math::VectorUA4f(1.0f, 1.0f, 1.0f, 1.0f));
    CopyVector(reinterpret_cast<Math::VectorUA4f *>(leafCardDiffuseScale), Math::VectorUA4f(1.0f, 1.0f, 1.0f, 1.0f));
    leafLightingAdjust = 0.0f;
    s_instanceCount = s_instanceCount + 1;
    irradianceParams.resize(0xc);
}

namespace GraphicsStructures
{
// FUNCTION: 0x00535850
SpeedTreeModel::~SpeedTreeModel()
{
    if (branchMaterial != 0)
        delete branchMaterial;
    Graphics::MaterialObjectInstance *m = frondMaterial;
    branchMaterial = 0;
    if (m != 0)
        delete m;
    m = leafCardMaterial;
    frondMaterial = 0;
    if (m != 0)
        delete m;
    m = leafMeshMaterial;
    leafCardMaterial = 0;
    if (m != 0)
        delete m;
    leafMeshMaterial = 0;
    s_instanceCount--;
    ReleaseAllGeometry();
    Graphics::GraphicsDriver *volatile driver = Graphics::GetSubmitDriver();
    unsigned int count = indexBufferHandles.size();
    for (unsigned int i = 0; i < count; ++i)
    {
        void **h = indexBufferHandles.GetOrDefault(i);
        driver->DestroyStream((Graphics::RenderStream *)(*h));
    }
}

// FUNCTION: 0x005359F0
void SpeedTreeModel::FillVertexBuffer(void *dest, int kind)
{
    switch (kind)
    {
    case 1:
        WriteVertices(dest, &branchGeometry.sdkGeometry.indexed[0], &branchGeometry);
        break;
    case 2:
        WriteVertices(dest, &frondGeometry.sdkGeometry.indexed[1], &frondGeometry);
        return;
    case 4:
        FillLeafCardVertices(dest, leafCardGeometry.sdkGeometry.leafLods);
        return;
    case 8:
        FillLeafMeshVertices(dest, leafMeshGeometry.sdkGeometry.leafLods);
        return;
    }
}

// FUNCTION: 0x00535A80
void SpeedTreeModel::CreateLeafMeshLodMeshes(void *buffer, unsigned int baseOffset)
{
    unsigned int count = GetNumLeafLodLevels();
    Graphics::GraphicsDriver *driver = D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver();
    leafMeshGeometry.indices.Resize(count);
    unsigned int i = 0;
    if (count > 0)
    {
        do
        {
            unsigned int mesh = 0;
            if (field_0xAC0 != 0)
            {
                int n;
                if (i < count - 1)
                {
                    n = field_0xAC0[i + 1] - field_0xAC0[i];
                }
                else
                {
                    n = field_0xAB8 - field_0xAC0[i];
                }
                if (n != 0)
                {
                    mesh = (unsigned int)driver->CreateIndexStream(field_0xABC + field_0xAC0[i], n * 4, 2, 1);
                    indexBufferHandles.push_back((void *)mesh);
                    mesh = (unsigned int)driver->CreateIndexedBatch((void *)mesh, buffer, n, 0, baseOffset, 0, 0,
                                                                    leafMeshGeometry.vertexElements,
                                                                    leafMeshGeometry.vertexCount, 0, 0);
                }
            }
            unsigned int *dest;
            if (i >= leafMeshGeometry.indices.count)
            {
                dest = reinterpret_cast<unsigned int *>(&LodMeshArray::s_default);
            }
            else
            {
                dest = (unsigned int *)leafMeshGeometry.indices.data + i;
            }
            *dest = mesh;
            i = i + 1;
        } while (i < count);
    }
}

} // namespace GraphicsStructures

static __forceinline void SetMin(Math::AABB &box, float v)
{
    box.min.x = v;
    box.min.y = v;
    box.min.z = v;
    box.UpdateCenter();
}

static __forceinline void SetMax(Math::AABB &box, float v)
{
    box.max.x = v;
    box.max.y = v;
    box.max.z = v;
    box.UpdateCenter();
}

// FUNCTION: 0x00535BB0
GraphicsStructures::SpeedTreeForest::SpeedTreeForest(const ECBase::ECString &n, bool plainForest)
    : isPlainForest(plainForest), allBillboards(false), drawDisabled(false), staticBillboardCount(0),
      staticBillboardsEnabled(false), modelGroups(0), drawFlags(0), lastGroup(0), cameraPos(0, 0, 0), culler(0),
      stamp350(0), billboardVertexStream(0), billboardIndexStream(0), sink(0), billboardVertexStride(0),
      billboardMaterial(0), billboardVertexDeclaration(0)
{
    SetMin(cameraBounds, 1000000.0f);
    SetMax(cameraBounds, -1000000.0f);
    SetMin(cameraBounds_4A0, 1000000.0f);
    SetMax(cameraBounds_4A0, -1000000.0f);
    name = n;
    matA = *static_cast<Math::Matrix4x4f *>(Math::Matrix4x4f::GetIdentity());
    matB = *static_cast<Math::Matrix4x4f *>(Math::Matrix4x4f::GetIdentity());
    Math::Vector4f zero(0, 0, 0);
    cameraPos.v = zero.v;
    culler = static_cast<Renderer::ICuller *>(Renderer::ICuller::Create(0));
}

namespace GraphicsStructures
{
// FUNCTION: 0x00535E60
void SpeedTreeForest::DeleteAllInstances()
{
    unsigned count = modelGroups.InlineSize();
    ECBase::ECDynArray<ModelGroup *> *vec = &modelGroups;
    unsigned i = 0;
    if (count > 0)
    {
        do
        {
            (*vec)[i]->instances.DeleteAll(false);
            ++i;
        } while (i < count);
    }
    vec->DeleteAll(false);
    lastGroup = 0;
}

// FUNCTION: 0x00535ED0
SpeedTreeForest::ModelGroup *SpeedTreeForest::GetModelGroup(SpeedTreeModel *model)
{
    if (lastGroup && lastGroup->model == model)
        return lastGroup;

    unsigned count = modelGroups.size();
    ModelGroup **groups = modelGroups.Begin();
    for (unsigned i = 0; i < count; ++i)
    {
        if (groups[i]->model == model)
        {
            lastGroup = groups[i];
            return lastGroup;
        }
    }

    ModelGroup *group = new ModelGroup;
    RegisterGroup(group, model, group + 0);
    return group;
}

// FUNCTION: 0x00536010
void SpeedTreeForest::UpdateGroupLods(ModelGroup *batch)
{
    unsigned int count = batch->instances.size();
    SpeedTreeInstance **data = GetData(batch->instances);
    ECBase::ECDynArray<SpeedTreeInstance *> &billboards = batch->thirdList;
    billboards.Clear(false);
    ECBase::ECDynArray<SpeedTreeInstance *> &models = batch->pendingInstances;
    models.Clear(false);
    batch->anyVisible = 1;
    float factor = SpeedTree::s_lodFactorSquared;
    char cap = g_captureMovie;
    unsigned int i = 0;
    if (count > 0)
    {
        do
        {
            SpeedTreeInstance *inst = data[i];
            SpeedTreeInstance *const entry = inst;
            inst->SetVisible(true);
            if (inst->IsActive())
            {
                float nearD, farD;
                if (cap == 0)
                {
                    nearD = inst->nearDistanceSquared * factor;
                    farD = inst->farDistanceSquared * factor;
                }
                else
                {
                    nearD = SpeedTree::s_lodFactorSquared * SpeedTree::s_lodNearDistanceSq;
                    farD = SpeedTree::s_lodFactorSquared * SpeedTree::s_lodFarDistanceSq;
                }
                Math::Vector4f diff;
                diff.v = _mm_sub_ps(g_speedTreeCameraPosition.v, inst->position.v);
                float d = diff.x * diff.x + diff.y * diff.y + diff.z * diff.z;
                inst->SetLod(1.0f - SPEEDTREE_LOD_MIN(SPEEDTREE_LOD_MAX((d - nearD) / (farD - nearD), 0.0), 1.0));
                if (!(fabsf(inst->lod) < 0.001f))
                {
                    models.push_back(entry);
                }
                if (inst->drawBillboard != 0)
                {
                    billboards.push_back(entry);
                }
            }
            ++i;
        } while (i < count);
    }
}

#undef SPEEDTREE_LOD_MIN
#undef SPEEDTREE_LOD_MAX

// FUNCTION: 0x00536200
bool SpeedTreeForest::Cull(Renderer::ICuller *culler)
{
    float radius = bounds.radius;
    if (!culler->TestSphere((float *)&bounds.center, radius))
    {
        return false;
    }

    unsigned outer = modelGroups.size();
    ModelGroup **groups = GetData(modelGroups);
    bool any = false;
    bool fade;
    if (!(g_cutoffFade < 1.0f) || isPlainForest != 0)
        fade = false;
    else
        fade = true;
    for (unsigned i = 0; i < outer; ++i)
    {
        ModelGroup *group = groups[i];
        unsigned inner = group->instances.size();
        SpeedTreeInstance **items = GetData(group->instances);
        groups[i]->anyVisible = 0;
        for (unsigned j = 0; j < inner; ++j)
        {
            if (items[j]->IsActive())
            {
                const Math::Vector4f *center = (const Math::Vector4f *)&items[j]->sphereCenter;
                float r = items[j]->size;
                if (culler->TestSphere((float *)center, r))
                {
                    SpeedTreeInstance *instance = items[j];
                    instance->SetVisible(true);
                    if (fade)
                    {
                        g_fadedTreeInstances.Add(instance);
                    }
                    groups[i]->anyVisible = 1;
                    any = true;
                }
                else
                    items[j]->SetVisible(false);
            }
        }
    }
    return any;
}

// FUNCTION: 0x00536390
void SpeedTreeForest::UpdateLods()
{
    ModelGroup *batch;
    unsigned int i;
    unsigned int n = modelGroups.size();
    ModelGroup **arr = GetData(modelGroups);
    this->drawFlags &= 0xfffffffd;
    bool allEmpty = true;
    for (i = 0; i < n; ++i)
    {
        batch = arr[i];
        UpdateGroupLods(batch);
        if (!batch->pendingInstances.empty())
            allEmpty = false;
    }
    if (!allEmpty)
        return;
    this->drawFlags |= 2;
}

// FUNCTION: 0x00536430
void SpeedTreeForest::UpdateVisibility()
{
    static Renderer::ICuller *s_shadowCuller;
    Renderer::ICameraInternal *camera = g_speedTreeCamera;
    this->drawFlags &= ~4u;
    unsigned int flags = this->drawFlags;
    if (camera != 0)
    {
        Renderer::ICuller *c = this->culler;
        if (g_shadowPartitionActive != 0)
            c = s_shadowCuller;
        if (c != 0 && (flags & 2) == 0)
        {
            c->SetCamera(camera);
            if (this->Cull(c))
                this->drawFlags |= 4;
            this->culler->vf04();
            return;
        }
        this->drawFlags = flags | 4;
    }
}

} // namespace GraphicsStructures

// From
// src/Rendering/0x005364A0_GraphicsStructures_SpeedTreeWorld_SpeedTreeWorld.cpp
// FUNCTION: 0x005364A0
GraphicsStructures::SpeedTreeWorld::SpeedTreeWorld() : unk4(0), unk8(0.0f), windProxies(0)
{
}

// From
// src/Rendering/0x00536500_GraphicsStructures_SpeedTreeWorld_SpeedTreeWorld.cpp
// FUNCTION: 0x00536500
GraphicsStructures::SpeedTreeWorld::~SpeedTreeWorld()
{
    windProxies.DeleteAll(true);
}

namespace GraphicsStructures
{
// FUNCTION: 0x00536570
void *SpeedTreeWorld::CreateWindProxy(void *position)
{
    void *mem = ::operator new(0x30);
    WindProxy *proxy = mem ? ::new (mem, inPlace) WindProxy(this, position) : 0;
    position = proxy;
    proxy->UpdateWind();
    windProxies.push_back((WindProxy *&)position);
    return proxy;
}

} // namespace GraphicsStructures

// FUNCTION: 0x005365C0
GraphicsStructures::SpeedTreeLibrary::SpeedTreeLibrary()
    : field1C(0.0f), windPhases(0), branchMesh(0), frondMesh(0), leafCardMesh(0), leafMeshMesh(0), models(0),
      billboardTexCoords(0)
{
    flags = 1;
    CSpeedTreeRT::SetTextureFlip(true);
    windPhases.resize(5);
    billboardTexCoords.resize(0x78);
    billboardTexCoordCount = 0;
    for (unsigned int i = 0; i < 5; ++i)
    {
        windSwayTime[i] = 0.0f;
        reinterpret_cast<Math::VectorUA4f &>(windSway[i])
            .Math::VectorUA4f::VectorUA4f((const void *)&Math::VectorUA4f(0.0f, 0.0f, 0.0f, 0.0f));
        leafAngles[i].resize(0x14);
        windMatrices[i].resize(0x1c);
        windPhases[i] = (float)((float)i * (double)0.2f);
        for (unsigned int j = 0; j < 7; ++j)
        {
            windMatrices[i][j * 4 + 0].Math::VectorUA4f::VectorUA4f(
                (const void *)&Math::VectorUA4f(1.0f, 0.0f, 0.0f, 0.0f));
            windMatrices[i][j * 4 + 1].Math::VectorUA4f::VectorUA4f(
                (const void *)&Math::VectorUA4f(0.0f, 1.0f, 0.0f, 0.0f));
            windMatrices[i][j * 4 + 2].Math::VectorUA4f::VectorUA4f(
                (const void *)&Math::VectorUA4f(0.0f, 0.0f, 1.0f, 0.0f));
            windMatrices[i][j * 4 + 3].Math::VectorUA4f::VectorUA4f(
                (const void *)&Math::VectorUA4f(0.0f, 0.0f, 0.0f, 1.0f));
        }
    }
}

// FUNCTION: 0x005369C0
void GraphicsStructures::SpeedTreeLibrary::LoadWinds(void *windSettings)
{
    SS ss(std::ios::in | std::ios::out);
    std::operator<<(
        std::operator<<(
            std::operator<<(
                std::operator<<(
                    std::operator<<(
                        std::operator<<(
                            std::operator<<(
                                std::operator<<(
                                    std::operator<<(
                                        std::operator<<(std::operator<<(std::operator<<(ss, "NumWindMatricesAndLeafAn"
                                                                                            "gles 6 8 \n"),
                                                                        "WindResponseAndLimit 0.4 "
                                                                        "0.01\n"),
                                                        "MaxBendAngle 35\n"),
                                        "BranchExponent 2\n"),
                                    "LeafExponent 2\n"),
                                "GustStrengthMinMax 0.25 1\n"),
                            "GustDurationMinMax 2 5\n"),
                        "GustFrequency 0.00166667\n"),
                    "BranchOscillationX_LaLsHaHs 0.3 3 6 3\n"),
                "BranchOscillationY_LaLsHaHs 0.1 4 8 4\n"),
            "LeafRocking_LaLsHaHs 1 2 2 10\n"),
        "LeafRustling_LaLsHaHs 3 1 2 20\n");
    int len = (int)strlen(ss.str().c_str());
    const WindSettings &settings = *static_cast<const WindSettings *>(windSettings);
    int i = 0;
    do
    {
        CSpeedWind *wind = &winds[i];
        wind->Load(const_cast<char *>(ss.str().c_str()), len);
        windMatrices[i].resize(0x1c);
        rustleAngles[i].resize(0x14);
        rockAngles[i].resize(0x14);
        wind->SetWindStrengthAndDirection(settings.strength, settings.direction.x, settings.direction.y,
                                          settings.direction.z);
        float maxDuration =
            (settings.gustDurationMin > settings.gustDurationMax) ? settings.gustDurationMin : settings.gustDurationMax;
        float maxStrength =
            (settings.gustStrengthMin > settings.gustStrengthMax) ? settings.gustStrengthMin : settings.gustStrengthMax;
        wind->SetGusting(settings.gustStrengthMin, maxStrength, settings.gustFrequency, settings.gustDurationMin,
                         maxDuration);
        ++i;
    } while (i != 5);
    {
        extraWind.Load(const_cast<char *>(ss.str().c_str()), len);
    }
    extraWind.SetGusting(0.5f, 0.8f, 0.8f, 0.3f, 0.6f);
    extraWind.SetWindStrengthAndDirection(0.8f, 1.0f, 0.0f, 0.0f);
}

__forceinline bool GraphicsStructures::SpeedTreeLibrary::AddModel(SpeedTreeModel *model, SpeedTreeModel *handle,
                                                                  ECBase::ECString &sptName, float size,
                                                                  float sizeVariance)
{
    if (model->LoadTree(sptName, winds, size, sizeVariance))
    {
        models.push_back(handle);
        return true;
    }
    ::delete model;
    return false;
}

// FUNCTION: 0x00536D30
bool GraphicsStructures::SpeedTreeLibrary::AddTree(ECBase::ECString &sptName, float size, float sizeVariance)
{
    static unsigned int s_nextModelId;
    int len = sptName.size();
    if (len != 0)
    {
        if (!(sptName == g_emptyString))
        {
            if (FindModelByName(sptName) == 0 && (flags & 1))
            {
                SpeedTreeModel *model = new SpeedTreeModel(s_nextModelId, this);
                s_nextModelId++;
                return AddModel(model, model, sptName, size, sizeVariance);
            }
        }
    }
    return false;
}

namespace GraphicsStructures
{
// FUNCTION: 0x00536E80
void SpeedTreeModel::BuildIndexBuffers(void *vertexBuffers, unsigned int baseVertex, unsigned int kind)
{
    if ((kindMask & kind) == 0)
    {
        return;
    }
    const CSpeedTreeRT::SGeometry::IndexedGeometry *lists = 0;
    KindGeometry *volatile geom = 0;
    unsigned int count = 0;
    CSpeedTreeRT::SGeometry scratch;
    switch ((int)kind)
    {
    case 1:
        geom = &branchGeometry;
        lists = &branchGeometry.sdkGeometry.indexed[0];
        count = GetNumBranchLodLevels();
        break;
    case 2:
        geom = &frondGeometry;
        lists = &frondGeometry.sdkGeometry.indexed[1];
        count = GetNumFrondLodLevels();
        break;
    case 4:
        CreateLeafCardLodMeshes(vertexBuffers, baseVertex);
        return;
    case 8:
        CreateLeafMeshLodMeshes(vertexBuffers, baseVertex);
        return;
    case 0x100:
        return;
    }
    {
        FixedArray<unsigned int> *indices = &geom->indices;
        indices->Resize(count);
        D3DDriver::D3DGraphicsDriverManager *mgr = D3DDriver::D3DGraphicsDriverManager::Get();
        Graphics::GraphicsDriver *dev = mgr->GetCurrentDriver();
        for (unsigned int i = 0; i < count; ++i)
        {
            void *value = 0;
            if (lists->stripCounts[i] != 0)
            {
                int n = lists->stripLengths[i][0];
                void *buf = dev->CreateIndexStream(lists->strips[i][0], n * 4, 2, 1);
                unsigned int tmpBuf = (unsigned int)buf;
                indexBufferHandles.push_back((void *)tmpBuf);
                KindGeometry *current = geom;
                value = dev->CreateIndexedBatch(buf, vertexBuffers, n, 1, baseVertex, 0, 0, current->vertexElements,
                                                current->vertexCount, 0, 0);
            }
            Core::PointerArray *array = &geom->indices;
            void **dest = i >= array->count ? &LodMeshArray::s_default : &static_cast<void **>(array->data)[i];
            *dest = value;
        }
    }
}

} // namespace GraphicsStructures

namespace GraphicsStructures
{
// FUNCTION: 0x005370A0
void SpeedTreeForest::AddInstance(GraphicsStructures::SpeedTreeInstance *__restrict instance)
{
    SpeedTreeInstance *const *__restrict entry = &instance;
    SpeedTreeInstance *tree = instance;
    if (tree)
    {
        GrowBoundsByInstance(tree);
        SpeedTreeModel *model = tree->model;
        ModelGroup *group = GetModelGroup(model);
        group->instances.push_back(*entry);
        _ReadWriteBarrier();
    }
}

// FUNCTION: 0x005370D0
void SpeedTreeForest::Render(void *renderContext)
{
    if (g_inUmbraDepthPass == 0 || (g_depthPassColorWrite != 0 && this->allBillboards == 0))
    {
        if (!this->TryDrawStaticBillboards(renderContext))
        {
            this->UpdateCameraMoved();
            this->UpdateLods();
            this->UpdateVisibility();
            if ((this->drawFlags & 4) != 0 && g_shadowPartitionActive == 0)
                this->DrawModels(renderContext);
        }
    }
}

} // namespace GraphicsStructures

int GraphicsStructures::SpeedTreeForest::GetKind()
{
    return 11;
}

// The literal converts to a temporary before the mesh is read, as the exe does.
static __forceinline void AssignMeshName(GraphicsStructures::Mesh *target, const ECBase::ECString &name)
{
    target->name = name;
}

// FUNCTION: 0x00537150
Multithreading::SynchSafePointer<GraphicsStructures::Mesh> GraphicsStructures::SpeedTreeLibrary::BuildSharedMesh(
    unsigned int kind, unsigned int vertexCount, unsigned int stride, ECBase::ECDynArray<SpeedTreeModel *> *trees)
{
    using namespace Multithreading;

    if (vertexCount == 0)
    {
        SynchSafePointer<Mesh> empty(0);
        return empty;
    }
    Graphics::GraphicsDriver *driver = D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver();
    SynchSafePointer<Mesh> mesh(new Mesh((int)driver));
    void *buffer = operator new(vertexCount * stride);
    unsigned int count = trees->size();
    SpeedTreeModel **begin = VectorData(*trees);
    unsigned int baseVertex = 0;
    for (unsigned int i = 0; i < count; ++i)
    {
        begin[i]->FillVertexBuffer((char *)buffer + baseVertex * stride, kind);
        baseVertex += begin[i]->GetVertexCount(kind);
    }
    mesh.Get()->indexFormat = 1;
    mesh.Get()->version = 1;
    mesh.Get()->driver = driver;
    AssignMeshName(mesh.Get(), L"SpeedTreeMesh");
    mesh.Get()->SetDeviceBuffer0(driver->CreateVertexStream(buffer, vertexCount * stride, 2, 1, 0, 0));
    Mesh *targetMesh = mesh.Get();
    // the cast keeps the temporary's lifetime to its full expression: its slot
    // is the early return's, as in the exe
    const Renderer::VertexStreamEntry &binding = static_cast<const Renderer::VertexStreamEntry &>(
        Renderer::VertexStreamEntry(targetMesh->deviceBuffer0, stride));
    ECBase::ECDynArray<Renderer::VertexStreamEntry> bindings(0);
    bindings.push_back(binding);
    baseVertex = 0;
    for (unsigned int i = 0; i < count; ++i)
    {
        begin[i]->BuildIndexBuffers(&bindings, baseVertex, kind);
        baseVertex += begin[i]->GetVertexCount(kind);
        begin[i]->ReleaseGeometry(kind);
    }
    operator delete(buffer);
    return mesh;
}

// FUNCTION: 0x00537400
bool GraphicsStructures::SpeedTreeLibrary::FinishLoading()
{
    if (flags & 1)
    {
        CSpeedTreeRT::EWindMethod wind[3];
        CSpeedTreeRT::ELightingMethod lighting[3];
        lighting[0] = (CSpeedTreeRT::ELightingMethod)0;
        lighting[2] = (CSpeedTreeRT::ELightingMethod)0;
        lighting[1] = (CSpeedTreeRT::ELightingMethod)0;
        wind[0] = (CSpeedTreeRT::EWindMethod)0;
        wind[2] = (CSpeedTreeRT::EWindMethod)0;
        wind[1] = (CSpeedTreeRT::EWindMethod)0;
        ECBase::ECDynArray<SpeedTreeModel *> ids(0);
        unsigned int total;
        SpeedTreeModel **it;
        unsigned int stride = 0;
        unsigned int c1 = 0, c2 = 0, c3 = 0, c4 = 0;
        unsigned int s1 = 0, s2 = 0, s3 = 0, s4 = 0;
        total = models.size();
        it = VectorData(models);
        for (unsigned int i = 0; i < total; ++i)
        {
            SpeedTreeModel *m = it[i];
            SpeedTreeModel *target = m;
            if (m)
            {
                if (m->Compute(lighting, wind))
                {
                    c1 += m->GetVertexCount(1);
                    c2 += m->GetVertexCount(2);
                    c3 += m->GetVertexCount(4);
                    c4 += m->GetVertexCount(8);
                    if (stride < m->GetVertexStride(1))
                        stride = m->GetVertexStride(1);
                    if (s1 < m->GetVertexStride(2))
                        s1 = m->GetVertexStride(2);
                    if (s2 < m->GetVertexStride(4))
                        s2 = m->GetVertexStride(4);
                    if (s3 < m->GetVertexStride(8))
                        s3 = m->GetVertexStride(8);
                    if (s4 < m->GetVertexStride(0x100))
                        s4 = m->GetVertexStride(0x100);
                    m->AppendBillboardTexCoords(this);
                    ids.push_back(target);
                }
                else
                {
                    m->SetEnabled(false);
                }
            }
        }
        branchMesh = BuildSharedMesh(1, c1, stride, &ids);
        frondMesh = BuildSharedMesh(2, c2, s1, &ids);
        leafCardMesh = BuildSharedMesh(4, c3, s2, &ids);
        leafMeshMesh = BuildSharedMesh(8, c4, s3, &ids);
        DeleteTransientData(ids);
        flags &= ~1u;
    }
    return true;
}
