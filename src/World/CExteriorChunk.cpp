// The original translation unit of the object 0x005CBCF0..0x005CF910 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

// Keep this expression at x87 precision until the result is passed to SetLod.
#include "PCH/WorldPCH.h"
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

namespace Math
{
float __cdecl FastSqrtNoRefine(float x);

float __stdcall Lerp(float a, float b, float t);

} // namespace Math

extern const unsigned int DAT_00AF046C;

static __forceinline int ReadScatterOffset(unsigned int offset, char *data)
{
    int value;
    memcpy(&value, data + offset, sizeof(value));
    return value;
}

// Convert the name before VC8 evaluates the LoadTileLevel arguments.
static __forceinline bool LoadLevelWithRef(EC::CExteriorChunk *chunk, int level, const ECBase::ECString &name,
                                           EC::ChunkManager *&layout)
{
    return chunk->LoadTileLevel(level, name, layout);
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
