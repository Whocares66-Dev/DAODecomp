// The original translation unit of the object 0x005CBC90..0x005CBCF0 (tools/tu_map.py), functions in exe order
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

float __cdecl FastSqrtNoRefine(float x);

} // namespace Math

// From src/Core/0x005CBC90_Math_SineEase.cpp
// FUNCTION: 0x005CBC90
float Math::SineEase::operator()(const float &from, const float &to, float t)
{
    float x = (float)(t * 3.1415927410125732 - 1.5707963705062866);
    float s = (float)sin(x);
    float h = (float)((s + 1.0) * 0.5);
    return (to - from) * h + from;
}
