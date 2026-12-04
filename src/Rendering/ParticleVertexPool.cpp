// The original translation unit of the object 0x0054FEE0..0x00553F40 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).
#define NOMINMAX

#include "GraphicsStructures/ParticleVertexPool.h"
#include "Multithreading/ScopedLock.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "Graphics/GraphicsDriver.h"

extern GraphicsStructures::ParticleVertexPool *g_particleStandardVertexPool;

extern GraphicsStructures::ParticleVertexPool *g_particleTangentVertexPool;

#include "IRoomLayout.h"
#include "Math/VectorUA4f.h"
#include <vector>
#include <string>
#include "GraphicsStructures/ObjectNode.h"
#include "Physics/PhysicsObject.h"
#include "Quaternion.h"
#include "GraphicsStructures/ObjectNodeEmitter.h"
#include "GraphicsStructures/ObjectNodeEmitterBlueprint.h"
#include "GraphicsStructures/Morph.h"
#include "GraphicsStructures/Object.h"
#include "Animation/BlendNode.h"
#include "Animation/ClipContribution.h"
#include "Animation/KeyTrack.h"
#include "GraphicsStructures/ExportValue.h"
#include "Math/Vector4f.h"
#include "Math/Vector3f.h"
#include <math.h>
#include "GraphicsStructures/RemoteMaterial.h"
#include "GraphicsStructures/ObjectBlueprint.h"
#include "Math/Matrix4x4f.h"
#include <xmmintrin.h>
#include "GraphicsStructures/NodeAttachDependency.h"
#include "GraphicsStructures/ObjectNodeEmitterTarget.h"
#include "GraphicsStructures/TriggerSubObject.h"
#include "Graphics/ISceneInstance.h"
#include "Graphics/IMemoryFootprint.h"
#include <new>
#include "Eclipse/IGraphicsInternal.h"
#include "Math/AABB.h"
#include "Math/Sphere.h"
#include "Math/Vector3.h"
#include "Animation/ModelAnimationTree.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "Animation/ProceduralController.h"
#include "GraphicsStructures/CrustHookMap.h"
#include "GraphicsStructures/ObjectNodeCrust.h"
#include "GraphicsStructures/Dependency.h"
#include "Graphics/MaterialArtVector4f.h"
#include "Animation/AnimationTask.h"
#include "Animation/AnimationTree.h"
#include "GraphicsStructures/ObjectNodeBlueprint.h"
#include "Physics/ShapePrototype.h"
#include "Physics/PhysicsScene.h"
#include "Core/ListQueue.h"
#include "dao_vc8_intrin.h"
#include "Graphics/IRenderable.h"
#include "Graphics/IAnimatable.h"
#include "Graphics/IBaseObject.h"
#include "GraphicsStructures/GraphicsStructuresManager.h"
#include "Animation/AnimationManager.h"
#include "GraphicsStructures/ObjectNodeCloth.h"
#include "Graphics/IRenderableNode.h"
#include "GraphicsStructures/ObjectNodeMesh.h"
#include "Graphics/MaterialObjectInstance.h"
#include "Graphics/MaterialObject.h"
#include "Graphics/Material.h"
#include "Umbra/ReferenceCount.h"
#include "GraphicsStructures/LightmapRecord.h"
#include "MaterialObjectRef.h"
#include "FacialAnimation/FacialAnimationManager.h"
#include "GraphicsStructures/PhysicsNodeFunctor.h"
#include <wchar.h>
#include <intrin.h>
#include "GraphicsStructures/ParticleVertexStandard.h"
#include "GraphicsStructures/ParticleVertexTangent.h"
#include "Multithreading/SynchSafePointer.h"

class OwnerSub
{
  public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0A();
    virtual void vf0B();
    virtual void vf0C();
    virtual void vf0D();
    virtual void vf0E();
    virtual void vf0F();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf1A();
    virtual void vf1B();
    virtual void vf1C();
    virtual void vf1D();
    virtual void vf1E();
    virtual void vf1F();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual unsigned char GetFlags();
};

class PhysicsActor
{
  public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf4C(void *other);
};

namespace GraphicsStructures
{
class VSlots
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C(void *visitor);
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
    virtual void vf38(void *visitor);
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70(void *visitor);
};

} // namespace GraphicsStructures

extern ECBase::ECString g_emptyString;

__forceinline void CopyMatrix(Math::Matrix4x4f *d, const Math::Matrix4x4f *s)
{
    _mm_store_ps(&d->m00, _mm_load_ps(&s->m00));
    _mm_store_ps(&d->m10, _mm_load_ps(&s->m10));
    _mm_store_ps(&d->m20, _mm_load_ps(&s->m20));
    _mm_store_ps(&d->m30, _mm_load_ps(&s->m30));
}

namespace GraphicsStructures
{
// FUNCTION: 0x0054FEE0
void __cdecl CreateParticleVertexPools(void)
{
    g_particleStandardVertexPool = new ParticleVertexPool(0x20, 0x3fff, 0x100);
    g_particleTangentVertexPool = new ParticleVertexPool(0x44, 0x1388, 0x100);
}

// FUNCTION: 0x0054FFA0
void DestroyParticleVertexPools(void)
{
    if (g_particleStandardVertexPool != 0)
    {
        delete g_particleStandardVertexPool;
    }
    if (g_particleTangentVertexPool != 0)
    {
        delete g_particleTangentVertexPool;
    }
}

// FUNCTION: 0x0054FFD0
void LockParticleVertexPools(void)
{
    g_particleStandardVertexPool->Lock();
    g_particleTangentVertexPool->Lock();
}

// FUNCTION: 0x0054FFF0
void UnlockParticleVertexPools()
{
    g_particleStandardVertexPool->Unlock();
    g_particleTangentVertexPool->Unlock();
}

// FUNCTION: 0x00550010
void ResetParticleVertexPools()
{
    g_particleStandardVertexPool->Reset();
    g_particleTangentVertexPool->Reset();
}

} // namespace GraphicsStructures

// FUNCTION: 0x00550090
void GraphicsStructures::ObjectNode::ReleaseDrawBatch()
{
    if (drawBatch != 0)
    {
        Graphics::GraphicsDriver *driver = Graphics::GetSubmitDriver();
        driver->DestroyBatch(drawBatch);
        drawBatch = 0;
    }
}

template <>
__declspec(noinline) void std::vector<GraphicsStructures::ObjectNode *>::push_back(
    GraphicsStructures::ObjectNode *const &v)
{
    if (_Mylast != _Myend)
        *_Mylast++ = v;
    else
    {
        GraphicsStructures::ObjectNode *copy = v;
        _Insert_n(end(), 1, copy);
    }
}

// The callees take the name by address; the exe passes a temporary bound to a
// reference, whose address is taken again at the call (lea), not the
// constructor's returned this.

#pragma intrinsic(_ReadBarrier, _WriteBarrier, _ReadWriteBarrier)

namespace GraphicsStructures
{
class TriggerSubObject;

}

namespace Geometry
{
int __cdecl SegmentIntersectsPolygon(void *verts, int count, void *a, void *b, void *outPoint, void *outNormal);

}

extern ECBase::ECString g_headBaseNodeName;

extern ECBase::ECString g_mouthBaseNodeName;

extern ECBase::ECString g_neckNodeName;

namespace Math
{
float __cdecl FastSqrt(float);

}

__forceinline float LengthSquared(Math::Matrix4x4f::Row v)
{
    return v.y * v.y + v.x * v.x + v.z * v.z;
}

__forceinline void SetPoint(Math::Vector4f &v, float a, float b, float c, float d)
{
    v.x = a;
    v.y = b;
    v.z = c;
    v.w = d;
}

__forceinline float Midpoint(float a, float b)
{
    return a + (b / 2.0);
}

namespace GraphicsStructures
{
Graphics::IBaseObject *CreateBoxPrimitive(const Math::Vector4f *corner, const Math::Vector4f *size, int physics,
                                          int ownerId, int flagA, int flagB, float lifetime);

}

namespace GraphicsStructures
{
void SetPrimitiveColor(const void *colour);

void SetPrimitiveMaterialFlags(int wireframe, int flagB);

} // namespace GraphicsStructures

extern Eclipse::IGraphicsInternal *g_graphics;

template <class T> __forceinline T *NodeData(const ECBase::ECDynArray<T> *nodes)
{
    if (nodes->size() != 0)
        return const_cast<T *>(&*nodes->begin());
    return 0;
}

__forceinline void SetVec3(float *out, float x, float y, float z)
{
    out[0] = x;
    out[1] = y;
    out[2] = z;
}

namespace Geometry
{
bool ClipSegmentToAABB(void *, void *, void *, void *, float *, float *);

}

extern "C" void *memcpy(void *dst, const void *src, unsigned int count);

namespace GraphicsStructures
{
typedef ECBase::ECDynArray<ObjectNodeCrust *> CrustNodes;

}

extern "C" void _ReadBarrier();

extern "C" void _WriteBarrier();

extern "C" void _ReadWriteBarrier();

namespace GraphicsStructures
{
__forceinline void GetExportFootprint(ExportValue &value, unsigned *system, unsigned *other)
{
    Graphics::MaterialArtVector4f *material = reinterpret_cast<Graphics::MaterialArtVector4f *>(&value);
    switch (value.valueType)
    {
    case 0:
        material->Graphics::MaterialArtVector4f::GetMemoryFootprint((int *)system, (int *)other);
        _ReadBarrier();
        break;
    case 1:
        material->Graphics::MaterialArtVector4f::GetMemoryFootprint((int *)system, (int *)other);
        _WriteBarrier();
        break;
    case 2:
        material->Graphics::MaterialArtVector4f::GetMemoryFootprint((int *)system, (int *)other);
        _ReadWriteBarrier();
        break;
    case 3:
        material->Graphics::MaterialArtVector4f::GetMemoryFootprint((int *)system, (int *)other);
        break;
    }
}

} // namespace GraphicsStructures

namespace Animation
{
class ModelAnimationTree;

}

namespace GraphicsStructures
{
class ILight;

}

template <> inline ECBase::ECDynArray<GraphicsStructures::Object *>::~ECDynArray()
{
}

// This instantiation also has callers that use the out-of-line vector::size().

template <class T> __forceinline T *RangeBegin(ECBase::ECDynArray<T> &v)
{
    return v.size() != 0 ? &*v.begin() : 0;
}

template <class T> __forceinline T *RangeEnd(ECBase::ECDynArray<T> &v)
{
    return v.size() != 0 ? &*(v.end() - 1) + 1 : 0;
}

namespace
{
// the children's element range through the vector's own checked iterators

} // namespace

using namespace GraphicsStructures;

namespace Graphics
{
class ISceneInstance;

}

__forceinline Graphics::IRenderableNode *&NodeAt(ECBase::ECDynArray<Graphics::IRenderableNode *> &nodes, unsigned int i)
{
    if (i < nodes.InlineSize())
        return nodes.CheckedAt(i);
    return ECBase::ECDynArray<Graphics::IRenderableNode *>::s_default;
}

template <> inline __declspec(noinline) void std::vector<GraphicsStructures::ObjectNode *>::_Tidy()
{
    if (_Myfirst != 0)
    {
        _Destroy(_Myfirst, _Mylast);
        this->_Alval.deallocate(_Myfirst, _Myend - _Myfirst);
    }
    _Myfirst = 0;
    _Mylast = 0;
    _Myend = 0;
}

template <> inline __declspec(noinline) void std::vector<GraphicsStructures::ObjectNode *>::resize(size_type _Newsize)
{
    resize(_Newsize, 0);
}

__forceinline bool IsTarget(const GraphicsStructures::ExportValue &value, const void *target)
{
    if (value.valueType > 3)
        return false;

    switch (value.valueType)
    {
    case 0:
        return target == value.target;
    case 1:
        return target == value.target;
    case 2:
        return target == value.target;
    case 3:
        return target == value.intTarget;
    default:
        _invalid_parameter_noinfo();
    }
    return false;
}

__forceinline GraphicsStructures::ExportValue &GetExportValueOrNull(GraphicsStructures::Object *self,
                                                                    unsigned int index)
{
    if (index < self->exportValues.InlineSize())
        return self->exportValues.RawFirst()[index];
    return ECBase::ECDynArray<GraphicsStructures::ExportValue>::s_default;
}

bool __cdecl MaskedFlagsDiffer(unsigned int mask, unsigned int a, unsigned int b);

namespace GraphicsStructures
{
void *CreateBoxPrimitive(const Math::Vector4f *corner, const Math::Vector4f *size, bool physics, int ownerId,
                         bool flagA, bool flagB, float lifetime);

void SetColor(Graphics::IBaseObject *object, void *color);

} // namespace GraphicsStructures

// The world translation is the matrix's last column; the orientation comes
// from the matrix scaled by the object's uniform scale.

// From src/Rendering/0x005502D0_GraphicsStructures_Object_GetFrameDelta.cpp
// FUNCTION: 0x005502D0
double GraphicsStructures::Object::GetFrameDelta()
{
    Animation::AnimationManager *mgr = Animation::AnimationManager::Get();
    return mgr->GetFrameDelta(!((flags >> 13) & 1)) * animationSpeed;
}

namespace
{
typedef Multithreading::SynchSafePointer<Animation::AnimationTree> AnimationTreeHandle;

// GetTreeHandle constructs the handle in caller-provided return storage.

} // namespace

// attachedObjects' first element as DetachFromPhysicsScene and
// ReleaseNodePhysicsActor read it: the second default slot when empty

// FUNCTION: 0x00550650
void GraphicsStructures::ParticleVertexStandard::SetParticleVertexStandard(const Vector3 &p, const Math::Float4 &uv,
                                                                           unsigned int color)
{
    float z = p.z;
    float y = p.y;
    position.x = p.x;
    position.y = y;
    position.z = z;
    float w = uv.w;
    float v = uv.z;
    float t = uv.y;
    texcoord.x = uv.x;
    colour = color;
    texcoord.y = t;
    texcoord.z = v;
    texcoord.w = w;
}

// FUNCTION: 0x005506B0
void GraphicsStructures::ParticleVertexTangent::SetParticleVertexTangent(const Vector3 &pos, const Math::Float4 &uv,
                                                                         unsigned int color, const Vector3 &tangent,
                                                                         const Vector3 &binormal, const Vector3 &normal)
{
    float z = pos.z;
    float y = pos.y;
    float x = pos.x;
    this->position.x = x;
    this->position.y = y;
    this->position.z = z;

    float w = uv.w;
    float uz = uv.z;
    float uy = uv.y;
    float ux = uv.x;
    this->texcoord.x = ux;
    this->colour = color;
    this->texcoord.y = uy;
    this->texcoord.z = uz;
    this->texcoord.w = w;

    float nz = normal.z;
    float ny = normal.y;
    float nx = normal.x;
    this->normal.x = nx;
    this->normal.y = ny;
    this->normal.z = nz;

    float bz = binormal.z;
    float by = binormal.y;
    float bx = binormal.x;
    this->binormal.x = bx;
    this->binormal.y = by;
    this->binormal.z = bz;

    float tz = tangent.z;
    float ty = tangent.y;
    float tx = tangent.x;
    this->tangent.x = tx;
    this->tangent.y = ty;
    this->tangent.z = tz;
}
