// The original translation unit of the object 0x00A28550..0x00A29690 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "TreeInstanceArray.h"
#include "TreeInstance.h"
#include "IRoomLayout.h"
#include "FreeLODMemoryTask.h"
#include "IAreaLayout.h"
#include "Multithreading/ThreadManager.h"
#include "Renderer/FrameBufferEffects.h"
#include "ECMemory/Pools.h"
#include "GraphicsStructures/SpeedTreeForest.h"
#include "Gff4/StructReader.h"
#include "Gff4/ListReader.h"
#include "Math/Vector3f.h"
#include "Quaternion.h"
#include "ResRef.h"
#include <math.h>
#include <string.h>
#include <xmmintrin.h>

float *IRoomLayout::GetLayoutBoundsCenter(float *out)
{
    out[0] = layoutBoundsCenter.x;
    out[1] = layoutBoundsCenter.y;
    out[2] = layoutBoundsCenter.z;
    return out;
}

inline FreeLODMemoryTask::FreeLODMemoryTask(unsigned int a, unsigned int b) : Multithreading::Task(7)
{
    poolA = reinterpret_cast<void *>(b);
    poolB = reinterpret_cast<void *>(a);
}

#include "IntLimits.h"
#include "CRoom.h"
#include "EC/ModelPlacementArray.h"
#include "ECResMan/ResMan.h"
#include "GraphicsStructures/GraphicsStructuresManager.h"
#include "RoomLoadingTask.h"
#include "ECBase/ECString.h"
#include "CClientExoApp.h"
#include "Math/SineFade.h"
#include "ECBase/ECDynArray.h"
#include "EC/ChunkManager.h"
#include "RoomMask.h"
#include "EC/ModelPlacement.h"
#include "Graphics/IBaseObject.h"
#include "Graphics/ISceneInstance.h"
#include "GraphicsStructures/ConstructObjectTask.h"
#include <hash_map>
#include "CResRef.h"
#include "Gff4/ImageView.h"
#include "Gff4/FieldIds.h"
#include "Gff4/TemplateView.h"
#include "Gff4/Field.h"
#include "Math/Vector3.h"
#include "Math/Vector4f.h"
#include "Resources.h"
#include "ECBase/ECDynArrayOps.h"

extern const float DAT_00AFFFAC;

extern const float DAT_00B58750;

extern CClientExoApp *g_clientExoApp;

template __declspec(noinline) bool std::vector<GraphicsStructures::ConstructObjectTask *>::empty() const;

struct RoomModelUse
{
    ECBase::ECString name;
    unsigned int renderableNodes;
    int primitives;
};

struct RoomModelUseCompare : stdext::hash_compare<RoomModelUse>
{
    size_t operator()(const RoomModelUse &key) const
    {
        return const_cast<ECBase::ECString &>(key.name).LowerCaseCrc32();
    }

    bool operator()(const RoomModelUse &left, const RoomModelUse &right) const
    {
        return (*this)(left) < (*this)(right);
    }
};

typedef stdext::hash_map<RoomModelUse, int, RoomModelUseCompare> RoomModelCounts;

static __forceinline bool TakeObject(CRoom *room, unsigned int i, Graphics::IBaseObject **scene)
{
    bool available = *room->pendingObjects.GetOrDefault(i) != 0;
    if (available == true)
    {
        if (scene[i])
            delete scene[i];
        scene[i] = reinterpret_cast<Graphics::IBaseObject *>(*room->pendingObjects.GetOrDefault(i));
        scene[i]->SetRoom(room);
        scene[i]->SetFlagBits(0x8000);
        *room->pendingObjects.GetOrDefault(i) = 0;
    }
    return available;
}

// Keep indexed access inline when Unload calls vector::size out of line.
static __forceinline GraphicsStructures::Object *&RoomObjectAt(
    ECBase::ECDynArray<GraphicsStructures::Object *> &objects, unsigned int index)
{
    if (objects.RawFirst() != 0 && index < objects.InlineSize())
        return objects.CheckedAt(index);
    return ECBase::ECDynArray<GraphicsStructures::Object *>::s_default;
}

static __forceinline Graphics::IBaseObject *RoomBaseObjectAt(ECBase::ECDynArray<GraphicsStructures::Object *> &objects,
                                                             unsigned int index)
{
    return reinterpret_cast<Graphics::IBaseObject *>(RoomObjectAt(objects, index));
}

static __forceinline EC::ModelPlacementArray *ModelPlacementsOf(CRoom *room)
{
    return reinterpret_cast<EC::ModelPlacementArray *>(room->GetModelPlacements());
}

static __forceinline unsigned int ListPointerCount(const Gff4::StructReader::ListPointer &list)
{
    return list.data && list.offset != ~0u ? *reinterpret_cast<const unsigned int *>(list.data + list.offset) : 0;
}

static __forceinline void ResetDarkness(Math::SineFade &fade)
{
    fade.from = 1.0f;
    fade.to = 1.0f;
    fade.active = false;
    fade.duration = 0.0f;
    fade.elapsed = 0.0f;
    fade.current = 1.0f;
}

#include <stdlib.h>
#include <windows.h>
#include <new>
#include "ECMemory/ECMemory.h"
#include "ECPrivate/MemoryManager.h"
#include "Multithreading/ScopedLock.h"

extern ECPrivate::MemoryManager *g_memoryManager;

extern int g_ecMemoryInitialized;

namespace ECMemory
{
extern bool s_poolFallbackEnabled;

}

namespace
{
struct PoolTls
{
    unsigned int ids[32];
    unsigned int count;
};

extern __declspec(thread) PoolTls g_poolTls;

} // namespace

#include "World.h"
#include "CCArea.h"
#include "CCModule.h"
#include "CCObject.h"
#include "Eclipse/IGraphicsInternal.h"
#include "Math/CollisionOutputParameter.h"
#include "Physics/IPhysicsScene.h"
#include "World/HitResult.h"

namespace ECBase
{
template <> __forceinline void ECDynArrayResizeDefault(std::vector<Math::CollisionOutputParameter> &v, unsigned int n)
{
    v.resize(n);
}

} // namespace ECBase

extern Eclipse::IGraphicsInternal *g_graphics;

// Use the template-view storage for the unaligned orientation between field
// reads.
__forceinline void *operator new(size_t, Gff4::TemplateView *storage)
{
    return storage;
}

static __forceinline bool HasBit(unsigned int flags, unsigned int bit)
{
    return ((flags >> bit) & 1) ? true : false;
}

static __forceinline float DistanceSquared(const Math::Vector4f &point, const Math::Vector4f &camera)
{
    Math::Vector4f delta;
    delta.v = _mm_sub_ps(point.v, camera.v);
    return delta.y * delta.y + delta.x * delta.x + delta.z * delta.z;
}

static __forceinline float *ProjectablePosition(const Math::Vector4f &position)
{
    return const_cast<float *>(&position.x);
}

template __declspec(noinline) bool std::vector<Math::CollisionOutputParameter>::empty() const;

template <> __forceinline ECBase::ECDynArray<Math::CollisionOutputParameter>::~ECDynArray()
{
}

// FUNCTION: 0x00A28550
void IRoomLayout::EnsureFrameBufferEffects()
{
    if (frameBufferEffects == 0)
    {
        frameBufferEffects = new Renderer::FrameBufferEffects(3);
    }
}

// FUNCTION: 0x00A285C0
ECBase::ECDynArray<GraphicsStructures::Object *> *IRoomLayout::GetSceneObjectVector()
{
    return (ECBase::ECDynArray<GraphicsStructures::Object *> *)(&sceneObjects);
}

// FUNCTION: 0x00A285D0
bool CRoom::SeesRoom(CRoom *otherRoom)
{
    if (otherRoom != 0)
        return masks.Intersects(&otherRoom->masks.vis[0]);
    return false;
}

// The out-of-line ECDynArray members this unit calls (instantiated at the end of the unit).

// FUNCTION: 0x00A28600
bool __cdecl ECMemory::AllocateSubPools(int a, int b, void *idA, void *idB, void *extra)
{
    *(int *)idA = -1;
    *(int *)idB = -1;
    return true;
}

// From src/World/0x00A28620_TreeInstance_TreeInstance.cpp
// FUNCTION: 0x00A28620
inline TreeInstance::TreeInstance()
{
    positionX = 0.0f;
    positionY = 0.0f;
    positionZ = 0.0f;
    rotationX = 0.0f;
    rotationY = 0.0f;
    rotationZ = 0.0f;
    rotationW = 1.0f;
    tintRed = 0.0f;
    tintGreen = 0.0f;
    tintBlue = 0.0f;
    tintAlpha = 0.0f;
}

// The exe's empty destructor is the shared bare ret 0x005BDCF0 (annotated in GFxAction_unit.cpp).
TreeInstance::~TreeInstance()
{
}

TreeInstance TreeInstanceArray::s_default;

// FUNCTION: 0x00A28650
void IRoomLayout::SetBounds(const void *first, const void *second)
{
    const Math::Vector4f *pa = (const Math::Vector4f *)first;
    const Math::Vector4f *pb = (const Math::Vector4f *)second;
    struct Box
    {
        __declspec(align(16)) float lo[4];
        __declspec(align(16)) float hi[4];
    } box;
    box.hi[0] = (pa->x > pb->x) ? pa->x : pb->x;
    box.hi[1] = (pa->y > pb->y) ? pa->y : pb->y;
    box.hi[2] = (pa->z > pb->z) ? pa->z : pb->z;
    box.lo[0] = (pa->x < pb->x) ? pa->x : pb->x;
    box.lo[1] = (pa->y < pb->y) ? pa->y : pb->y;
    box.lo[2] = (pa->z < pb->z) ? pa->z : pb->z;
    __m128 vhi = *(__m128 *)box.hi;
    __m128 vlo = *(__m128 *)box.lo;
    _mm_store_ps((float *)&bounds.max, vhi);
    _mm_store_ps((float *)&bounds.min, vlo);
    Math::Vector4f sum;
    _mm_store_ps((float *)&sum, _mm_add_ps(vlo, vhi));
    Math::Vector4f c;
    Math::Vector4f *cp = (Math::Vector4f *)Vector3::DivideScalar(&c, &sum, 2.0f);
    boundsCenter.v = cp->v;
    *(__m128 *)box.lo = _mm_sub_ps(vhi, vlo);
    float lenSq = (box.lo[1] * box.lo[1] + box.lo[0] * box.lo[0]) + box.lo[2] * box.lo[2];
    float r = (float)sqrt((double)lenSq);
    boundsRadius = (float)(r * 0.5);
}

// FUNCTION: 0x00A287A0
TreeInstanceArray::TreeInstanceArray(unsigned int n)
{
    data = 0;
    count = n;
    if (n > 0)
    {
        data = new TreeInstance[n];
    }
}

// FUNCTION: 0x00A28840
void TreeInstanceArray::Clear()
{
    if (data)
    {
        delete[] data;
    }
    data = 0;
    count = 0;
}

// FUNCTION: 0x00A28880
void *IRoomLayout::GetSceneObject(unsigned int index)
{
    GraphicsStructures::Object *result = 0;
    if (index < GetSceneObjectCount())
        result = sceneObjects[index];
    return (void *)(result);
}

// FUNCTION: 0x00A288E0
void IRoomLayout::ReadScatterObject(Gff4::StructReader *reader, EC::ModelPlacement *placement)
{
    Gff4::TemplateView view;
    placement->objectParams.objectId = -1;
    const wchar_t *fallback = 0;
    Gff4::Field *field = reader->GetTemplateView(&view)->FindFieldById(0xD2D);
    placement->objectParams.name.Assign(static_cast<const wchar_t *>(reader->ReadStringPtr(field, &fallback)));
    placement->transform.positionX = 0.0f;
    placement->transform.positionY = 0.0f;
    placement->transform.positionZ = 0.0f;
    Math::VectorUA4f *orientation = new (&view) Math::VectorUA4f(true);
    placement->transform.orientationX = orientation->x;
    placement->transform.orientationY = orientation->y;
    placement->transform.orientationZ = orientation->z;
    fallback = 0;
    placement->transform.orientationW = orientation->w;
    field = reader->GetTemplateView(&view)->FindFieldById(0xD2E);
    placement->objectParams.word.Assign(static_cast<const wchar_t *>(reader->ReadStringPtr(field, &fallback)));
    placement->objectParams.pool.Assign(L"-1");
}

// The array's destructor (a jump to Clear), emitted out of line where the layout's destructor does not inline it.
// FUNCTION: 0x00A289B0 TreeInstanceArray::~TreeInstanceArray

template <class T> __forceinline void CopyRotation(T &d, const TreeInstance &s)
{
    d.x = s.orientation.x;
    d.y = s.orientation.y;
    d.z = s.orientation.z;
    d.w = s.orientation.w;
}

// FUNCTION: 0x00A289C0
void TreeInstanceArray::Resize(unsigned int n)
{
    unsigned int zero = 0;
    TreeInstance *nd = (TreeInstance *)zero;
    if (n > zero)
    {
        nd = new TreeInstance[n];
        unsigned int m = count;
        if (n < (unsigned int)count)
        {
            m = n;
        }
        for (unsigned int i = 0; i < m; ++i)
        {
            TreeInstance *s = &data[i];
            TreeInstance *d = &nd[i];
            d->id = s->id;
            d->position = s->position;
            CopyRotation(d->orientation, *s);
            d->scale = s->scale;
            d->tintBits = s->tintBits;
            d->drawDistance = s->drawDistance;
        }
        if (data)
        {
            delete[] data;
        }
        count = n;
        data = nd;
    }
    else
    {
        Clear();
    }
}

// FUNCTION: 0x00A28B30
unsigned int IRoomLayout::GetSceneObjectCount()
{
    return sceneObjects.InlineSize();
}

// FUNCTION: 0x00A28D50
void IRoomLayout::ReadTreeInstances(Gff4::StructReader *reader)
{
    Gff4::ListReader list;
    union {
        Gff4::TemplateView listTemplate;
        __declspec(align(16)) float positionResult[4];
    };
    float rotationResult[4];
    float tintResult[4];
    unsigned int n;
    unsigned int i = 0;

    void *field = reader->GetTemplateView(&listTemplate)->FindFieldById(0xd1a);
    reader->ReadList(&list, field);
    n = 0;
    if (list.base != 0 && (n = *(unsigned int *)list.base) != 0 && treeInstances.count == 0)
    {
        TreeInstanceArray *arr = &treeInstances;
        arr->Resize(n);
        for (i = 0; i < n;)
        {
            unsigned int idDefault = 0;
            unsigned char flagDefault = 0;
            Quaternion rotationDefault(0, 0, 0, 1);
            float scaleDefault = 0.0f;
            float tintDefault[4] = {1.0f, 1.0f, 1.0f, 1.0f};
            do
            {
                Gff4::TemplateView idTemplate;
                Gff4::TemplateView positionTemplate;
                Gff4::TemplateView scaleTemplate;
                Gff4::TemplateView tintTemplate;
                Gff4::TemplateView flagsTemplate;
                Gff4::StructReader elem = list.GetStructElement(i);
                TreeInstance *p;
                if (i >= (unsigned int)arr->count)
                {
                    p = &TreeInstanceArray::s_default;
                }
                else
                {
                    p = &arr->data[i];
                }
                field = elem.GetTemplateView(&idTemplate)->FindFieldById(0xd1d);
                p->id = elem.ReadDword((unsigned int *)field, &idDefault);
                elem.ReadFloatVector3(positionResult, elem.GetTemplateView(&positionTemplate)->FindFieldById(4),
                                      &static_cast<const Vector3f &>(Vector3f()).x);
                p->position = *(__m128 *)positionResult;

                float *r = (float *)elem.ReadFloatVector4ById(rotationResult, 5, &rotationDefault.x);
                p->orientation.x = r[0];
                p->orientation.y = r[1];
                p->orientation.z = r[2];
                p->orientation.w = r[3];

                field = elem.GetTemplateView(&scaleTemplate)->FindFieldById(0xd1c);
                p->scale = elem.ReadFloat(field, &scaleDefault);

                elem.ReadFloatVector4(tintResult, elem.GetTemplateView(&tintTemplate)->FindFieldById(0xd2f),
                                      tintDefault);
                float color[4] = {tintResult[0], tintResult[1], tintResult[2], 0};
                unsigned int first = *(const volatile unsigned int *)&color[0];
                color[3] = tintResult[3];
                unsigned int second = *(const volatile unsigned int *)&color[1];
                unsigned int third = *(const volatile unsigned int *)&color[2];
                unsigned int fourth = *(const unsigned int *)&color[3];
                volatile unsigned int *dst = (unsigned int *)&p->tintBits;
                dst[0] = first;
                dst[1] = second;
                dst[2] = third;
                dst[3] = fourth;

                field = elem.GetTemplateView(&flagsTemplate)->FindFieldById(0xd33);
                p->drawDistance = elem.ReadByte(field, &flagDefault);
            } while (++i < n);
        }
    }
}

// FUNCTION: 0x00A28FC0
void IRoomLayout::BuildVisibilityMasks(IAreaLayout *layout)
{
    if (layout != 0)
    {
        unsigned int count = visibilityList.InlineSize();
        unsigned int *ids = visibilityList.Begin();
        RoomMask *rb = &masks;
        rb->SetOwn(GetIndex());
        unsigned int i = 0;
        if (count > 0)
        {
            do
            {
                IRoomLayout *room = static_cast<IRoomLayout *>(layout->GetRoomById(ids[i]));
                if (room != 0)
                {
                    Bits4 bits = rb->FromIndex(room->GetIndex());
                    Bits4 *vb = &rb->own;
                    vb->a = vb->a | bits.a;
                    vb->b = vb->b | bits.b;
                    vb->c = vb->c | bits.c;
                    vb->d = vb->d | bits.d;
                }
                i = i + 1;
            } while (i < count);
        }
    }
    else
    {
        memset(&masks.vis, -1, 16);
        memset(&masks.own, -1, 16);
    }
}

// FUNCTION: 0x00A290E0
IRoomLayout::~IRoomLayout()
{
    if (collisionTreeForest != 0)
    {
        collisionTreeForest->DeleteAllInstances();
        delete collisionTreeForest;
        collisionTreeForest = 0;
    }
    if (plainTreeForest != 0)
    {
        plainTreeForest->DeleteAllInstances();
        delete plainTreeForest;
        plainTreeForest = 0;
    }
    Renderer::FrameBufferEffects *fbe = frameBufferEffects;
    if (fbe != 0)
    {
        fbe->~FrameBufferEffects();
        ::operator delete(fbe);
        frameBufferEffects = 0;
    }
    int *p = &poolIds[2];
    int i = 2;
    do
    {
        ECMemory::FreeSubPool(p[-2]);
        ECMemory::FreeSubPool(*p);
        ++p;
        i = i - 1;
    } while (i != 0);
}

// FUNCTION: 0x00A29220
void IRoomLayout::SetSeen(int state, int immediate)
{
    seenState = state;
}

// The element at p, checked against the array's end as the exe has it inline: 0
// when the array is empty.
static __forceinline GraphicsStructures::Object **SceneObjectOrNull(
    ECBase::ECDynArray<GraphicsStructures::Object *> &objects, GraphicsStructures::Object **p)
{
    if ((p == 0 ? 0 : (unsigned int)(objects.RawLast() - p)) != 0)
    {
        if (p > objects.RawLast())
            _invalid_parameter_noinfo();
        if (p >= objects.RawLast())
            _invalid_parameter_noinfo();
        return p;
    }
    return 0;
}

// FUNCTION: 0x00A29230
void *IRoomLayout::GetSceneObjectsBegin()
{
    if (!sceneObjects.empty())
    {
        return SceneObjectOrNull(sceneObjects, sceneObjects.RawFirst());
    }
    return 0;
}

// The direction with x, y and z negated.
static __forceinline Math::Vector4f NegatedXYZ(const Math::Vector4f *v)
{
    return Math::Vector4f(-v->x, -v->y, -v->z, v->w);
}

// FUNCTION: 0x00A29400
IRoomLayout::IRoomLayout()
    : positionY((static_cast<EC::ChunkManager *volatile &>(chunkManager) = 0, *(volatile int *)&roomId = -1,
                 *(volatile float *)&positionX = 0.0f, 0.0f)),
      positionZ(0.0f), rotationX(0.0f), rotationY(0.0f), rotationZ(0.0f), rotationW(0.0f),
      dynShadowDirection(NegatedXYZ(Math::Vector4f::UnitZW())), fogColor(1.0f, 1.0f, 1.0f),
      fogMaxDistance((*(volatile unsigned char *)&dynShadowEnabled = 1, 500.0f)), fogMinDistance(0.0f),
      fogMaxIntensity(0.1f), visibilityList((reinterpret_cast<ResRef *>(&name)->ResRef::ResRef(), 0)), lightVisList(0),
      connectivityList(0), treeForestFlags(0), layoutBoundsCenter(reinterpret_cast<const Vector3 &>(Vector3f::Zero())),
      collisionTreeForest(0), plainTreeForest(0), treeInstances(0), bounds(), frameBufferEffects(0), loadState(3),
      requestedState(0), unk26C(0), rmlLoaded(0),
      // Clear both visibility masks before constructing the scene object list.
      sceneObjects((memset(&masks.own, 0, sizeof masks.own), memset(&masks.vis, 0, sizeof masks.vis), 0)),
      boundsCenter(0.0f, 0.0f, 0.0f), boundsRadius(0.0f), unk2D4(0)
{
    poolIds[0] = -1;
    poolIds[2] = -1;
    poolIds[1] = -1;
    poolIds[3] = -1;
}

// the exe folds this trivial body with Stub::ReturnZeroFloat (0x0083A430)
float IRoomLayout::GetDarknessLevel()
{
    return 0.0f;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void IRoomLayout::SetFadeEnabled(bool)
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void IRoomLayout::Show(bool)
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void IRoomLayout::UpdateDarkness(float)
{
}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void IRoomLayout::NoOp()
{
}
