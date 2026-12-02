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
Renderer::ICameraInternal *g_speedTreeCamera;
extern unsigned char g_captureMovie;
extern Eclipse::IGraphicsInternal *g_graphics;
extern float g_treeLodFactor;

namespace Math
{
void __cdecl FloatsToHalfFloats(unsigned short *dest, const float *source, unsigned int count);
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

// FUNCTION: 0x0052BF80
void SpeedTree::SetAllocator()
{
    CSpeedTreeRT::SetAllocator(&g_speedTreeAllocator);
}

// FUNCTION: 0x0052BFA0
void __stdcall SpeedTree::EnsureSptExtension(ECBase::ECString &path)
{
    ECBase::ECString lower = path.ToLowerAscii();
    if (lower.Find(L".spt", 0) == -1)
        path.append(L".spt");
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

// FUNCTION: 0x0052D6D0
void SpeedTree::SetLightDirection(const float *param_1)
{
    struct __declspec(align(16)) VectorStorage
    {
        Vector3 xyz;
        float w;
    };
    VectorStorage in;
    in.xyz.x = param_1[0];
    in.xyz.y = param_1[1];
    in.xyz.z = param_1[2];
    VectorStorage out;
    Vector3 *n = Vector3::Normalized(&out.xyz, &in.xyz);
    *(__m128 *)&in = *(__m128 *)n;
    LightDirection.Set(in.xyz.x, in.xyz.y, in.xyz.z, 1.0f);
    float az = (float)atan2((double)LightDirection.y, (double)LightDirection.x);
    LightAzimuth = az * 57.29582595825195;
    float el = (float)asin((double)LightDirection.z);
    LightElevation = -el * 57.29582595825195;
}

// FUNCTION: 0x0052D780
void __cdecl SpeedTree::SetShaderMatrices(void *matrixA, void *matrixB, void *matrixC)
{
    __m128 *a = (__m128 *)matrixA;
    __m128 *b = (__m128 *)matrixB;
    __m128 *c = (__m128 *)matrixC;
    *reinterpret_cast<__m128 *>(&s_lightProbeIrradiance[0]) = a[0];
    *reinterpret_cast<__m128 *>(&s_lightProbeIrradiance[1]) = a[1];
    *reinterpret_cast<__m128 *>(&s_lightProbeIrradiance[2]) = a[2];
    *reinterpret_cast<__m128 *>(&s_lightProbeIrradiance[3]) = a[3];
    *reinterpret_cast<__m128 *>(&s_lightProbeIrradiance[4]) = b[0];
    *reinterpret_cast<__m128 *>(&s_lightProbeIrradiance[5]) = b[1];
    *reinterpret_cast<__m128 *>(&s_lightProbeIrradiance[6]) = b[2];
    *reinterpret_cast<__m128 *>(&s_lightProbeIrradiance[7]) = b[3];
    *reinterpret_cast<__m128 *>(&s_lightProbeIrradiance[8]) = c[0];
    *reinterpret_cast<__m128 *>(&s_lightProbeIrradiance[9]) = c[1];
    *reinterpret_cast<__m128 *>(&s_lightProbeIrradiance[10]) = c[2];
    *reinterpret_cast<__m128 *>(&s_lightProbeIrradiance[11]) = c[3];
}

// FUNCTION: 0x0052E8F0
void SpeedTree::SetCameraAndLodFactor(Graphics::ICamera *camera)
{
    Math::Matrix4x4f matrix;
    Math::Matrix4x4f scratch;
    if (camera->vf68() != 3)
    {
        camera->GetPosition(&g_speedTreeCameraPosition.x);
        Renderer::ICameraInternal *active = 0;
        if (camera->vf68() == 0 || camera->vf68() == 1)
        {
            active = static_cast<Renderer::ICameraInternal *>(camera);
            float *view = active->GetViewMatrix(scratch.Floats());
            matrix.row[2] = reinterpret_cast<const Math::Matrix4x4f *>(view)->row[2];
            g_speedTreeCamera = active;
        }
        else
        {
            if (camera->vf68() == 2)
            {
                active = static_cast<GraphicsStructures::SceneCamera *>(camera)->innerCamera;
                if (active == 0)
                {
                    return;
                }
                float *view = active->GetViewMatrix(scratch.Floats());
                matrix = *reinterpret_cast<const Math::Matrix4x4f *>(view);
                g_speedTreeCamera = active;
            }
        }
        if (!g_captureMovie && active != 0)
        {
            if (g_graphics->IsGameRenderingEnabled())
            {
                float lod = g_treeLodFactor;
                int mode = g_clientExoApp->GetGameMode();
                if (mode == 0 || mode == 1)
                {
                    s_lodFactorSquared = lod * lod;
                }
                else
                {
                    float normalizedFov = (float)(active->GetFieldOfView() / 1.0471967458724976);
                    double inverseFov = 1.0 / normalizedFov;
                    if (3.0 < inverseFov)
                    {
                        inverseFov = 3.0;
                    }
                    float lodMultiplier = (float)inverseFov;
                    float adjustedLod = lodMultiplier * lod;
                    s_lodFactorSquared = adjustedLod * adjustedLod;
                }
            }
            else
            {
                s_lodFactorSquared = 1.0f;
            }
        }
        if (GraphicsStructures::SpeedTreeModel::s_instanceCount > 0)
        {
            Vector3 dir;
            dir.x = matrix.row2.x;
            dir.y = matrix.row2.y;
            dir.z = matrix.row2.z;
            CSpeedTreeRT::SetCamera(&g_speedTreeCameraPosition.x, &dir.x);
        }
        SpeedTree::UpdateCameraAngles();
    }
}

// FUNCTION: 0x0052EA80
void __cdecl SpeedTree::GetShaderMatrices(ECBase::ECDynArray<Math::Float4> *dest)
{
    reinterpret_cast<Math::VectorUA4f *>(&(*dest)[0])
        ->Math::VectorUA4f::VectorUA4f(&Math::VectorUA4f(&s_lightProbeIrradiance[0]));
    reinterpret_cast<Math::VectorUA4f *>(&(*dest)[1])
        ->Math::VectorUA4f::VectorUA4f(&Math::VectorUA4f(&s_lightProbeIrradiance[1]));
    reinterpret_cast<Math::VectorUA4f *>(&(*dest)[2])
        ->Math::VectorUA4f::VectorUA4f(&Math::VectorUA4f(&s_lightProbeIrradiance[2]));
    reinterpret_cast<Math::VectorUA4f *>(&(*dest)[3])
        ->Math::VectorUA4f::VectorUA4f(&Math::VectorUA4f(&s_lightProbeIrradiance[3]));
    reinterpret_cast<Math::VectorUA4f *>(&(*dest)[4])
        ->Math::VectorUA4f::VectorUA4f(&Math::VectorUA4f(&s_lightProbeIrradiance[4]));
    reinterpret_cast<Math::VectorUA4f *>(&(*dest)[5])
        ->Math::VectorUA4f::VectorUA4f(&Math::VectorUA4f(&s_lightProbeIrradiance[5]));
    reinterpret_cast<Math::VectorUA4f *>(&(*dest)[6])
        ->Math::VectorUA4f::VectorUA4f(&Math::VectorUA4f(&s_lightProbeIrradiance[6]));
    reinterpret_cast<Math::VectorUA4f *>(&(*dest)[7])
        ->Math::VectorUA4f::VectorUA4f(&Math::VectorUA4f(&s_lightProbeIrradiance[7]));
    reinterpret_cast<Math::VectorUA4f *>(&(*dest)[8])
        ->Math::VectorUA4f::VectorUA4f(&Math::VectorUA4f(&s_lightProbeIrradiance[8]));
    reinterpret_cast<Math::VectorUA4f *>(&(*dest)[9])
        ->Math::VectorUA4f::VectorUA4f(&Math::VectorUA4f(&s_lightProbeIrradiance[9]));
    reinterpret_cast<Math::VectorUA4f *>(&(*dest)[10])
        ->Math::VectorUA4f::VectorUA4f(&Math::VectorUA4f(&s_lightProbeIrradiance[10]));
    reinterpret_cast<Math::VectorUA4f *>(&(*dest)[11])
        ->Math::VectorUA4f::VectorUA4f(&Math::VectorUA4f(&s_lightProbeIrradiance[11]));
}

// FUNCTION: 0x0052ED30
void __cdecl SpeedTree::GetInstanceLeafAngles(GraphicsStructures::SpeedTreeInstance *instance, void **outData,
                                              unsigned int *outSize)
{
    GraphicsStructures::SpeedTreeLibrary *library =
        static_cast<GraphicsStructures::SpeedTreeLibrary *>(instance->model->library);
    *outData = &library->leafAngles[instance->slotIndex][0];
    *outSize = 0x140;
}

// FUNCTION: 0x00532A10
void GraphicsStructures::SpeedTreeLibrary::UpdateModels()
{
    SpeedTreeModel **end;
    SpeedTreeModel **begin;
    models.GetRange(&begin, &end);
    for (SpeedTreeModel **model = begin; model < end; ++model)
    {
        (*model)->UpdateShaderConstants();
    }
}

template <>
void std::_Sort<GraphicsStructures::SpeedTreeInstance **, int, SpeedTree::FartherFromPoint>(
    GraphicsStructures::SpeedTreeInstance **first, GraphicsStructures::SpeedTreeInstance **last, int count,
    SpeedTree::FartherFromPoint predicate);

namespace SpeedTree
{
// FUNCTION: 0x005338B0
void __fastcall SortInstancesFarToNear(ECBase::ECDynArray<GraphicsStructures::SpeedTreeInstance *> &instances, void *,
                                       const Vector3 &point)
{
    FartherFromPoint predicate;
    predicate.x = point.x;
    predicate.y = point.y;
    predicate.z = point.z;
    GraphicsStructures::SpeedTreeInstance **last = instances.RawLast();
    if (instances.RawFirst() > last)
        _invalid_parameter_noinfo();
    GraphicsStructures::SpeedTreeInstance **first = instances.RawFirst();
    if (first > instances.RawLast())
        _invalid_parameter_noinfo();
    std::_Sort(first, last, last - first, predicate);
}
} // namespace SpeedTree

#include "SpeedTree.h"
#include "GraphicsStructures/SpeedTreeInstance.h"
#include "GraphicsStructures/SpeedTreeLibrary.h"
#include "GraphicsStructures/SpeedTreeModel.h"
#include "CSpeedWind.h"
#include "Math/Matrix4x4f.h"
#include "Math/VectorUA4f.h"

template <> ECBase::ECDynArray<Math::VectorUA4f>::ECDynArray(unsigned int count);
template <> void std::vector<Math::VectorUA4f>::resize(unsigned int count);

namespace SpeedTree
{
using Math::VectorUA4f;
// FUNCTION: 0x00534E80
void __cdecl GetInstanceWindMatrices(void *instanceData, void **outData, unsigned int *outBytes)
{
    GraphicsStructures::SpeedTreeInstance *instance =
        static_cast<GraphicsStructures::SpeedTreeInstance *>(instanceData);
    GraphicsStructures::SpeedTreeModel *model = instance->model;
    GraphicsStructures::SpeedTreeLibrary *library = model->library;
    if (instance->ownedBuffer)
    {
        static ECBase::ECDynArray<VectorUA4f> s_windMatrices(0);
        s_windMatrices.resize(28);
        int count = static_cast<CSpeedWind *>(instance->ownedBuffer)->GetNumWindMatrices();
        for (int i = 0; i < count; ++i)
        {
            Math::Matrix4x4f matrix;
            matrix = static_cast<CSpeedWind *>(instance->ownedBuffer)->GetWindMatrix(i);
            s_windMatrices[4 * i].VectorUA4f::VectorUA4f(static_cast<const void *>(&VectorUA4f(&matrix.row0)));
            s_windMatrices[4 * i + 1].VectorUA4f::VectorUA4f(static_cast<const void *>(&VectorUA4f(&matrix.row1)));
            s_windMatrices[4 * i + 2].VectorUA4f::VectorUA4f(static_cast<const void *>(&VectorUA4f(&matrix.row2)));
            s_windMatrices[4 * i + 3].VectorUA4f::VectorUA4f(static_cast<const void *>(&VectorUA4f(&matrix.row3)));
        }

        for (unsigned i = count; i < 7; ++i)
        {
            s_windMatrices[4 * i].VectorUA4f::VectorUA4f(
                static_cast<const void *>(&VectorUA4f(1.0f, 0.0f, 0.0f, 0.0f)));
            s_windMatrices[4 * i + 1].VectorUA4f::VectorUA4f(
                static_cast<const void *>(&VectorUA4f(0.0f, 1.0f, 0.0f, 0.0f)));
            s_windMatrices[4 * i + 2].VectorUA4f::VectorUA4f(
                static_cast<const void *>(&VectorUA4f(0.0f, 0.0f, 1.0f, 0.0f)));
            s_windMatrices[4 * i + 3].VectorUA4f::VectorUA4f(
                static_cast<const void *>(&VectorUA4f(0.0f, 0.0f, 0.0f, 1.0f)));
        }
        *outData = &s_windMatrices[0];
    }
    else
    {
        *outData = &library->windMatrices[instance->slotIndex][0];
    }
    *outBytes = 28 * sizeof(VectorUA4f);
}
} // namespace SpeedTree

float SpeedTree::s_lodFactorSquared = 1.0f;
float SpeedTree::LightAzimuth;
float SpeedTree::LightElevation;
