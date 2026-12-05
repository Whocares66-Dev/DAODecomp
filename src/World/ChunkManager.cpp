// The original translation unit of the object 0x005C8210..0x005CA610 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#define FBICopyBackbufferToTarget(target) FBICopyBackbufferToTarget(target) throw()
#define FBICopyTargetToTarget(...) FBICopyTargetToTarget(__VA_ARGS__) throw()
#define FBIAssignFloat32ToResource(resource, value) FBIAssignFloat32ToResource(resource, value) throw()

#include "Math/CollisionOutputParameter.h"
#include "EC/ChunkManager.h"
#include "GameModeLoadingState.h"
#include "EC/CExteriorChunk.h"
#include "GraphicsStructures/SpeedTreeForest.h"
#include "Graphics/ISceneInstance.h"
#include "GraphicsStructures/CSpeedTreeWind.h"
#include "ILayoutPolicy.h"
#include "CResRef.h"
#include "EC/ChunkViewer.h"
#include "GraphicsStructures/GraphicsStructuresManager.h"
#include "GraphicsStructures/SpeedTreeLibrary.h"
#include "Gff4/StructReader.h"
#include "Gff4/ListReader.h"
#include "FixedArray.h"
#include "CClientExoApp.h"
#include "EclipseGame.h"
#include "AtmosphereSky.h"
#include "Math/Float4.h"
#include "CRoom.h"
#include "ECMemory/Pools.h"
#include "IGUISystem.h"
#include "LodManager.h"
#include "Graphics/ICamera.h"
#include <math.h>
#include "Renderer/FrameBufferEffect.h"
#include "Renderer/FrameBufferFilter.h"
#include "Renderer/FBIDumpRenderTarget.h"
#include "Renderer/FBEffectBuilderXML2.h"
#include "Renderer/FBFloat32Resource.h"
#include "Renderer/FBIRunSemantic.h"
#include "Renderer/FrameBufferStage.h"
#include "Renderer/SubmissionQueueProgram.h"
#include <wchar.h>
#include "Renderer/FrameBufferResource.h"
#include "ECBase/ECDynArrayOps.h"
#include "CCameraFixedPolicy.h"
#include "EC/IndoorStreamPolicy.h"
#include "IAreaLayout.h"
#include "Gff4/ImageView.h"
#include "Gff4/TemplateView.h"
#include "Physics/IPhysicsScene.h"
#include "Core/PointerArray.h"
#include "IRoomLayout.h"
#include "PtrVector.h"
#include <vector>
#include "Map.h"
#include "WStringMap.h"
#include <string>
#include "WorldDatabase.h"
#include "Core/Vector.h"
#include "CCArea.h"
#include "EclipsePrivate/CContent.h"
#include "Renderer/LightManagerDefault.h"
#include "SpeedTree.h"
#include "Math/VectorUA4f.h"
#include "Math/Vector4f.h"
#include "Math/Vector3.h"
#include "EC/RoomBounds.h"
#include <new>
#include "EC/RoomBoundsMap.h"

extern const double DAT_00AFFF78;

extern ECBase::ECString g_emptyString;

int g_chunkTeleportLoading;

namespace SpeedTree
{
void __cdecl SetAllocator();

}

namespace EC
{
void GetRoomResourceSizes(int mode, void *name, bool layoutChunk, int *size, int *gpuSize);

}

EC::ChunkManager *EC::ChunkManager::s_instance;

unsigned int EC::ChunkManager::s_globalFlags;

const double EC::ChunkManager::s_viewerJumpDistanceSquared = 900.0;

static __forceinline IRoomLayout *&RoomRef(FixedArray<IRoomLayout *> &rooms, unsigned int i)
{
    if (i >= rooms.count)
        return FixedArray<IRoomLayout *>::s_default;
    return static_cast<IRoomLayout **>(rooms.data)[i];
}

template <> inline __declspec(noinline) void std::vector<EC::ChunkViewer *>::push_back(EC::ChunkViewer *const &val)
{
    this->insert(this->end(), val);
}

template __declspec(noinline) bool std::vector<unsigned int>::empty() const;

static __forceinline Graphics::IBaseObject *CreateSkydome(const ECBase::ECString &modelName,
                                                          const ECBase::ECString &objectName)
{
    GraphicsStructures::GraphicsStructuresManager *manager = GraphicsStructures::GraphicsStructuresManager::Get();
    return static_cast<Graphics::IBaseObject *>(manager->CreateObjectFromArgs(
        const_cast<ECBase::ECString *>(&modelName), const_cast<ECBase::ECString *>(&objectName), -1, -1, 0,
        &g_emptyString, &g_emptyString));
}

extern int g_graphicsDetailLevel;

extern void *g_pendingFBBind;

typedef WStringMap<Renderer::FrameBufferResource *>::Map ResourceMap;

typedef ResourceMap::_Mybase ResourceTree;

template <> inline __declspec(noinline) ECBase::ECDynArray<Renderer::FrameBufferStage *>::~ECDynArray()
{
}

template <> inline __declspec(noinline) ECBase::ECDynArray<Renderer::FrameBufferEffect *>::~ECDynArray()
{
}

template <> Renderer::FrameBufferStage **ECBase::ECDynArray<Renderer::FrameBufferStage *>::DataOrNull();

namespace ECBase
{
template <> __forceinline void ECDynArrayResizeDefault(std::vector<Math::CollisionOutputParameter> &v, unsigned int n)
{
    v.resize(n);
}

} // namespace ECBase

// The rooms' element, or the static default past the end, as the layout's
// members read it inline (the address library's
// FixedArray<IRoomLayout*>::s_default 0x00C326EC)
__forceinline IRoomLayout **RoomSlot(FixedArray<IRoomLayout *> &rooms, unsigned int i)
{
    if (i >= rooms.count)
        return &FixedArray<IRoomLayout *>::s_default;
    return rooms.Data() + i;
}

// Folded with FixedArray<unsigned int>::Resize (0x007CB2F0).
template <> inline __declspec(noinline) void FixedArray<IRoomLayout *>::Resize(unsigned int count)
{
    if (count > 0)
    {
        IRoomLayout **dst = new IRoomLayout *[count]();
        unsigned int n = this->count;
        if (count < this->count)
            n = count;
        unsigned int i = 0;
        if (n > 0)
        {
            do
            {
                dst[i] = Data()[i];
                ++i;
            } while (i < n);
        }
        ::operator delete(data);
        data = dst;
        this->count = count;
    }
    else
    {
        Free();
    }
}

template <> std::basic_string<wchar_t, std::char_traits<wchar_t>, std::allocator<wchar_t> >::basic_string();

// From src/World/0x005C89B0_EC_ChunkManager_LoadTrees.cpp
// (not in ChunkManager.cpp: there the compiler sees GetTreeController's body,
// which the original's unit did not)

void ProfileLoadTag(int);

#include "VC8StringOperations.h"
#include "Renderer/FBRenderTargetResource.h"

// The first derived field is at +0x2C in the resource constructors.
typedef char FrameBufferResourceSize[sizeof(Renderer::FrameBufferResource) == 0x2C ? 1 : -1];

#include "Graphics/MaterialObjectInstance.h"
#include "Graphics/MaterialObjectManager.h"
#include "MaterialObjectRef.h"
#include "Renderer/FBEclipseResource.h"
#include "Graphics/RenderTarget.h"
#include <windows.h>
#include <sstream>
#include "Graphics/Texture.h"
#include "Graphics/TextureInternal.h"
#include "Graphics/GraphicsDriver.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "D3DDriver/D3DViewport.h"
#include "Math/PointUA4f.h"
#include "WideStringStream.h"
#include <xutility>
#include "Renderer/FrameBufferInstruction.h"
#include "Renderer/FBICopyBackbufferToTarget.h"
#include "Renderer/FBTextureResource.h"
#include "TexManager/TextureManager.h"
#include "Renderer/Renderer.h"
#include "Renderer/FrameBufferEffects.h"
#include <stdlib.h>
#include <ctype.h>
#include "ECBase/ECString.h"
#include "Renderer/FBIAssignEclipseParameter.h"
#include "Renderer/FBIAssignVector4fFromResource.h"
#include "Renderer/FBIAssignFloat32.h"
#include "Renderer/IFBGenericSurfaceResource.h"
#include "Renderer/FBEffectRequest.h"
#include "Renderer/FBIBindBackBuffer.h"
#include "Renderer/FBIBindTarget.h"
#include "Renderer/FBIAssignFloat32ToResource.h"
#undef FBIAssignFloat32ToResource
#include "Renderer/FBIAssignFloat32FromResource.h"

int __cdecl _wcsicmp(const wchar_t *string1, const wchar_t *string2);

extern "C" double __cdecl _wtof(const wchar_t *s);

int __cdecl swscanf(const wchar_t *buffer, const wchar_t *format, ...);

namespace Renderer
{
extern float g_effectDeltaTime;

struct DumpQuad
{
    int a, b, c, d;
};

class DumpDevice
{
  public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5(void *buf, int two, DumpQuad q, int zero);
};

} // namespace Renderer

extern void _invalid_parameter_noinfo();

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

}

__forceinline Graphics::IViewport *GetViewport(Graphics::RenderTarget *s)
{
    return s->viewport;
}

#undef FindResource

extern "C" void _ReadWriteBarrier();

#pragma intrinsic(_ReadWriteBarrier)
#undef FBICopyBackbufferToTarget
#include "Renderer/FBICopyTargetToTarget.h"
#undef FBICopyTargetToTarget
#include "Renderer/FBBackbufferResource.h"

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

// FUNCTION: 0x005C8210
EC::CExteriorChunk *EC::ChunkManager::NewExteriorChunk(int id, int cellIndex, const ECBase::ECString &name)
{
    EC::CExteriorChunk *chunk = new EC::CExteriorChunk(id, cellIndex, name);
    if (chunk != 0)
    {
        chunk->chunkManager = this;
        chunk->EnsureFrameBufferEffects();
        return chunk;
    }
    return 0;
}

// From src/World/0x005C82C0_EC_ChunkManager_LoadLayoutChunk.cpp
// FUNCTION: 0x005C82C0
void EC::ChunkManager::LoadLayoutChunk()
{
    if (layoutChunk != 0)
    {
        layoutChunk->Unload(this, false);
        scene->RemoveLayoutObjects(layoutChunk);
        if (layoutChunk != 0)
        {
            delete layoutChunk;
        }
        layoutChunk = 0;
    }
    ECBase::ECString *name = &layoutName;
    CExteriorChunk *p = NewExteriorChunk(-3, -1, *name);
    if (p != 0)
    {
        ECBase::ECString s = *name + L".rim";
        int st = ECResMan::Manager()->GetRimLoadState(&s);
        int c, d;
        if (st == 2 ? true
                    : (d = p->poolIds[2], c = p->poolIds[0], ECResMan::Manager()->LoadRim(&s, true, 0, 0, -1, c, d)))
        {
            p->LoadRml(this);
            p->BuildTreeForests(this);
            if (p->loadState != 3)
            {
                layoutChunk = p;
                p->BuildVisibilityMasks(0);
            }
            else
            {
                delete p;
                return;
            }
        }
        else
        {
            delete p;
            return;
        }
    }
}

// FUNCTION: 0x005C8410
void __cdecl EC::ChunkManager::SetGlobalFlags(unsigned int bits)
{
    s_globalFlags |= bits;
}

// FUNCTION: 0x005C8420
void __cdecl EC::ChunkManager::ClearGlobalFlags(unsigned int bits)
{
    s_globalFlags &= ~bits;
}

// FUNCTION: 0x005C8430
void EC::ChunkManager::UpdateRoomState(IRoomLayout *room, ChunkViewer **, int)
{
    int state = 1;
    if (listener4E4 != 0)
    {
        listener4E4->Decide(reinterpret_cast<Layout *>(this), 0, reinterpret_cast<Chunk *>(room), &state);
    }
    room->SetState(state, this, 0);
}

// From src/Camera/0x005C8480_CCameraFixedPolicy_DistanceXY.cpp
// FUNCTION: 0x005C8480
float CCameraFixedPolicy::DistanceXY(const Math::Vector4f *pos, Chunk *chunk)
{
    Math::Vector4f p;
    p.x = pos->x;
    p.y = pos->y;
    p.z = 0.0f;
    float squared = chunk->box120.DistanceSquared(&p);
    double d = sqrt(squared);
    float r = (float)d;
    return r;
}

// From src/World/0x005C84D0_IAreaLayout_CountPendingRooms.cpp
// FUNCTION: 0x005C84D0
int IAreaLayout::CountPendingRooms()
{
    int count = 0;
    int index = 0;
    int n = (int)GetRoomCount();
    if (n > 0)
    {
        do
        {
            IRoomLayout *room = GetRoomAtIndex(index);
            if (room != 0)
            {
                if (room->IsLoadPending())
                    count = count + 1;
            }
            index = index + 1;
            n = (int)GetRoomCount();
        } while (index < n);
    }
    return count;
}

// FUNCTION: 0x005C8520
void EC::ChunkManager::RemakeTreeBounds()
{
    int i = 0;
    int count = GetRoomCount();
    if (0 < count)
    {
        do
        {
            IRoomLayout *room = GetRoomAtIndex(i);
            if (room != 0)
            {
                GraphicsStructures::SpeedTreeForest *forest = room->GetCollisionTreeForest();
                if (forest != 0)
                    forest->RemakeBounds();
                forest = room->GetPlainTreeForest();
                if (forest != 0)
                    forest->RemakeBounds();
            }
            ++i;
            count = GetRoomCount();
        } while (i < count);
    }
}

// FUNCTION: 0x005C8600
void Core::PointerArray::DeleteAll()
{
    for (unsigned int index = 0; index < count; ++index)
    {
        delete static_cast<IRoomLayout **>(data)[index];
        static_cast<IRoomLayout **>(data)[index] = 0;
    }
}

// From src/Core/0x005C8650_Core_PointerArray_Free.cpp
// FUNCTION: 0x005C8650
inline __declspec(noinline) void Core::PointerArray::Free() throw()
{
    ::operator delete(data);
    data = 0;
    count = 0;
}

// FUNCTION: 0x005C8670
void EC::ChunkManager::Unload()
{
    if (flag510)
    {
        if (speedTreeWind != 0)
        {
            scene->speedTreeWorld->SetWind(0);
            GraphicsStructures::CSpeedTreeWind *wind = speedTreeWind;
            if (wind != 0)
            {
                delete wind;
            }
            speedTreeWind = 0;
        }
        Graphics::IBaseObject *skydome = scene538;
        if (skydome != 0)
        {
            scene->RemoveObject(skydome, false);
            skydome = scene538;
            if (skydome != 0)
            {
                delete skydome;
            }
            scene538 = 0;
        }
        IRoomLayout *chunk = layoutChunk;
        if (chunk != 0)
        {
            chunk->Unload(this, false);
            scene->RemoveLayoutObjects(layoutChunk);
            chunk = layoutChunk;
            if (chunk != 0)
            {
                delete chunk;
            }
            layoutChunk = 0;
        }
        for (unsigned int i = 0; i < rooms.count; ++i)
        {
            if (RoomRef(rooms, i) != 0)
            {
                // Reload the array bounds before invoking the room callback.
                _ReadWriteBarrier();
                RoomRef(rooms, i)->Unload(this, false);
                scene->RemoveLayoutObjects(RoomRef(rooms, i));
            }
        }
        rooms.DeleteAll();
        if (f534 != 0)
        {
            delete f534;
            f534 = 0;
        }
        if (listener4E4 != 0)
        {
            delete listener4E4;
            listener4E4 = 0;
        }
        flag510 = false;
    }
}

// From src/World/0x005C87F0_EC_ChunkManager_BuildRoomMasks.cpp
// FUNCTION: 0x005C87F0
void EC::ChunkManager::BuildRoomMasks()
{
    int n = rooms.count;
    for (unsigned int i = 0; (int)i < n; ++i)
    {
        IRoomLayout **slot = &reinterpret_cast<FixedArray<IRoomLayout *> &>(rooms)[i];
        if (*slot)
            (*slot)->BuildVisibilityMasks(this);
    }
}

void EmitWorldTemplateInstantiations(void *p);

// From src/World/0x005C8830_EC_ChunkManager_LoadWind.cpp
// FUNCTION: 0x005C8830
void EC::ChunkManager::LoadWind()
{
    if (!s2c.empty())
    {
        scene->EnableSpeedTreeWorld(true);
        GraphicsStructures::SpeedTreeWorld *world = scene->speedTreeWorld;
        if (speedTreeWind != 0)
        {
            world->SetWind(0);
            delete speedTreeWind;
        }
        GraphicsStructures::CSpeedTreeWind *w =
            (GraphicsStructures::CSpeedTreeWind *)GraphicsStructures::CSpeedTreeWind::Create((void *)5);
        bool ok = w->LoadWnd(&s2c);
        if (ok)
        {
            speedTreeWind = w;
            world->SetWind(w);
            return;
        }
        scene->EnableSpeedTreeWorld(false);
        if (w != 0)
        {
            delete w;
        }
        return;
    }
    scene->EnableSpeedTreeWorld(false);
}

// FUNCTION: 0x005C88E0
void EC::ChunkManager::LoadSkydome()
{
    if (scene538 == 0)
    {
        const ECBase::ECString &modelName = s10;
        if (modelName.empty())
            return;
        scene538 = CreateSkydome(modelName, L"Skydome");
        if (scene538 != 0)
        {
            scene538->SetFlagBits(0x1000);
            scene->AddObject(scene538, true);
        }
    }
}

// FUNCTION: 0x005C89B0
void EC::ChunkManager::LoadTrees()
{
    if (!f534->IsAcceptingTrees())
    {
        return;
    }
    unsigned int count = GetTreeControllerCount();
    if (f534 == 0)
    {
        f534 = new GraphicsStructures::SpeedTreeLibrary();
    }
    GraphicsStructures::CSpeedTreeWind *wind = speedTreeWind;
    // the wind block LoadWinds reads
    struct WindSettings
    {
        Math::Vector4f dir;
        float strength, occDirect, occReverb, gustMin, gustMax, gustFreq;
    } settings;
    Math::Vector4f &dir = settings.dir;
    dir.x = 1.0f;
    dir.y = 0.0f;
    dir.z = 0.0f;
    settings.gustFreq = 0.0f;
    settings.gustMax = 0.0f;
    settings.gustMin = 0.0f;
    settings.occReverb = 0.0f;
    settings.occDirect = 0.0f;
    if (wind != 0)
    {
        wind->GetStrengthAndDirection(&settings.strength, &dir);
        Math::Vector4f tmp;
        dir.v = *reinterpret_cast<__m128 *>(
            Vector3::Normalized(reinterpret_cast<Vector3 *>(&tmp), reinterpret_cast<const Vector3 *>(&dir)));
        wind->GetGustDurationMinMax(&settings.gustMin, &settings.gustMax);
        ((EclipsePrivate::CContent *)wind)
            ->EclipsePrivate::CContent::GetOcclusion(&settings.occDirect, &settings.occReverb);
        settings.gustFreq = wind->GetGustFrequency();
    }
    f534->LoadWinds(&settings);
    ProfileLoadTag(10);
    int i = 0;
    if (0 < (int)count)
    {
        do
        {
            ECBase::ECString *tree = static_cast<ECBase::ECString *>(GetTreeController(i));
            f534->AddTree(*tree, -1.0f, -1.0f);
            ++i;
        } while (i < (int)count);
    }
    ProfileLoadTag(10);
    f534->FinishLoading();
    float sun[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    float diffuseColor[4] = {0.0f, 0.0f, 0.0f, 0.0f};
    float figure[4] = {0.0f, 0.0f, 0.0f, 0.0f};
    unsigned char sunFlag;
    void *mgr = scene->GetManager(1);
    bool sunOk = false;
    if (mgr != 0)
    {
        sunOk = static_cast<Renderer::LightManagerDefault *>(mgr)->GetSun(&sun[0], diffuseColor, figure, &sunFlag);
    }
    __declspec(align(16)) Math::VectorUA4f light;
    if (sunOk)
    {
        light.Set(-sun[0], -sun[1], -sun[2], 1.0f);
    }
    else
    {
        light.Set(0.5773502f, 0.5773502f, 0.5773502f, 0.0f);
    }
    SpeedTree::SetLightDirection(&light.x);
    __declspec(align(16)) Math::VectorUA4f diffuse(diffuseColor[0], diffuseColor[1], diffuseColor[2], diffuseColor[3]);
    SpeedTree::LightDiffuse.Math::VectorUA4f::VectorUA4f(&diffuse);
}

// From src/World/0x005C8C50_IAreaLayout_FindRoomById.cpp
// FUNCTION: 0x005C8C50
void *IAreaLayout::FindRoomById(int id)
{
    unsigned int count = rooms.count;
    IRoomLayout **table = rooms.GetData();
    unsigned int i;
    for (i = 0; i < count; ++i)
    {
        if (table[i] != 0 && table[i]->roomId == id)
            return table[i];
    }
    return 0;
}

// From src/World/0x005C8CE0_EC_RoomBounds_RoomBounds.cpp
// FUNCTION: 0x005C8CE0 EC::RoomBounds::RoomBounds

// FUNCTION: 0x005C8D10
IRoomLayout *EC::ChunkManager::NewRoom(int index, int roomId)
{
    ECBase::ECString name;
    ECBase::ECString &resourceName = GetRoomName(index);
    ECBase::ECString::Format(&name, L"%ls[0]", resourceName.c_str());
    int size;
    int gpuSize;
    GetRoomResourceSizes(0, &resourceName, roomId == -3, &size, &gpuSize);
    int poolId;
    int gpuPoolId;
    ECMemory::AllocateSubPools(size, gpuSize, &poolId, &gpuPoolId, &name);
    IRoomLayout *room = new CRoom(index, roomId);
    if (room != 0)
    {
        room->poolIds[0] = poolId;
        room->poolIds[2] = gpuPoolId;
        room->chunkManager = this;
        room->EnsureFrameBufferEffects();
    }
    return room;
}

// From src/World/0x005C8E50_EC_ChunkManager_LoadExteriorChunks.cpp
// FUNCTION: 0x005C8E50
void EC::ChunkManager::LoadExteriorChunks()
{
    if (listener4E4)
    {
        delete listener4E4;
    }
    listener4E4 = 0;
    int iVar2 = ia4;
    int iStack_4 = ia0;
    if (iVar2 > 0 && iStack_4 > 0)
    {
        FixedArray<IRoomLayout *> *roomSlots = &this->rooms;
        roomSlots->Resize(iStack_4 * iVar2);
        if (iStack_4 > 0)
        {
            for (int y = 0; y < iStack_4; ++y)
            {
                for (int iStack_c = 0; iStack_c < iVar2; ++iStack_c)
                {
                    unsigned int key = y * iVar2 + iStack_c;
                    int roomId = GetRoomIdOfCell(key);
                    if (roomId >= 0)
                    {
                        const ECBase::ECString &name = GetRoomName(roomId);
                        EC::CExteriorChunk *ch = NewExteriorChunk(roomId, key, name);
                        if (ch == 0)
                            break;
                        ch->BuildVisibilityMasks(0);
                        ch->LoadTiles(this);
                        if (ch->loadState != 3)
                        {
                            IRoomLayout **slot = key >= roomSlots->count ? &FixedArray<IRoomLayout *>::s_default
                                                                         : roomSlots->Data() + key;
                            *slot = ch;
                        }
                        else
                        {
                            delete ch;
                            IRoomLayout **slot = key >= roomSlots->count ? &FixedArray<IRoomLayout *>::s_default
                                                                         : roomSlots->Data() + key;
                            *slot = 0;
                        }
                    }
                }
            }
        }
    }
}

// From src/World/0x005C8F90_EC_ChunkManager_LoadInteriorRooms.cpp
// FUNCTION: 0x005C8F90
void EC::ChunkManager::LoadInteriorRooms()
{
    if (listener4E4 != 0)
    {
        delete listener4E4;
    }
    listener4E4 = (ILayoutPolicy *)ILayoutPolicy::Create(4, 20.0, 120.0);
    unsigned int count = this->GetRoomCount();
    if (count > 0)
    {
        if (rooms.count > 0)
        {
            rooms.DeleteAll();
        }
        rooms.Resize(count);
        for (unsigned int key = 0; key < count; ++key)
        {
            int roomId = GetRoomIdOfCell(key);
            IRoomLayout *room = NewRoom(key, roomId);
            if (room != 0)
            {

                room->SetName(GetRoomName(roomId));
                ECBase::ECString filename = GetRoomName(roomId) + L".rml";
                room->LoadRml(filename, this);
                if (room->loadState != 3)
                {
                    RoomRef(rooms, key) = room;
                }
                else
                {
                    delete room;
                }
            }
        }
        BuildRoomMasks();
        layoutChunk = 0;
    }
    else
    {
        layoutChunk = 0;
    }
}

// FUNCTION: 0x005C9170
bool EC::ChunkManager::HasPendingRooms()
{
    mutex4B0.Lock(-1);
    bool result = !field4D0.empty();
    mutex4B0.Unlock();
    return result;
}

// FUNCTION: 0x005C91F0
template <> Renderer::FrameBufferStage **ECBase::ECDynArray<Renderer::FrameBufferStage *>::DataOrNull()
{
    return Begin();
}

namespace Renderer
{
bool __cdecl FBParseDump(FrameBufferFilter *filter, FrameBufferEffect *effect);

}

// The executable labels this raw array accessor std::vector<?>::begin.

namespace Renderer
{
bool __cdecl FBParseAssignment(wchar_t *name, FrameBufferFilter *filter, FrameBufferEffect *effect);

bool __cdecl FBParseCopy(FrameBufferFilter *filter, FrameBufferEffect *effect);

bool __cdecl FBParseBind(FrameBufferFilter *filter, FrameBufferEffect *effect);

bool __cdecl FBParseFilterLine(FrameBufferEffect *effect, FrameBufferFilter *filter, wchar_t *line);

} // namespace Renderer

typedef WStringMap<Renderer::FrameBufferResource *> RMap;

// FUNCTION: 0x005C92B0
void EC::ChunkManager::RemovePendingRoom(void *room)
{
    mutex4B0.Lock(-1);
    field4D0.RemoveValue(static_cast<IRoomLayout *>(room)->roomId);
    mutex4B0.Unlock();
}

// FUNCTION: 0x005C9690
void EC::ChunkManager::Initialize(Graphics::ISceneInstance *scene)
{
    EclipseGame *game = EclipseGame::Get();
    unsigned char enabled = game->f258;
    f561 = enabled;
    this->scene = scene;
    s_instance = this;
    viewers.ReserveIfAboveSize(3);
    field4F8.ReserveIfAboveSize(2);
    Math::Vector4f zero(0.0f, 0.0f, 0.0f);
    _mm_store_ps(&field520.x, _mm_load_ps(&zero.x));
    listener4E4 = 0;
    reinterpret_cast<GameModeLoadingState *>(this->scene)->SetGameLoadStep(reinterpret_cast<int>(this));
    int type = layoutType;
    if (type == 1)
    {
        SpeedTree::SetAllocator();
        f534 = new GraphicsStructures::SpeedTreeLibrary();
        LoadExteriorChunks();
    }
    else
    {
        LoadInteriorRooms();
    }
    this->scene->umbraScene->cutoffEnabled = b74;
    flag510 = true;
}

template __declspec(noinline) bool std::vector<EC::ChunkViewer *>::empty() const;

// FUNCTION: 0x005C97F0
void EC::ChunkManager::SetViewer(ChunkViewer *viewer)
{
    if (!f581 && g_clientExoApp->GetGameMode() == 0 && !viewers.empty())
    {
        Math::Vector4f next;
        Math::Vector4f previous;
        next.x = viewer->position.x;
        next.y = viewer->position.y;
        next.z = viewer->position.z;
        const Math::Vector4f *oldPosition = &(*static_cast<ChunkViewer **>(viewers.At(0)))->position;
        previous.x = oldPosition->x;
        previous.y = oldPosition->y;
        previous.z = oldPosition->z;
        float distanceSquared = Math::Vector4f::DistanceSquared(&next, &previous);
        if (s_viewerJumpDistanceSquared < distanceSquared)
        {
            f583 = false;
            f581 = true;
            g_chunkTeleportLoading = 1;
            f584 = false;
            f582 = g_clientExoApp->pausedFlag.Get();
            g_clientExoApp->SetPaused(true, false);
        }
    }
    viewers.Clear(false);
    viewers.push_back(viewer);
}

static __forceinline EC::ChunkViewer **FirstViewer(ECBase::ECDynArray<EC::ChunkViewer *> &viewers)
{
    if (viewers.size() != 0)
    {
        return &viewers.front();
    }
    return 0;
}

// FUNCTION: 0x005C9900
void EC::ChunkManager::UpdateRoomStates()
{
    unsigned int count = viewers.size();
    EC::ChunkViewer **viewerData = FirstViewer(viewers);
    field4F8.Clear(false);
    for (unsigned int i = 0; i < count; ++i)
    {
        EC::ChunkViewer *viewer = viewerData[i];
        if (viewer->active)
        {
            field4F8.push_back(viewer);
            viewer->Update(this);
        }
    }

    count = field4F8.size();
    unsigned int roomCount = rooms.Size();
    unsigned int j = 0;
    IRoomLayout **roomData = rooms.GetData();
    EC::ChunkViewer **activeData = FirstViewer(field4F8);
    for (; j < roomCount; ++j)
    {
        IRoomLayout *room = roomData[j];
        if (room != 0 && room->loadState != 3)
        {
            UpdateRoomState(room, activeData, count);
        }
    }
}

static __forceinline void AppendPendingRoom(ECBase::ECDynArray<unsigned int> &pendingRooms, unsigned int roomId)
{
    if (pendingRooms.IndexOf(roomId) == -1)
    {
        pendingRooms.push_back(roomId);
    }
}

// FUNCTION: 0x005C9A50
void EC::ChunkManager::AddPendingRoom(void *room)
{
    mutex4B0.Lock(-1);
    AppendPendingRoom(field4D0, static_cast<IRoomLayout *>(room)->roomId);
    mutex4B0.Unlock();
}

// FUNCTION: 0x005C9AA0
EC::RoomBoundsMap::RoomBoundsMap(RoomBounds value)
{
    defaultValue = value;
}

// FUNCTION: 0x005C9B80 EC::RoomBoundsMap::~RoomBoundsMap
EC::RoomBoundsMap::~RoomBoundsMap()
{
}

// From src/World/0x005C9C10_IAreaLayout_IAreaLayout.cpp
// FUNCTION: 0x005C9C10
IAreaLayout::IAreaLayout()
    : v50(0, 0, 0), v60(0, 0, 0), b74(1), i78(0), layoutType(0), arr80(0), i84(0), v90(0, 0, 0, 1), ia0(0), ia4(0),
      fa8(0), fac(0), fb0(0), sunlightColor(Math::PointUA4f::GetOrigin()),
      sunlightCharacterColor(Math::PointUA4f::GetOrigin()), sunlightDirection(0, 0, 1), bf0(0), v100(1, 1, 1),
      v110(500, 0.1f, 0), liveAtmosphere(0), areaAtmosphere(0), rooms(0), roomBounds(EC::RoomBounds()), p4a0(0), p4a4(0)
{
}

// From src/World/0x005C9EB0_IAreaLayout_GetRoomCount.cpp
// FUNCTION: 0x005C9EB0
int IAreaLayout::GetRoomCount()
{
    return rooms.count;
}

// From src/World/0x005C9EC0_IAreaLayout_IAreaLayout.cpp
// FUNCTION: 0x005C9EC0
IAreaLayout::~IAreaLayout()
{
    Clear();
}

// From src/World/0x005C9FD0_EC_ChunkManager_ChunkManager.cpp
// FUNCTION: 0x005C9FD0
EC::ChunkManager::ChunkManager()
    : mutex4B0(true, 0), field4D0(0), scene(0), listener4E4(0), viewers(0), field4F8(0), f508(0), f50C(0),
      flag510(false), field520(0, 0, 0), layoutChunk(0), f534(0), scene538(0), speedTreeWind(0), f540(0),
      streamPoint(0, 0, 0), useViewers(true), f561(false), lodPosition(0, 0, 0), f580(false), f581(false), f582(0),
      f583(false), f584(false)
{
}

// FUNCTION: 0x005CA100
void *EC::ChunkManager::GetLayoutChunk()
{
    return layoutChunk;
}

// From src/World/0x005CA110_EC_ChunkManager_ChunkManager.cpp
// FUNCTION: 0x005CA110
EC::ChunkManager::~ChunkManager()
{
    bool loaded = flag510;
    if (loaded)
    {
        Unload();
    }
}

extern "C" unsigned long __stdcall GetTickCount();

extern LodManager g_lodManager;

namespace AreaLayout
{
namespace Update
{
bool s_treeUpdateEnabled = true;

}

} // namespace AreaLayout

static __forceinline EC::ITimer *GetGameTimer(EclipseGame *game)
{
    return game->timerB4;
}

template <> inline __declspec(noinline) EC::ChunkViewer **ECBase::ECDynArray<EC::ChunkViewer *>::Begin()
{
    if (!this->empty())
        return &this->front();
    return 0;
}

// FUNCTION: 0x005CA1B0
void EC::ChunkManager::Update()
{
    s_instance = this;
    const unsigned int now = GetTickCount();
    const unsigned int elapsedMs = now - f540;
    const float dt = (elapsedMs * 0.001f) > 0.1f ? 0.1f : (elapsedMs * 0.001f);
    f540 = now;
    if (!flag510 || !AreaLayout::Update::s_treeUpdateEnabled)
        return;

    if (f534)
    {
        f534->UpdateModels();
        if (!g_clientExoApp->pausedFlag.Get())
        {
            if (EclipseGame::Get())
            {
                f534->UpdateWinds(GetGameTimer(EclipseGame::Get())->GetDeltaSeconds());
            }
            else
            {
                f534->UpdateWinds(dt);
            }
        }
    }

    if (!f580)
    {
        const Math::Vector4f *point = &streamPoint;
        Math::Vector4f previousPosition(point->x, point->y, point->z);
        if (useViewers)
        {
            ChunkViewer **list = viewers.Begin();
            unsigned int count = viewers.InlineSize();
            for (unsigned int i = 0; i < count; ++i)
            {
                if (list[i]->active)
                {
                    streamPoint.v = list[i]->position.v;
                    break;
                }
            }
        }
        else
        {
            Graphics::ICamera *camera = static_cast<Graphics::ICamera *>(scene->GetCamera());
            if (camera)
                camera->GetPosition(&streamPoint.x);
        }
        if (!f581 && !g_clientExoApp->GetGameMode() &&
            Math::Vector4f::DistanceSquared(&previousPosition, &streamPoint) > s_viewerJumpDistanceSquared)
        {
            f583 = false;
            f581 = true;
            g_chunkTeleportLoading = 1;
            f584 = false;
            f582 = g_clientExoApp->pausedFlag.Get();
            g_clientExoApp->SetPaused(true, false);
        }
    }

    IRoomLayout **roomList = rooms.GetData();
    unsigned int count = rooms.Size();
    if (!count)
        return;

    for (unsigned int i = 0; i < count; ++i)
    {
        IRoomLayout *room = roomList[i];
        if (room)
            room->Update(dt, this);
    }

    if (f508)
    {
        int state;
        for (unsigned int i = 0; i < count; ++i)
        {
            IRoomLayout *room = roomList[i];
            if (room && room->loadState != 3)
            {
                f508->Decide(reinterpret_cast<Layout *>(this), 0, reinterpret_cast<Chunk *>(room), &state);
                room->SetState(state, this, 0);
            }
        }
    }
    else if (f50C)
    {
        int state = 0;
        for (unsigned int i = 0; i < count; ++i)
        {
            IRoomLayout *room = roomList[i];
            if (room && room->loadState != 3)
            {
                f50C->Update(this);
                f50C->DecideRoomState(this, room, &state);
                if (state)
                    room->SetState(state, this, 0);
            }
        }
    }
    else
    {
        UpdateRoomStates();
    }

    if (f581)
    {
        if (!f584)
        {
            g_lodManager.Update(1000.0f);
            f584 = true;
        }
        const unsigned char lodPending = static_cast<unsigned char>(g_lodManager.updatePending);
        const int pending = lodPending > CountPendingRooms() ? static_cast<unsigned char>(g_lodManager.updatePending)
                                                             : CountPendingRooms();
        if (!f583 && pending > 0)
        {
            g_clientExoApp->guiSystem->ShowScene(0x21);
            f583 = true;
        }
        if (!pending)
        {
            f581 = false;
            g_chunkTeleportLoading = 0;
            if (f583)
            {
                g_clientExoApp->guiSystem->CloseScene(0x21);
                f583 = false;
            }
            if (!f582)
                g_clientExoApp->SetPaused(false, false);
        }
    }
}

// FUNCTION: 0x005CA590
void EC::ChunkManager::LoadStatic(const Math::Vector4f &viewPoint)
{
    if (flag510 == 1)
    {
        LoadSkydome();
        LoadWind();
        if (layoutType == 1)
        {
            LoadTrees();
            LoadLayoutChunk();
            unsigned int i;
            memset(&i, 0, sizeof(i));
            while (i < rooms.count)
            {
                IRoomLayout **slot = &rooms.Data()[i];
                if (*slot != 0)
                {
                    static_cast<CExteriorChunk *>(*slot)->BuildTreeForests(this);
                }
                ++i;
            }
        }
        streamPoint.v = viewPoint.v;
        Update();
    }
}

// Reuse aligned storage across the vector and view phases.
struct __declspec(align(16)) AtmosphereReadWorkspace
{
    Math::Float4 a;
    Math::Float4 b;
    int view[4];
};

// folded in the exe with Stub::GetDword_0x84 (0x005CF910)
unsigned int EC::ChunkManager::GetTreeControllerCount()
{
    return i84;
}
