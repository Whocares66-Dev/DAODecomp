// The original translation unit of the object 0x0052CFD0..0x0052D120 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

// Keep this expression at x87 precision until the result is passed to SetLod.
#define SPEEDTREE_LOD_MAX(value, low) ((value) > (low) ? (value) : (low))
#define SPEEDTREE_LOD_MIN(value, high) ((value) < (high) ? (value) : (high))
#include "Angle.h"
#include <xmmintrin.h>
#include <math.h>
#include "dao_vc8_intrin.h"
#include "SpeedTree.h"
#include "Graphics/Batch.h"
#include "Graphics/MaterialObjectInstance.h"
#include "Renderer/ObjectNodeLightReference.h"
#include "GraphicsStructures/SpeedTreeModel.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "GraphicsStructures/SpeedTreeForest.h"
#include "GraphicsStructures/SpeedTreeInstance.h"
#include "GraphicsStructures/VertexElement.h"
#include "D3DDriver/D3DVertexStreamDriver.h"
#include "D3DDriver/D3DIndexStreamDriver.h"
#include "GraphicsStructures/ObjectNodeLightProbe.h"
#include "Graphics/ISceneInstance.h"
#include "Graphics/GraphicsDriver.h"
#include "Eclipse/IGraphicsInternal.h"
#include "Renderer/LightManagerDefault.h"
#include "Renderer/LightSlot.h"
#include "Math/Matrix4x4f.h"
#include "GraphicsStructures/SpeedTreeLibrary.h"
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

extern float g_cutoffFade;

extern ECBase::ECDynArray<GraphicsStructures::SpeedTreeInstance *> g_fadedTreeInstances;

extern Math::Vector4f g_speedTreeCameraPosition;

extern Renderer::ICameraInternal *g_speedTreeCamera;

extern unsigned char g_captureMovie;

extern bool g_inUmbraDepthPass;

extern unsigned char g_depthPassColorWrite;

extern bool g_shadowPartitionActive;

namespace Math
{
int __cdecl IsWithinTolerance(float a, float b, float tol);

}

#include "GraphicsStructures/SpeedTreeWorld/WindProxy.h"
#include "Math/Vector3.h"
#include "GraphicsStructures/SpeedTreeModel/LodMeshArray.h"

namespace GraphicsStructures
{
// FUNCTION: 0x0052CFD0
unsigned char SpeedTreeForest::GetWorldBoundingSphere(Math::Sphere *sphere)
{
    sphere->operator=(this->bounds);
    return true;
}

#undef SPEEDTREE_LOD_MIN
#undef SPEEDTREE_LOD_MAX

} // namespace GraphicsStructures

namespace SpeedTree
{
extern Math::VectorUA4f CameraAngles; // 0x00C31708

}

namespace GraphicsStructures
{
unsigned int __cdecl GetVertexStride(VertexElement *elements); // 0x0053AFF0

}

namespace Math
{
float __cdecl SineEaseLookup(float t);

float __cdecl FastSqrt(float x);

} // namespace Math

static __forceinline float Rsqrt(float x)
{
    float r;
    _mm_store_ss(&r, _mm_rsqrt_ss(_mm_load_ss(&x)));
    r = r * ((3.0 - r * r * x) * 0.5);
    return r;
}

// FUNCTION: 0x0052CFF0
float __cdecl Math::FastSqrt(float x)
{
    float zero = 0.0f;
    float result = (x <= zero) ? 0.0f : x * Rsqrt(x);
    return result;
}

namespace Math
{
float __cdecl FastSqrtNoRefine(float x);

float __stdcall Lerp(float a, float b, float t);

float __stdcall InverseLerp(float a, float b, float c);

float __cdecl Clamp(float value, float maximum, float minimum);

} // namespace Math

#define MAXM(a, b) (((a) > (b)) ? (a) : (b))
#define MINM(a, b) (((a) < (b)) ? (a) : (b))

namespace Math
{
unsigned short *__cdecl FloatsToHalfFloats(unsigned short *dest, const float *source, unsigned int count);

float SphereVolume(float radius);

float __cdecl BoxVolume(float *extents);

float __cdecl SphereVolume(float radius);

float __cdecl CapsuleVolume(float length, float radius);

} // namespace Math

namespace GraphicsStructures
{
// FUNCTION: 0x0052D0E0
void SpeedTreeWorld::WindProxy::UpdateWind()
{
    wind = world->GetWindByFraction(&position[0], fraction);
}

} // namespace GraphicsStructures

// From
// src/Rendering/0x0052D100_GraphicsStructures_SpeedTreeModel_LodMeshArray_GetAt.cpp
// FUNCTION: 0x0052D100
void *GraphicsStructures::SpeedTreeModel::LodMeshArray::GetAt(unsigned int index)
{
    if (index >= count)
    {
        return &s_default;
    }
    return (void *)((char *)data + index * 4);
}

void *GraphicsStructures::SpeedTreeModel::LodMeshArray::s_default;
