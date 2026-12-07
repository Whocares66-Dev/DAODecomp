// The original translation unit of the object 0x0052BE40..0x0052C070 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GamePCH.h"
#include "GUI/GUIPaperdoll.h"
#include "SpeedTree.h"
#include "CClientExoApp.h"
#include "CSpeedTreeRT.h"
#include "ECSpeedTreeAllocator.h"
#include "Eclipse/IGraphicsInternal.h"
#include "GraphicsStructures/SceneCamera.h"
#include "Renderer/ICameraInternal.h"
#include "Math/Matrix4x4f.h"
#include "Math/Matrix4x4fArray.h"
#include "Gff4/FlatFile.h"
#include "SpeedTree/FartherFromPoint.h"
#include "ECBase/ECString.h"
#include "GraphicsStructures/SpeedTreeInstance.h"
#include "GraphicsStructures/SpeedTreeLibrary.h"
#include "GraphicsStructures/SpeedTreeModel.h"
#include "Math/Float4.h"
#include "Math/PointUA4f.h"
#include "Math/Vector3.h"
#include "Math/VectorUA4f.h"
#include <algorithm>
#include <math.h>
#include <ctype.h>
#include <sstream>
#include "String/String.h"
#include <string.h>
#include <vector>
#include "GraphicsStructures/Mesh.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "Graphics/GraphicsDriver.h"
#include "D3DDriver/D3DVertexStreamDriver.h"
#include "Renderer/VertexStreamList.h"
#include "CSpeedWind.h"

namespace SpeedTree
{
float s_lodNearDistanceSq = 400.0f; // 0x00BF73F0
float s_lodFarDistanceSq = 3600.0f; // 0x00BF73F4
} // namespace SpeedTree

extern ECSpeedTreeAllocator g_speedTreeAllocator; // 0x00BF7460

extern Math::Vector4f g_speedTreeCameraPosition;

extern Renderer::ICameraInternal *g_speedTreeCamera;

extern unsigned char g_captureMovie;

extern Eclipse::IGraphicsInternal *g_graphics;

extern float g_treeLodFactor;

namespace Math
{
unsigned short *__cdecl FloatsToHalfFloats(unsigned short *dest, const float *source, unsigned int count);

}

extern ECBase::ECString g_emptyString;

typedef std::basic_stringstream<char, std::char_traits<char>, std::allocator<char> > SS;

template <> __forceinline ECBase::ECDynArray<GraphicsStructures::SpeedTreeModel *>::~ECDynArray()
{
}

template <> __forceinline ECBase::ECDynArray<Renderer::VertexStreamEntry>::~ECDynArray()
{
}

// FUNCTION: 0x0052BE40
CSpeedTreeAllocator *CSpeedTreeAllocator::DeletingDestructor(unsigned char flags)
{
    this->CSpeedTreeAllocator::~CSpeedTreeAllocator();
    if (flags & 1)
    {
        operator delete(this);
    }
    return this;
}

// FUNCTION: 0x0052BE60
void __cdecl SpeedTree::PackVec3ToHalf4(void *dst, void *src, int count)
{
    if (count > 0)
    {
        do
        {
            float v[4];
            v[0] = ((float *)src)[0];
            v[1] = ((float *)src)[1];
            v[2] = ((float *)src)[2];
            v[3] = 1.0f;
            Math::FloatsToHalfFloats((unsigned short *)dst, v, 4);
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

namespace SpeedTree
{
using Math::VectorUA4f;

}

static Math::PointUA4f s_defaultLightAmbient(0.5f, 0.5f, 0.5f, 1.0f);  // 0x00BF7430
static Math::PointUA4f s_defaultLightDiffuse(0.5f, 0.5f, 0.5f, 1.0f);  // 0x00BF7440
static Math::PointUA4f s_defaultLightSpecular(0.5f, 0.5f, 0.5f, 1.0f); // 0x00BF7450

ECSpeedTreeAllocator g_speedTreeAllocator; // 0x00BF7460

// FUNCTION: 0x00ACF630 `dynamic initializer for 's_defaultLightAmbient''
// FUNCTION: 0x00ACF640 `dynamic initializer for 's_defaultLightDiffuse''
// FUNCTION: 0x00ACF650 `dynamic initializer for 's_defaultLightSpecular''
// FUNCTION: 0x00ACF660 `dynamic initializer for 'g_speedTreeAllocator''
// FUNCTION: 0x00AD5D10 `dynamic atexit destructor for 's_defaultLightAmbient''
// FUNCTION: 0x00AD5D20 `dynamic atexit destructor for 's_defaultLightDiffuse''
// FUNCTION: 0x00AD5D30 `dynamic atexit destructor for 's_defaultLightSpecular''
// FUNCTION: 0x00AD5D40 `dynamic atexit destructor for 'g_speedTreeAllocator''
