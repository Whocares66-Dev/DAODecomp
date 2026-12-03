#include "GraphicsStructures/SpeedTreeLibrary.h"
#include "CSpeedTreeRT.h"
#include <sstream>
#include <string.h>
#include "GraphicsStructures/SpeedTreeModel.h"
#include "ECBase/ECString.h"
#include <vector>
#include <math.h>
#include "Math/Matrix4x4f.h"
#include "Math/Vector3.h"
#include "GraphicsStructures/Mesh.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "Graphics/GraphicsDriver.h"
#include "D3DDriver/D3DVertexStreamDriver.h"
#include "Renderer/VertexStreamList.h"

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
namespace GraphicsStructures
{
// FUNCTION: 0x0052C400
unsigned int SpeedTreeModel::GetVertexStride(int kind)
{
    switch (kind)
    {
    case 4:
        return leafCardGeometry.vertexSize;
    case 1:
        return branchGeometry.vertexSize;
    case 2:
        return frondGeometry.vertexSize;
    case 8:
        return leafMeshGeometry.vertexSize;
    case 0x100:
        return billboardGeometry.vertexSize;
    }
    return 0;
}
} // namespace GraphicsStructures

namespace GraphicsStructures
{
// FUNCTION: 0x0052C460
unsigned int SpeedTreeModel::GetVertexCount(int kind)
{
    switch (kind)
    {
    case 1:
        return branchGeometry.vertexCount;
    case 2:
        return frondGeometry.vertexCount;
    case 4:
        return leafCardGeometry.vertexCount;
    case 8:
        return leafMeshGeometry.vertexCount;
    case 0x100:
        return billboardGeometry.vertexCount;
    }
    return 0;
}
} // namespace GraphicsStructures

// The literal converts to a temporary before the mesh is read, as the exe does.
static __forceinline void AssignMeshName(GraphicsStructures::Mesh *target, const ECBase::ECString &name)
{
    target->name = name;
}

// FUNCTION: 0x004E1D40 std::basic_stringstream<char,std::char_traits<char>,std::allocator<char>>::~basic_stringstream

// FUNCTION: 0x004E2500 std::operator<<

// FUNCTION: 0x004E2710 std::basic_stringstream<char,std::char_traits<char>,std::allocator<char>>::basic_stringstream
