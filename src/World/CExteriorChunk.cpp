// The original translation unit of the object 0x005CBCF0..0x005CF910 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

// Keep this expression at x87 precision until the result is passed to SetLod.
#define SPEEDTREE_LOD_MAX(value, low) ((value) > (low) ? (value) : (low))
#define SPEEDTREE_LOD_MIN(value, high) ((value) < (high) ? (value) : (high))
#include "EC/CExteriorChunk.h"
#include "Math/Vector3f.h"
#include "EC/ChunkManager.h"
#include "EC/ChunkTile.h"
#include "ECResMan/ResMan.h"
#include "Graphics/IBaseObject.h"
#include "Graphics/ISceneInstance.h"
#include "TreeInstance.h"
#include "GraphicsStructures/SpeedTreeLibrary.h"
#include "GraphicsStructures/SpeedTreeModel.h"
#include "GraphicsStructures/SpeedTreeInstance.h"
#include <stdlib.h>
#include <time.h>
#include "GraphicsStructures/SpeedTreeForest.h"
#include "Gff4/StructReader.h"
#include <hash_map>
#include "Resources.h"
#include "EC/ModelPlacement.h"
#include "Gff4/Field.h"
#include "Gff4/ImageView.h"
#include "Gff4/ListReader.h"
#include "Gff4/TemplateView.h"
#include <string.h>

template __declspec(noinline) bool std::vector<EC::ChunkTile *>::empty() const;

template __declspec(noinline) void std::vector<int>::resize(unsigned int);

namespace Multithreading
{
void Yield();

}

extern float g_cutoffFade;

extern unsigned char g_captureMovie;

// CountModelUses shares the model-count map used by CRoom::CountModelUses.
struct ExteriorModelUse
{
    ECBase::ECString name;
    unsigned int renderableNodes;
    int primitives;
};

struct ExteriorModelUseCompare : stdext::hash_compare<ExteriorModelUse>
{
    size_t operator()(const ExteriorModelUse &key) const
    {
        return const_cast<ECBase::ECString &>(key.name).LowerCaseCrc32();
    }

    bool operator()(const ExteriorModelUse &left, const ExteriorModelUse &right) const
    {
        return (*this)(left) < (*this)(right);
    }
};

typedef stdext::hash_map<ExteriorModelUse, int, ExteriorModelUseCompare> ExteriorModelCounts;

__declspec(noinline) bool EC::CExteriorChunk::EnsurePoolId(int)
{
    return true;
}

#include "Angle.h"
#include <xmmintrin.h>
#include <math.h>
#include "dao_vc8_intrin.h"
#include "SpeedTree.h"
#include "Graphics/Batch.h"
#include "Graphics/MaterialObjectInstance.h"
#include "Renderer/ObjectNodeLightReference.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "GraphicsStructures/VertexElement.h"
#include "D3DDriver/D3DVertexStreamDriver.h"
#include "D3DDriver/D3DIndexStreamDriver.h"
#include "GraphicsStructures/ObjectNodeLightProbe.h"
#include "Graphics/GraphicsDriver.h"
#include "Eclipse/IGraphicsInternal.h"
#include "Renderer/LightManagerDefault.h"
#include "Renderer/LightSlot.h"
#include "Math/Matrix4x4f.h"
#include "Graphics/MaterialObjectManager.h"
#include "Renderer/VertexStreamList.h"
#include "String/String.h"
#include "GraphicsStructures/BillboardVertex.h"
#include "Math/VectorUA4f.h"
#include "dao_x87.h"
#include "Math/SineFade.h"

// From src/Core/0x004CB490_Math_ReciprocalNR.cpp

namespace Math
{
float __cdecl ReciprocalNR(float x);

}

// The exe calls these out of line (empty 0x0086BEE0, folded across pointer
// element types).
template __declspec(noinline) bool std::vector<GraphicsStructures::SpeedTreeInstance *>::empty() const;

extern Eclipse::IGraphicsInternal *g_graphics;

extern ECBase::ECDynArray<GraphicsStructures::SpeedTreeInstance *> g_fadedTreeInstances;

extern Math::Vector4f g_speedTreeCameraPosition;

extern Renderer::ICameraInternal *g_speedTreeCamera;

extern bool g_inUmbraDepthPass;

extern unsigned char g_depthPassColorWrite;

extern bool g_shadowPartitionActive;

namespace Math
{
int __cdecl IsWithinTolerance(float a, float b, float tol);

}

// FUNCTION: 0x005CBC20
float EC::TileFade::Begin()
{
    static const float s_fadeSeconds = 0.1f;
    float result = s_fadeSeconds;
    if (!active)
    {
        active = true;
        ++s_activeCount;
        if (s_activeCount > 5)
        {
            result = 0.0001f;
        }
    }
    return result;
}

// FUNCTION: 0x005CBC60
void EC::TileFade::End()
{
    if (active)
    {
        active = false;
        --s_activeCount;
    }
}

// FUNCTION: 0x005CBC70
void EC::CExteriorChunk::AddDetailRef(int detail)
{
    if (detail != 1)
    {
        detailRefs[detail]++;
    }
}

// FUNCTION: 0x005CBDE0
void EC::CExteriorChunk::BuildTreeForests(ChunkManager *mgr)
{
    if ((treeForestFlags & 1) == 0)
    {
        GraphicsStructures::SpeedTreeLibrary *tree = mgr->f534;
        if (tree != 0)
        {
            if (collisionTreeForest == 0)
            {
                collisionTreeForest = new GraphicsStructures::SpeedTreeForest(detailNames[0], false);
            }
            if (plainTreeForest == 0)
            {
                plainTreeForest = new GraphicsStructures::SpeedTreeForest(detailNames[0], true);
            }
            unsigned count = treeInstances.count;
            TreeInstance *records = treeInstances.GetData();
            Math::Vector4f position;
            position.x = 0.0f;
            position.y = 0.0f;
            position.z = 0.0f;
            Quaternion orient(0.0f, 0.0f, 0.0f, 1.0f);
            srand((unsigned)time(0));
            if (count > 0)
            {
                for (unsigned i = 0; i < count; ++i)
                {
                    TreeInstance *rec = &records[i];
                    GraphicsStructures::SpeedTreeModel *modelPtr = tree->GetModel(rec->id);
                    if (modelPtr != 0)
                    {
                        GraphicsStructures::SpeedTreeInstance *inst =
                            static_cast<GraphicsStructures::SpeedTreeInstance *>(modelPtr->CreateInstance());
                        Math::Vector4f rotated;
                        const Quaternion &rotation = reinterpret_cast<const Quaternion &>(rotationX);
                        Vector3 *rv = Quaternion::RotateVector(reinterpret_cast<Vector3 *>(&rotated), &rotation,
                                                               reinterpret_cast<const Vector3 *>(&rec->position));
                        position.v = _mm_add_ps(_mm_load_ps(&positionX), _mm_load_ps(&rv->x));
                        Quaternion product;
                        orient = *Quaternion::Multiply(&product, reinterpret_cast<const Quaternion &>(rec->orientation),
                                                       rotation);
                        inst->SetPosition(&position);
                        inst->SetOrientation(&orient);
                        inst->SetScale(rec->scale);
                        inst->windMatrixOffset = static_cast<float>(rand() % 100);
                        inst->SetTint(&rec->tintRed);
                        inst->SetDrawDistance(static_cast<signed char>(rec->drawDistance));
                        if (roomId != -3)
                        {
                            void *scene = mgr->scene->GetPhysicsScene(0);
                            inst->AttachToPhysicsScene(scene);
                        }
                        int ncol = modelPtr->GetNumCollisionObjects();
                        if (ncol > 0)
                            collisionTreeForest->AddInstance(inst);
                        else
                            plainTreeForest->AddInstance(inst);
                    }
                }
            }
            bool billboard = !g_captureMovie && roomId == -3;
            collisionTreeForest->BuildBillboards(billboard);
            plainTreeForest->BuildBillboards(billboard);
            if (count)
            {
                treeForestFlags |= 1;
                mgr->scene->umbraScene->AddNode(collisionTreeForest);
                mgr->scene->umbraScene->AddNode(plainTreeForest);
            }
        }
    }
}

// FUNCTION: 0x005CC0D0
bool EC::CExteriorChunk::LoadDetailRim(int detail, bool blocking)
{
    ECBase::ECString &name = detailNames[detail];
    ECBase::ECString rim = name + L".rim";
    ECResMan::ResMan *manager = ECResMan::Manager();
    ECBase::ECString gpu = rim;
    ECResMan::GpuRimName(&gpu);
    bool gpuRegistered = manager->IsRimRegistered(&gpu);
    if (!manager->IsRimRegistered(&rim))
    {
        if (gpu.size() && gpuRegistered)
        {
            unsigned int length = detailNames[detail].size();
            if (length < 4 || name.Right(4) != L".gpu")
                name.append(L".gpu");
            rim = name + L".rim";
        }
        else
        {
            return true;
        }
    }

    int state = manager->GetRimLoadState(&rim);
    int gpuState = 2;
    if (gpuRegistered)
        gpuState = manager->GetRimLoadState(&gpu);
    if (detail == 1)
        return true;

    if (blocking == true)
    {
        switch (state)
        {
        case 2:
            if (gpuRegistered)
                while (gpuState == 1 || gpuState == 0)
                    gpuState = manager->GetRimLoadState(&gpu);
            return gpuState == 2;
        case 1:
            do
            {
                state = manager->GetRimLoadState(&rim);
            } while (state == 1);
            if (gpuRegistered)
                while (gpuState == 1 || gpuState == 0)
                    gpuState = manager->GetRimLoadState(&gpu);
            return state == 2 && gpuState == 2;
        case 3:
            do
            {
                state = manager->GetRimLoadState(&rim);
                Multithreading::Yield();
            } while (state == 3);
            if (gpuRegistered)
                while (gpuState == 3)
                {
                    gpuState = manager->GetRimLoadState(&gpu);
                    Multithreading::Yield();
                }
            // Fall through to request the RIM with its assigned pools.
        default:
            if (poolIds[detail] != -1 || EnsurePoolId(detail))
            {
                manager->LoadRim(&rim, false, 0, 0, -1, poolIds[detail], poolIds[detail + 2]);
                return true;
            }
            return false;
        }
    }
    switch (state)
    {
    case 2:
        return gpuState != 1 && gpuState != 0;
    case 0:
        if (poolIds[detail] != -1 || EnsurePoolId(detail))
            manager->LoadRim(&rim, true, 0, 0, -1, poolIds[detail], poolIds[detail + 2]);
        return false;
    // Separate case bodies preserve VC8's jump table.
    case 1:
        return false;
    case 3:
        return false;
    default:
        return false;
    }
}

namespace Math
{
float __cdecl FastSqrtNoRefine(float x);

float __stdcall Lerp(float a, float b, float t);

} // namespace Math

// FUNCTION: 0x005CC4D0
void Math::SineFade::Advance(float dt)
{
    float zero = 0.0f;
    float one = 1.0f;
    if (duration > zero && elapsed < duration)
    {
        elapsed += dt;
        if (duration < elapsed)
        {
            elapsed = duration;
        }
        fraction = elapsed / duration;
        if (fraction >= one)
        {
            fraction = one;
            active = false;
        }
        current = ease(from, to, fraction);
    }
}

// FUNCTION: 0x005CC640
void EC::CExteriorChunk::ReleaseDetailRef(int level)
{
    if (level != 1)
    {
        detailRefs[level]--;
        if (detailRefs[level] <= 0)
        {
            detailRefs[level] = 0;
            ECResMan::Manager()->ReleaseRim(detailNames[level] + L".rim");
            QueueFreeLevelMemory(level);
        }
    }
}

// FUNCTION: 0x005CCEE0
int EC::CExteriorChunk::GetState()
{
    for (unsigned int i = 0; i < chunks.InlineSize(); ++i)
    {
        if (chunks[i]->currentDetail == 0)
        {
            return 7;
        }
    }
    return 6;
}

// FUNCTION: 0x005CD2D0
bool EC::CExteriorChunk::IsLoadPending()
{
    ChunkTile **begin;
    ChunkTile **end;
    chunks.GetRange(&begin, &end);
    ChunkTile **it = begin;
    while (it != end)
    {
        if ((*it)->task != 0)
            return true;
        ++it;
    }
    return false;
}

// FUNCTION: 0x005CD970
void EC::CExteriorChunk::ReadRmlHeader(Gff4::StructReader *reader, ChunkManager *parent)
{
    int scratch[7];
    Math::Vector4f pos;
    Math::Vector4f defA;
    defA.x = 0.0f;
    defA.y = 0.0f;
    defA.z = 0.0f;
    Math::Vector4f tmp;
    reader->ReadFloatVector3(&pos, reader->GetTemplateView(&tmp)->FindFieldById(4), &defA.x);
    *reinterpret_cast<__m128 *>(&positionX) = pos.v;
    tmp.x = 0.0f;
    tmp.y = 0.0f;
    tmp.z = 0.0f;
    tmp.w = 1.0f;
    Math::Vector4f *q = static_cast<Math::Vector4f *>(reader->ReadFloatVector4ById(&pos, 5, &tmp));
    rotationX = q->x;
    rotationY = q->y;
    rotationZ = q->z;
    rotationW = q->w;
    if (parent != 0)
    {
        parent->GetRoomBoundsMin(&pos, roomId);
        parent->GetRoomBoundsMax(&defA, roomId);
        SetBounds(&pos, &defA);
        tmp.v = _mm_add_ps(_mm_load_ps(&pos.x), defA.v);
        Math::Vector4f *d = static_cast<Math::Vector4f *>(Vector3::DivideScalar(&scratch[3], &tmp, 2.0f));
        *reinterpret_cast<__m128 *>(&layoutBoundsCenter) = d->v;
    }
    unsigned char def = 1;
    void *fld0 = reader->GetTemplateView(&scratch[3])->FindFieldById(0xbef);
    unsigned char flag = reader->ReadByte(fld0, &def);
    dynShadowEnabled = (signed char)flag > 0;
    void *f = reader->GetTemplateView(&scratch[3])->FindFieldById(0xc23);
    if (f != 0)
    {
        const Math::Vector4f *unitZW = Math::Vector4f::UnitZW();
        defA.x = -unitZW->x;
        defA.y = -unitZW->y;
        defA.z = -unitZW->z;
        defA.w = unitZW->w;
        reader->ReadFloatVector4(&tmp, reader->GetTemplateView(&scratch[3])->FindFieldById(0xc23), &defA);
        dynShadowDirection = tmp;
    }
    else
    {
        reader->GetTemplateView(&scratch[3])->FindFieldById(0xbee);
        const Vector3 *unitZ = (Vector3 *)&Vector3f::UnitZ();
        defA.x = -unitZ->x;
        defA.y = -unitZ->y;
        defA.z = -unitZ->z;
        reader->ReadFloatVector3(&pos, reader->GetTemplateView(&scratch[3])->FindFieldById(0xbee), &defA.x);
        tmp.x = pos.x;
        tmp.y = pos.y;
        tmp.z = pos.z;
        tmp.w = 0.0f;
        dynShadowDirection = tmp;
    }
    ReadTreeInstances(reader);
    lightVisList.resize(0);
    scratch[2] = -1;
    lightVisList.push_back(scratch[2]);
}

// FUNCTION: 0x005CE1E0
EC::CExteriorChunk::~CExteriorChunk()
{
    for (unsigned int i = 0; i < chunks.InlineSize(); ++i)
    {
        delete *chunks.GetOrDefault(i);
    }
    chunks.Clear(false);
    QueueFreeLevelMemory(0);
}

// FUNCTION: 0x005CE370
int EC::CExteriorChunk::GetIndex()
{
    return cellIndex;
}

// FUNCTION: 0x005CE380
bool EC::CExteriorChunk::IsLoaded()
{
    return loadState == 1 ? true : false;
}

// FUNCTION: 0x005CE390
int *EC::CExteriorChunk::GetModelPlacements()
{
    return reinterpret_cast<int *>(&placements);
}

// FUNCTION: 0x005CE3C0
int EC::CExteriorChunk::GetModelPlacementCount()
{
    return placements.count;
}

// FUNCTION: 0x005CE410
void EC::CExteriorChunk::Update(float dt, void *layout)
{
    if (collisionTreeForest != 0 && g_cutoffFade != cutoffFade)
    {
        cutoffFade = g_cutoffFade;
        collisionTreeForest->stamp = -1;
    }
    ECBase::ECDynArray<GraphicsStructures::Object *> *objects = &sceneObjects;
    objects->Clear(false);
    Math::Vector4f position;
    position.v = static_cast<ChunkManager *>(layout)->streamPoint.v;
    ChunkTile **begin;
    ChunkTile **end;
    chunks.GetRange(&begin, &end);
    ChunkTile **tile = begin;
    if (tile < end)
    {
        do
        {
            (*tile)->Update(dt, &position, layout);
            (*tile)->CollectModels(objects);
            ++tile;
        } while (tile < end);
    }
}

// FUNCTION: 0x005CE4C0
void EC::CExteriorChunk::Unload(void *layout, int flag)
{
    ChunkManager *area = static_cast<ChunkManager *>(layout);
    if (static_cast<unsigned char>(flag))
    {
        for (unsigned i = 0; i < chunks.size(); ++i)
        {
            chunks[i]->DropToCoarseDetail(area);
        }
        goto done;
    }
    {
        for (unsigned i = 0; i < chunks.size(); ++i)
        {
            chunks[i]->currentDetail = -1;
            chunks[i]->RemoveOtherDetailModels(area);
            delete chunks[i];
        }
    }
    chunks.Clear(false);
    loadState = 2;
    if (roomId == -3)
    {
        for (unsigned i = 0; i < sceneObjects.size(); ++i)
        {
            area->scene->RemoveObject(sceneObjects[i], false);
            delete sceneObjects[i];
        }
        sceneObjects.Clear(false);
        if (roomId != -3)
            goto rim;
    }
    else
    {
    rim:
        for (int k = 0; k < 2; k++)
        {
            ECResMan::Manager()->ReleaseRim(detailNames[k] + L".rim");
        }
    }
    if (collisionTreeForest != 0)
    {
        Renderer::EclipseUmbraScene *sc = area->scene->umbraScene;
        sc->RemoveNode(collisionTreeForest);
        area->scene->umbraScene->RemoveNode(plainTreeForest);
        collisionTreeForest->DeleteAllInstances();
        if (collisionTreeForest != 0)
        {
            delete collisionTreeForest;
        }
        collisionTreeForest = 0;
    }
    if (plainTreeForest != 0)
    {
        plainTreeForest->DeleteAllInstances();
        if (plainTreeForest != 0)
        {
            delete plainTreeForest;
        }
        plainTreeForest = 0;
    }
done:
    sceneObjects.Clear(false);
}

extern const unsigned int DAT_00AF046C;

static __forceinline int ReadScatterOffset(unsigned int offset, char *data)
{
    int value;
    memcpy(&value, data + offset, sizeof(value));
    return value;
}

// LoadTileLevel uses the same based-pointer read for the model list offset.
static __forceinline int ReadModelOffset(unsigned int offset, char *data)
{
    void *base = reinterpret_cast<void *>(offset);
    int __based(base) *value = (int __based(base) *)(unsigned int)data;
    return *value;
}

static __forceinline void ReadList(Gff4::ListReader &list, Gff4::StructReader &root, unsigned int id,
                                   int (*readOffset)(unsigned int, char *))
{
    Gff4::Field *field = root.GetTemplateView().FindFieldById(id);
    int offset;
    if (field == 0 || (offset = readOffset(field->offset, root.dataPtr)) == -1)
    {
        list.listAddress = 0;
        list.imageAddress = 0;
        list.imageSize = 0;
        list.elementType = ~0u;
    }
    else
    {
        unsigned int type = field->typeWord & 0xffff;
        unsigned int image = reinterpret_cast<unsigned int>(root.image);
        list.listAddress = image + root.image->dataBase + offset;
        list.imageAddress = image;
        list.imageSize = root.imageSize;
        list.elementType = type;
    }
}

// FUNCTION: 0x005CEA80
void EC::CExteriorChunk::LoadRml(ChunkManager *parent)
{
    Resources res = Resources::Find(name + L".rml", DAT_00AF046C);
    if (res.resource == 0)
    {
        return;
    }

    int size = res.Size();
    Gff4::ImageView img(res.Data(), size);
    Gff4::StructReader root;
    img.GetRootStructReader(&root);
    ReadRmlHeader(&root, parent);

    Gff4::ListReader scatter;
    ReadList(scatter, root, 0xd25, ReadScatterOffset);
    Gff4::ListReader models;
    ReadList(models, root, 0xbea, ReadModelOffset);
    unsigned int scatterCount = 0;
    if (scatter.first)
    {
        scatterCount = *scatter.first;
    }
    unsigned int modelCount = models.first ? *models.first : 0;
    unsigned int total = scatterCount + modelCount;

    unsigned i = 0;
    if (i >= total)
        return;
    unsigned scatterIndex = i - modelCount;
    do
    {
        {
            EC::ModelPlacement placement;
            if (i < modelCount)
            {
                Gff4::StructReader item = models.GetStructElement(i);
                ReadModelPlacement(&item, &placement);
            }
            else
            {
                Gff4::StructReader item = scatter.GetStructElement(scatterIndex);
                ReadScatterObject(&item, &placement);
            }

            void *created = EC::ModelPlacement::CreateObject(&placement);
            GraphicsStructures::Object *sceneObject = static_cast<GraphicsStructures::Object *>(created);
            if (created != 0)
            {
                Graphics::ISceneInstance *scene = parent->scene;
                scene->PlaceModelObject(static_cast<Graphics::IBaseObject *>(created), this, &placement);
                sceneObjects.push_back(sceneObject);
            }
        }
        // VC8 folds these two paths into a single pair of increments. Merging them in the source changes register
        // allocation.
        if (i < modelCount)
        {
            ++i;
            ++scatterIndex;
        }
        else
        {
            ++i;
            ++scatterIndex;
        }
    } while (i < total);
}

// Convert the name before VC8 evaluates the LoadTileLevel arguments.
static __forceinline bool LoadLevelWithRef(EC::CExteriorChunk *chunk, int level, const ECBase::ECString &name,
                                           EC::ChunkManager *&layout)
{
    return chunk->LoadTileLevel(level, name, layout);
}

// FUNCTION: 0x005CF4D0
bool EC::CExteriorChunk::LoadTiles(ChunkManager *layout)
{
    if (chunks.empty())
    {
        int level = 0;
        ECBase::ECString *name = &detailNames[0];
        do
        {
            if (!LoadLevelWithRef(this, level, *name + L".rml", layout))
                return false;
            ++level;
            ++name;
        } while (level < 2);
    }
    rmlLoaded = true;
    return true;
}

// FUNCTION: 0x005CF5A0
void EC::CExteriorChunk::CountModelUses(void *counts)
{
    for (unsigned int i = 0; i < chunks.size(); ++i)
    {
        ChunkTile *tile = *chunks.GetOrDefault(i);
        if (tile != 0)
        {
            ModelPlacement placement(tile->records[0]);
            if (placement.objectParams.name.empty())
            {
                placement.operator=(tile->records[1]);
                if (placement.objectParams.name.empty())
                {
                    Graphics::IBaseObject *object = static_cast<Graphics::IBaseObject *>(
                        GraphicsStructures::GraphicsStructuresManager::Get()->CreateObject(&placement.objectParams));
                    if (object != 0)
                    {
                        {
                            ExteriorModelUse key;
                            key.name = placement.objectParams.name;
                            static_cast<volatile unsigned int &>(key.renderableNodes) =
                                object->GetRenderableNodeCount();
                            static_cast<volatile int &>(key.primitives) = object->SumNodeBatchPrimitiveCounts();
                            ExteriorModelCounts &modelCounts = *static_cast<ExteriorModelCounts *>(counts);
                            int &previousCount = modelCounts[key];
                            int &count = modelCounts[key];
                            count = previousCount + 1;
                        }
                        delete object;
                    }
                }
            }
        }
    }
}

// FUNCTION: 0x005CF790
EC::CExteriorChunk::CExteriorChunk(int id, int cellIndex, const ECBase::ECString &name)
    : name(name), placements(0), chunks(0)
{
    cutoffFade = 1.0f;
    unk35C = 0;
    roomId = id;
    this->cellIndex = cellIndex;
    requestedState = 6;
    seenState = 1;
    loadState = 2;
    for (int i = 0; i < 2; ++i)
    {
        if (roomId == -3)
        {
            detailNames[i] = name;
        }
        else
        {
            if (i == 0)
            {
                detailNames[0] = name + L"_0";
            }
            else
            {
                detailNames[i] = name + L"_1";
            }
        }
        detailRefs[i] = 0;
    }
}

void EC::CExteriorChunk::Load(int, void *, bool)
{
}

void EC::CExteriorChunk::SetState(int, ChunkManager *, int)
{
}

bool EC::CExteriorChunk::CanSeeRoom(int)
{
    return true;
}

void EC::CExteriorChunk::SetSeen(int, int)
{
}

// FUNCTION: 0x00821560
bool EC::CExteriorChunk::LoadRml(const CResRef &, void *)
{
    return true;
}
