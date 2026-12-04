// The original translation unit of the object 0x00A28440..0x00A284E0 (tools/tu_map.py), functions in exe order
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

float __stdcall Lerp(float a, float b, float t);

float __stdcall InverseLerp(float a, float b, float c);

float __cdecl Clamp(float value, float maximum, float minimum);

} // namespace Math

#define MAXM(a, b) (((a) > (b)) ? (a) : (b))
#define MINM(a, b) (((a) < (b)) ? (a) : (b))

namespace Math
{
unsigned short *__cdecl FloatsToHalfFloats(unsigned short *dest, const float *source, unsigned int count);

}

// FUNCTION: 0x00A28440
unsigned short *__cdecl Math::FloatsToHalfFloats(unsigned short *dest, const float *source, unsigned int count)
{
    unsigned int i = 0;
    if (i < count)
    {
        do
        {
            unsigned short &half = dest[i];
            half = 0;
            half |= (*reinterpret_cast<const unsigned int *>(&source[i]) >> 16) & 0x8000;

            int exponent = static_cast<int>((*reinterpret_cast<const unsigned int *>(&source[i]) >> 23) & 0xff) - 112;
            if (exponent < 0)
            {
                exponent = 0;
            }
            int exponentBits = (exponent & 0x1f) << 10;

            int mantissa = *reinterpret_cast<const unsigned int *>(&source[i]) & 0x7fffff;
            int roundBit = (mantissa >> 12) & 1;
            mantissa = (mantissa >> 13) & 0x3ff;
            if (roundBit != 0)
            {
                if (mantissa < 0x3ff)
                {
                    ++mantissa;
                }
                else if (exponentBits < 0x1f)
                {
                    mantissa = 0;
                    ++exponentBits;
                }
            }
            half |= static_cast<unsigned short>(exponentBits);
            half |= static_cast<unsigned short>(mantissa);
            ++i;
        } while (i < count);
    }
    return dest;
}
