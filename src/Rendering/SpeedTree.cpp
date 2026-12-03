// The original translation unit of the object 0x0052BE60..0x0052C070 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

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

extern ECSpeedTreeAllocator g_speedTreeAllocator;

extern Math::Vector4f g_speedTreeCameraPosition;

extern Renderer::ICameraInternal *g_speedTreeCamera;

extern unsigned char g_captureMovie;

extern Eclipse::IGraphicsInternal *g_graphics;

extern float g_treeLodFactor;

namespace Math
{
unsigned short *__cdecl FloatsToHalfFloats(unsigned short *dest, const float *source, unsigned int count);

}

#include <ctype.h>
#include <sstream>
#include "String/String.h"

static __forceinline unsigned int CrcOf(const ECBase::ECString &s)
{
    return Crc32Wide(s.c_str(), (int)s.size());
}

#include <string.h>
#include <vector>
#include "GraphicsStructures/Mesh.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "Graphics/GraphicsDriver.h"
#include "D3DDriver/D3DVertexStreamDriver.h"
#include "Renderer/VertexStreamList.h"

extern ECBase::ECString g_emptyString;

typedef std::basic_stringstream<char, std::char_traits<char>, std::allocator<char> > SS;

template <> __forceinline ECBase::ECDynArray<GraphicsStructures::SpeedTreeModel *>::~ECDynArray()
{
}

template <> __forceinline ECBase::ECDynArray<Renderer::VertexStreamEntry>::~ECDynArray()
{
}

template <class T> static __forceinline T *VectorData(std::vector<T> &values)
{
    if (!values.empty())
        return &*values.begin();
    return 0;
}

// FUNCTION: 0x0052BE60
void __cdecl SpeedTree::PackVec3ToHalf4(void *dst, void *src, int count)
{
    if (count > 0)
    {
        do
        {
            Math::Float4 v;
            v.x = ((float *)src)[0];
            v.y = ((float *)src)[1];
            v.z = ((float *)src)[2];
            v.w = 1.0f;
            Math::FloatsToHalfFloats((unsigned short *)dst, (float *)&v, 4);
            dst = (char *)dst + 8;
            src = (char *)src + 12;
        } while (--count != 0);
    }
}

// FUNCTION: 0x0052BEC0
void __cdecl String::StripPathAndExtension(ECBase::ECString *s)
{
    unsigned int dot = s->rfind(L'.');
    if ((int)dot > 0)
    {
        *s = s->CheckedSubstring(0, dot);
    }
    int slash = (int)s->rfind(L'\\') + 1;
    if (slash > 0)
    {
        *s = s->CheckedSubstring((unsigned int)slash, 0xffffffff);
    }
}

// FUNCTION: 0x0052BF80
void SpeedTree::SetAllocator()
{
    CSpeedTreeRT::SetAllocator(&g_speedTreeAllocator);
}

// FUNCTION: 0x0052BF90
bool GraphicsStructures::SpeedTreeLibrary::IsAcceptingTrees() const
{
    return acceptingTrees;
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

// Defined before their callers in this unit: BuildSharedMesh and FinishLoading
// keep the model in ecx across the calls only when these bodies are seen.

// The literal converts to a temporary before the mesh is read, as the exe does.
static __forceinline void AssignMeshName(GraphicsStructures::Mesh *target, const ECBase::ECString &name)
{
    target->name = name;
}

#include "GraphicsStructures/SpeedTreeModel.h"

// FUNCTION: 0x0052BFA0
void GraphicsStructures::SpeedTreeModel::EnsureSptExtension(ECBase::ECString *path)
{
    ECBase::ECString lower = path->ToLowerAscii();
    if (lower.Find(L".spt", 0) == -1)
        path->append(L".spt");
}

// FUNCTION: 0x0052C040
void __stdcall SpeedTree::ScaleExtent(float *colors, float scale)
{
    if (colors)
    {
        colors[3] = scale * colors[3];
        colors[4] = scale * colors[4];
        colors[5] = scale * colors[5];
    }
}

#include "CSpeedWind.h"

namespace SpeedTree
{
using Math::VectorUA4f;

}
