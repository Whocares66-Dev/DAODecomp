#include "EC/CExteriorChunk.h"
#include "EC/ChunkManager.h"
#include "EC/ChunkTile.h"
#include "ECResMan/ResMan.h"
#include "Graphics/IBaseObject.h"
#include "GraphicsStructures/SpeedTreeForest.h"
#include "Gff4/StructReader.h"
#include <hash_map>

template <> void ECBase::ECDynArray<EC::ChunkTile *>::GetRange(EC::ChunkTile ***, EC::ChunkTile ***);
template <> void ECBase::ECDynArray<EC::ChunkTile *>::Clear(bool);
template <> void ECBase::ECDynArray<GraphicsStructures::Object *>::Clear(bool);
template <> __declspec(nothrow) void std::vector<EC::ChunkTile *>::_Tidy();
template <> __forceinline ECBase::ECDynArray<EC::ChunkTile *>::~ECDynArray()
{
}
template <> bool std::vector<EC::ChunkTile *>::empty() const;

template <> void std::vector<int>::resize(unsigned int);
template <> void std::vector<int>::push_back(const int &);

// Inline in the original's header: ReadRmlHeader expands its guarded static
// (its out-of-line copy is 0x0053DD30).
inline const Math::Vector4f *__cdecl Math::Vector4f::UnitZW()
{
    static Math::Vector4f s_vector(0.0f, 0.0f, 1.0f, 0.0f);
    return &s_vector;
}

namespace Multithreading
{
void Yield();
}
extern float g_cutoffFade;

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
template <> int &ExteriorModelCounts::operator[](const ExteriorModelUse &);

__declspec(noinline) bool EC::CExteriorChunk::EnsurePoolId(int)
{
    return true;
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
        if (chunks[i]->unk2BC == 0)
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
    *reinterpret_cast<__m128 *>(&unk20) = pos.v;
    tmp.x = 0.0f;
    tmp.y = 0.0f;
    tmp.z = 0.0f;
    tmp.w = 1.0f;
    Math::Vector4f *q = static_cast<Math::Vector4f *>(reader->ReadFloatVector4ById(&pos, 5, &tmp));
    unk30 = q->x;
    unk34 = q->y;
    unk38 = q->z;
    unk3C = q->w;
    if (parent != 0)
    {
        parent->GetRoomBoundsMin(&pos, roomId);
        parent->GetRoomBoundsMax(&defA, roomId);
        SetBounds(&pos, &defA);
        tmp.v = _mm_add_ps(_mm_load_ps(&pos.x), defA.v);
        Math::Vector4f *d = static_cast<Math::Vector4f *>(Vector3::DivideScalar(&scratch[3], &tmp, 2.0f));
        *reinterpret_cast<__m128 *>(&unkF0) = d->v;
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
        const Vector3 *unitZ = Vector3::UnitZ();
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
    if (forest104 != 0 && g_cutoffFade != cutoffFade)
    {
        cutoffFade = g_cutoffFade;
        forest104->stamp = -1;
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
            if (placement.unkB0.name.empty())
            {
                placement.operator=(&tile->records[1]);
                if (placement.unkB0.name.empty())
                {
                    Graphics::IBaseObject *object = static_cast<Graphics::IBaseObject *>(
                        GraphicsStructures::GraphicsStructuresManager::Get()->CreateObject(&placement.unkB0));
                    if (object != 0)
                    {
                        {
                            ExteriorModelUse key;
                            key.name = placement.unkB0.name;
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
bool EC::CExteriorChunk::LoadRml(void *, void *)
{
    return true;
}
