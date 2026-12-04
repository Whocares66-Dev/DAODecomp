// The original translation unit of the object 0x00451CB0..0x004557D0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "MapWithDescriptor.h"
#include "LocString.h"
#include "Renderer/ShadowMaps.h"
#include "Graphics/GraphicsDriver.h"
#include "Renderer/LightManagerDefault.h"
#include "Renderer/FBIAssignFloat32.h"
#include "Graphics/ISceneInstance.h"
#include "Math/Float4.h"
#include "Math/VectorUA4f.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "Graphics/GraphicsCapabilitiesDriver.h"
#include "Math/Matrix4x4f.h"
#include "Math/PointUA4f.h"
#include "Math/Vector3.h"
#include "Renderer/FBIBindTarget.h"
#include "Renderer/FBRenderTargetResource.h"
#include "Renderer/FrameBufferEffect.h"
#include "Renderer/FrameBufferEffects.h"
#include "Renderer/FrameBufferStage.h"
#include "Renderer/ICameraInternal.h"
#include "Renderer/IPartitionUmbraCommander.h"
#include "Renderer/ShadowMaps/Partition.h"
#include "Umbra/Camera.h"
#include <math.h>
#include <string.h>

Renderer::IPartitionUmbraCommander *g_pIPartitionUmbraCommander;

extern int g_graphicsDetailLevel;

bool g_shadowPartitionActive;

extern float g_shadowRangeOverrideSq;

extern ECBase::ECString g_emptyString;

namespace SpeedTree
{
void __cdecl SetLightDirection(const float *direction);

}

namespace Renderer
{
void BindMainRenderTarget(unsigned char flag);

void AddClearedResource(void *resource);

FrameBufferResource *CreateFrameBufferResource(const wchar_t *name, int kind);

namespace ShadowMaps
{
unsigned int s_flags;

int s_nearPartitionIndex = -1;

int s_farPartitionIndex = -1;

__declspec(align(16)) int s_currentPartitionIndex = -1;

unsigned int s_frameStamp;

int s_partitionCount;

int s_activePartitionCount;

int s_detailLevel = 2;

int s_mapSize = 512;

extern int s_mapFormat;

int s_mapFormatCopy = 9;

unsigned int s_partitionMask;

float s_cameraNear = 0.01f;

float s_cameraFar = 10000.0f;

__declspec(align(16)) float s_unusedArgument = 1.0f;

float s_farReachSquared = 900.0f;

extern float s_overrideReach;

float s_reachWhenOverridden = 15.0f;

float s_splitBlendReach = 20.0f;

Math::Vector4f s_lightDirection(0.0f, 0.0f, -1.0f, 0.0f);

Math::Matrix4x4f s_lightViewMatrix = *static_cast<const Math::Matrix4x4f *>(Math::Matrix4x4f::GetIdentity());

// The 0x90 bytes the shadow shaders read (Graphics::ProvideBufferParameter usage 0x19): the near and far partitions'
// texture matrices (the far one's last element holds the near slice's depth span) and the near partition's end plane.
struct ShaderBuffer
{
    Math::Matrix4x4f nearTextureMatrix; // +0x00
    Math::Matrix4x4f farTextureMatrix;  // +0x40
    unsigned int nearEndPlane[4];       // +0x80: the plane's x, y, z words and its distance
};

ShaderBuffer s_shaderBuffer;

ICameraInternal *s_camera;

Partition *s_partitions;

PartitionDescription *s_partitionDescriptions;

FrameBufferEffect *s_effect;

extern FBRenderTargetResource *s_temporaryTarget;

} // namespace ShadowMaps

} // namespace Renderer

#include "WideStringStream.h"

namespace Renderer
{
namespace ShadowMaps
{
// StopPartition passes the active partition in ECX. The target binding itself
// uses global state.
// FUNCTION: 0x004517C0
void __fastcall RestoreTarget(Partition *)
{
    BindMainRenderTarget(0);
}

// FUNCTION: 0x00451800
void SetEnabled(unsigned char enabled)
{
    if (enabled != 0)
    {
        s_flags = s_flags | 2;
        return;
    }
    s_flags = s_flags & 0xfffffffd;
}

// FUNCTION: 0x00451820
bool IsEnabled()
{
    unsigned char enabled = (unsigned char)((s_flags >> 1) & 1);
    return enabled;
}

// FUNCTION: 0x00451830
void *GetNearPartition()
{
    if (s_nearPartitionIndex != -1)
    {
        return s_partitions + s_nearPartitionIndex;
    }
    return 0;
}

// FUNCTION: 0x00451850
void *GetFarPartition()
{
    if (s_farPartitionIndex != -1)
    {
        return s_partitions + s_farPartitionIndex;
    }
    return 0;
}

// FUNCTION: 0x00451870
void *GetCurrentPartition()
{
    if ((s_flags & 3) != 0 && s_currentPartitionIndex != -1)
    {
        return s_partitions + s_currentPartitionIndex;
    }
    return 0;
}

// FUNCTION: 0x004518A0
unsigned int GetPartitionMask(int index)
{
    if (index != -1)
    {
        return 1u << index;
    }
    return 0xffffffff;
}

// FUNCTION: 0x004518C0
void GetFrameStamp(int *out)
{
    *out = 0;
    out[1] = s_frameStamp;
}

// FUNCTION: 0x004518E0
void BlurPartition(int index)
{
    if (g_graphicsDetailLevel >= 2 && index == 0 && (s_flags & 3) != 0)
    {
        FrameBufferStage *stage = static_cast<FrameBufferStage *>(s_partitions->blurStage);
        stage->RunOwnEvent();
    }
}

// FUNCTION: 0x00451910
void BindBackbuffer()
{
    if ((s_flags & 3) != 0)
    {
        BindMainRenderTarget(0);
    }
}

// FUNCTION: 0x00451930
void ReleaseCommander()
{
    if (g_pIPartitionUmbraCommander)
    {
        delete g_pIPartitionUmbraCommander;
        g_pIPartitionUmbraCommander = 0;
    }
}

// FUNCTION: 0x00452910
void ResetPartitions()
{
    if (s_partitions != 0)
    {
        unsigned int i = 0;
        if (i < (unsigned int)s_partitionCount)
        {
            do
            {
                s_partitions[i].Reset();
                ++i;
            } while (i < (unsigned int)s_partitionCount);
        }
    }
}

// FUNCTION: 0x00452960
void SetCamera(ICameraInternal *camera)
{
    static float s_cameraMoveThresholdSq = 25.0f;
    static float s_cameraTurnThresholdCos = 0.95f;
    static __m128 s_previousCameraPosition;
    static __m128 s_previousCameraForward;
    Math::Vector4f pos;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    s_camera = camera;
    s_camera->GetPosition(&pos.x);

    Math::Vector4f fwd;
    fwd.x = 0.0f;
    fwd.y = 0.0f;
    fwd.z = 0.0f;
    Math::Vector4f delta;
    delta.v = _mm_sub_ps(pos.v, s_previousCameraPosition);
    s_camera->GetForward(&fwd.x);

    float dist = (delta.x * delta.x + delta.y * delta.y) + delta.z * delta.z;
    const __m128 &previous = s_previousCameraForward;
    float dot = (previous.m128_f32[1] * fwd.y + previous.m128_f32[0] * fwd.x) + previous.m128_f32[2] * fwd.z;
    if (dist > s_cameraMoveThresholdSq || dot < s_cameraTurnThresholdCos)
    {
        s_partitions[0].Invalidate();
        s_partitions[1].Invalidate();
    }

    s_previousCameraPosition = pos.v;
    s_previousCameraForward = fwd.v;
    s_cameraNear = s_camera->GetNear();
    s_cameraFar = s_camera->GetFar();
}

// FUNCTION: 0x00452A90
void SetLightDirection(float *direction)
{
    static volatile float s_lightAngleLimit = 0.6f;
    Math::Vector4f out, in;
    in.x = direction[0];
    in.y = direction[1];
    in.z = direction[2];
    Math::Vector4f *n = Vector3::Normalized(&out, &in);
    float limit = s_lightAngleLimit;
    s_lightDirection.v = n->v;
    float angle = (float)acos((double)s_lightDirection.z);
    if (angle > limit)
    {
        s_lightDirection.z = -(float)cos((double)limit);
        n = Vector3::Normalized(&out, &s_lightDirection);
        s_lightDirection.v = n->v;
    }

    Math::Vector4f d;
    d.x = s_lightDirection.x;
    d.y = s_lightDirection.y;
    d.z = s_lightDirection.z;
    out.x = d.z * 0.0f - d.y * 0.0f;
    out.y = d.x * 0.0f - d.z;
    out.z = d.y - d.x * 0.0f;
    Vector3::Normalized(&in, &out);
    out.x = in.z * d.y - in.y * d.z;
    out.y = in.x * d.z - d.x * in.z;
    out.z = d.x * in.y - in.x * d.y;
    Math::Vector4f r;
    n = Vector3::Normalized(&r, &out);
    out.v = n->v;

    Math::Matrix4x4f::Row rows[4];
    rows[0].x = out.x;
    rows[0].y = out.y;
    rows[0].z = out.z;
    rows[0].w = 0.0f;
    rows[1].x = in.x;
    rows[1].y = in.y;
    rows[1].z = in.z;
    rows[1].w = 0.0f;
    rows[2].x = -d.x;
    rows[2].y = -d.y;
    rows[2].z = -d.z;
    rows[2].w = 0.0f;
    rows[3].x = 0.0f;
    rows[3].y = 0.0f;
    rows[3].z = 0.0f;
    rows[3].w = 1.0f;
    Math::Matrix4x4f temp;
    Math::Matrix4x4f &matrix = temp = &rows[0].x;
    s_lightViewMatrix.row[0] = matrix.row[0];
    s_lightViewMatrix.row[1] = matrix.row[1];
    s_lightViewMatrix.row[2] = matrix.row[2];
    s_lightViewMatrix.row[3] = matrix.row[3];
}

// FUNCTION: 0x00452CB0
void ResetMatrices()
{
    Math::Matrix4x4f temp;
    const Math::Matrix4x4f *identity = static_cast<const Math::Matrix4x4f *>(Math::Matrix4x4f::GetIdentity());
    temp.row[0] = identity->row[0];
    temp.row[1] = identity->row[1];
    temp.row[2] = identity->row[2];
    float zero = 0.0f;
    temp.m22 = zero;
    temp.row[3] = identity->row[3];
    memcpy((void *)&s_shaderBuffer.nearTextureMatrix, &temp, sizeof(temp));
    memcpy((void *)&s_shaderBuffer.farTextureMatrix, &temp, sizeof(temp));
    if (g_shadowRangeOverrideSq > zero)
    {
        s_farReachSquared = g_shadowRangeOverrideSq;
        s_reachWhenOverridden = s_overrideReach;
    }
}

// FUNCTION: 0x00452D40
void StopPartition()
{
    if ((s_flags & 3) != 0 && s_currentPartitionIndex != -1)
    {
        RestoreTarget(s_partitions + s_currentPartitionIndex);
        s_flags = s_flags & 0xfffffff7;
        Partition *nearPartition = s_partitions + s_nearPartitionIndex;
        s_currentPartitionIndex = -1;
        memcpy((void *)&s_shaderBuffer.nearTextureMatrix, &nearPartition->textureMatrix,
               sizeof(s_shaderBuffer.nearTextureMatrix));
        memcpy(&s_shaderBuffer.nearEndPlane[0], &nearPartition->endPlane.normal.x, sizeof(unsigned int));
        memcpy(&s_shaderBuffer.nearEndPlane[1], &nearPartition->endPlane.normal.y, sizeof(unsigned int));
        memcpy(&s_shaderBuffer.nearEndPlane[2], &nearPartition->endPlane.normal.z, sizeof(unsigned int));
        unsigned int distance;
        memcpy(&distance, &nearPartition->endPlane.normal.w, sizeof(distance));
        Math::Matrix4x4f *farMatrix = &s_partitions[s_farPartitionIndex].textureMatrix;
        s_shaderBuffer.nearEndPlane[3] = distance;
        memcpy((void *)&s_shaderBuffer.farTextureMatrix, farMatrix, sizeof(*farMatrix));
        s_shaderBuffer.farTextureMatrix.m33 = s_partitions[0].sliceEnd - s_partitions[1].sliceEnd;
        g_shadowPartitionActive = false;
    }
}

// FUNCTION: 0x00452E90
void ResolveCasterVisibility(void *value)
{
    if (g_pIPartitionUmbraCommander)
    {
        Partition *partition = static_cast<Partition *>(value);
        if (partition)
        {
            Umbra::Camera *camera = partition->umbraCamera;
            if (camera)
            {
                GetFrameStamp(reinterpret_cast<int *>(&g_pIPartitionUmbraCommander->partitionMask));
                g_pIPartitionUmbraCommander->partition = partition;
                g_pIPartitionUmbraCommander->partitionMask = partition->partitionMask;
                camera->resolveVisibility(g_pIPartitionUmbraCommander, 1, 0.0f);
            }
        }
    }
}

// FUNCTION: 0x00453440
void StartPartition(unsigned int index)
{
    if ((s_flags & 3) != 0 && s_currentPartitionIndex == -1)
    {
        unsigned int first = (0u < index) ? index : 0u;
        unsigned int last = (unsigned int)(s_activePartitionCount - 1);
        s_currentPartitionIndex = (int)((first < last) ? first : last);
        s_partitions[s_currentPartitionIndex].FitProjection(&s_unusedArgument);
        s_flags = s_flags | 8;
        g_shadowPartitionActive = true;
    }
}

// FUNCTION: 0x00453740
void UpdateSplits(void *camera)
{
    float blend = s_camera->GetFloat138();
    float nearEnd = s_partitionDescriptions[0].range;
    float farEnd = sqrtf(s_farReachSquared);
    if (blend > 0.4f)
    {
        float increase = (s_splitBlendReach - nearEnd) * blend;
        nearEnd = nearEnd + increase;
        farEnd = farEnd + increase;
    }
    s_partitions[0].sliceStart = s_cameraNear;
    s_partitions[0].sliceEnd = nearEnd;
    s_partitions[1].sliceStart = nearEnd;
    s_partitions[1].sliceEnd =
        ((farEnd > nearEnd ? farEnd : nearEnd) < s_cameraFar) ? (farEnd > nearEnd ? farEnd : nearEnd) : s_cameraFar;
    s_partitions[0].BeginFrame(camera);
    s_partitions[1].BeginFrame(camera);
}

float s_speedTreeLightDirY;

float s_speedTreeLightDirZ = -1.0f;

// FUNCTION: 0x00453900
void __cdecl Update(Graphics::ISceneInstance *scene, ICameraInternal *camera)
{
    static float s_speedTreeLightSwitch;
    static volatile float s_speedTreeLightDirection;
    static volatile float s_blurWidth = 0.35f;
    if (s_flags & 0x10)
    {
        SetEnabled(1);
        s_flags = s_flags & 0xffffffef;
    }
    if (camera == 0 || !(s_flags & 1))
    {
        if (s_flags & 2)
        {
            return;
        }
    }
    else if (s_flags & 2)
    {
        s_flags = s_flags | 4;
        if (s_frameStamp < 50000)
        {
            s_frameStamp = s_frameStamp + 1;
        }
        else
        {
            s_frameStamp = 0;
        }
        SetCamera(camera);
        Math::Float4 direction;
        direction.x = 0.0f;
        direction.y = 0.0f;
        direction.z = 0.0f;
        direction.w = 1.0f;
        LightManagerDefault *mgr = static_cast<LightManagerDefault *>(scene->GetManager(1));
        if (mgr == 0 || !mgr->GetShadowDirection(&direction.x))
        {
            direction.x = 0.0f;
            direction.y = 0.0f;
            direction.z = -1.0f;
            direction.w = 0.0f;
        }
        float zero = 0.0f;
        if (s_speedTreeLightSwitch > zero)
        {
            direction.x = s_speedTreeLightDirection;
            direction.y = s_speedTreeLightDirY;
            direction.z = s_speedTreeLightDirZ;
            direction.w = 0.0f;
            __declspec(align(16)) Math::VectorUA4f speedTreeDirection(-direction.x, -direction.y, -direction.z, 1.0f);
            SpeedTree::SetLightDirection(&speedTreeDirection.x);
        }
        SetLightDirection(&direction.x);
        UpdateSplits(camera);
        ResetMatrices();
        unsigned int i = 0;
        if (static_cast<unsigned int>(s_activePartitionCount) <= 0u)
        {
            return;
        }
        Partition *partition = s_partitions;
        do
        {
            FBIAssignFloat32 *vertical = partition->verticalBlurWidth;
            FBIAssignFloat32 *horizontal = static_cast<FBIAssignFloat32 *volatile &>(partition->horizontalBlurWidth);
            horizontal->value = s_blurWidth;
            ++i;
            vertical->value = s_blurWidth;
            ++partition;
        } while (i < static_cast<unsigned int>(s_activePartitionCount));
        return;
    }
    if (s_flags & 4)
    {
        ResetMatrices();
        s_flags = s_flags & 0xfffffffb;
    }
}

// FUNCTION: 0x00453AB0
void Shutdown()
{
    if (s_flags & 1)
    {
        if (s_partitions != 0)
        {
            delete[] s_partitions;
        }
        s_partitions = 0;
        if (s_effect != 0)
        {
            delete s_effect;
        }
        s_effect = 0;
        s_temporaryTarget = 0;
        delete[] s_partitionDescriptions;
        s_partitionDescriptions = 0;
        ReleaseCommander();
        s_flags = s_flags & 0xfffffffe;
        s_partitionCount = 0;
        s_activePartitionCount = 0;
    }
}

// FUNCTION: 0x00453E50
void CollectCasters(ECBase::ECDynArray<unsigned int> *out)
{
    for (unsigned int i = 0; i < 2; ++i)
    {
        unsigned int *begin;
        unsigned int *end;
        ECBase::ECDynArray<unsigned int> *casters = &s_partitions[i].invisibleCasters;
        casters->GetRange(&begin, &end);
        for (; begin < end; ++begin)
        {
            out->push_back(*begin);
        }
        casters->Clear(false);
    }
}

// FUNCTION: 0x00453F20
void UpdatePartitionCells(void *cell)
{
    static int s_freezePartitionCells;
    if (cell != 0 && s_freezePartitionCells == 0 && s_partitionCount == 2)
    {
        s_partitions[0].SetCellAndCamera(&s_unusedArgument, cell);
        s_partitions[1].SetCellAndCamera(&s_unusedArgument, cell);
    }
}

} // namespace ShadowMaps

} // namespace Renderer

// FUNCTION: 0x00454F20
WideStringStream *WideStringStream::WideIostreamClearAndWrite(const wchar_t *text)
{
    stream.clear();
    std::operator<<(stream, text);
    return this;
}

namespace Renderer
{
namespace ShadowMaps
{
static __forceinline void SetShadowWidth(FBRenderTargetResource *resource, int width)
{
    resource->width = width;
}

static __forceinline void SetShadowHeight(FBRenderTargetResource *resource, int height)
{
    resource->height = height;
}

// FUNCTION: 0x00454F60
void CreateTargets()
{
    if (s_partitions != 0)
    {
        if (s_effect != 0)
        {
            delete s_effect;
            ResetPartitions();
        }
        ECBase::ECString name;
        s_effect = FrameBufferEffect::Create(L"ShadowMap effect");
        FrameBufferStage *stage = new FrameBufferStage(L"Binding filters", 11);
        s_effect->AddStage(stage);
        for (unsigned int i = 0; i < (unsigned int)s_partitionCount; ++i)
        {
            ECBase::ECString::Format(&name, L"ShadowTexture%d", i);
            const wchar_t *textureName = name.c_str();
            FBRenderTargetResource *resource =
                static_cast<FBRenderTargetResource *>(CreateFrameBufferResource(textureName, 0));
            SetShadowWidth(resource, s_partitionDescriptions[i].mapSize);
            SetShadowHeight(resource, s_partitionDescriptions[i].mapSize);
            resource->SetFormat(s_partitionDescriptions[i].format);
            resource->SetDepthFormat(0x1c);
            if (resource->Create())
            {
                s_effect->AddResource(resource);
                s_partitions[i].clearFilter = new FrameBufferFilter(
                    const_cast<ECBase::ECString *>(&static_cast<const ECBase::ECString &>(L"Binding filter")),
                    &g_emptyString);
                s_partitions[i].shadowTarget = resource;
                FBIBindTarget *bind = new FBIBindTarget(reinterpret_cast<RenderTarget *>(resource), 0, 0);
                s_partitions[i].clearFilter->AddInstruction(bind);
                resource->SetAutoClear(&Math::PointUA4f::GetOne().x);
                resource->clearFlags = 3;
                stage->AddFilter(s_partitions[i].clearFilter);
            }
            s_partitions[i].partitionMask = GetPartitionMask(i);
            s_partitions[i].partitionIndex = i;
        }
        CreateBlurFilters();
    }
}

// FUNCTION: 0x00455420
void SetPartitions(PartitionDescription *descs, unsigned int count)
{
    if (s_partitions != 0)
    {
        delete[] s_partitions;
        delete[] s_partitionDescriptions;
    }
    s_partitions = new Partition[count];
    s_partitionCount = count;
    s_activePartitionCount = count;
    s_partitionDescriptions = new PartitionDescription[count];
    unsigned int i = 0;
    if (0 < (unsigned int)s_partitionCount)
    {
        do
        {
            s_partitionDescriptions[i] = descs[i];
            s_partitions[i].SetUmbraCameraParameters(&s_unusedArgument, &s_partitionDescriptions[i]);
            ++i;
        } while (i < (unsigned int)s_partitionCount);
    }
    CreateTargets();
}

// FUNCTION: 0x00455580
void Create()
{
    if (FrameBufferEffects::s_started != 0 && (s_flags & 1) == 0)
    {
        switch (s_detailLevel)
        {
        case 3:
            s_mapSize = 0x400;
            break;
        case 1:
        case 2:
            s_mapSize = 0x200;
            break;
        case 0:
            s_flags = s_flags | 1;
            s_partitionCount = 0;
            s_activePartitionCount = 0;
            return;
        }
        D3DDriver::D3DGraphicsDriverManager *driverManager = D3DDriver::D3DGraphicsDriverManager::Get();
        Graphics::GraphicsDriver *driver = driverManager->GetCurrentDriver();
        Graphics::GraphicsCapabilitiesDriver *caps = driver->GetCapabilities();
        int format, nearFormat;
        switch (caps->vendor)
        {
        case 1:
            format = 0x20;
            nearFormat = 0x20;
            break;
        default:
            format = 9;
            nearFormat = 9;
        }
        int mapSize = s_mapSize;
        s_mapFormat = nearFormat;
        s_mapFormatCopy = format;
        PartitionDescription descs[2] = {{10.0f, mapSize, nearFormat}, {sqrtf(s_farReachSquared), mapSize, format}};
        SetPartitions(descs, 2);
        s_nearPartitionIndex = 0;
        s_farPartitionIndex = 1;
        IPartitionUmbraCommander::EnsureInstance();
        s_flags = s_flags | 5;
        AddClearedResource(s_partitions[0].shadowTarget);
        AddClearedResource(s_partitions[1].shadowTarget);
    }
    s_partitionMask = GetPartitionMask(1) | GetPartitionMask(0);
}

// FUNCTION: 0x004556E0
void SetDetailLevel(int level)
{
    if (s_flags & 1)
    {
        int prev = s_detailLevel;
        if (level == prev)
        {
            return;
        }
        s_detailLevel = level;
        switch (level)
        {
        case 1:
        case 2:
            if (prev == 1 || prev == 2)
            {
                break;
            }
            // Fall through.
        case 0:
        case 3:
            Shutdown();
            Create();
            break;
        default:
            break;
        }
        if (s_partitionDescriptions == 0)
        {
            return;
        }
        float ranges[8];
        ranges[0] = 0.0f;
        ranges[1] = 5.0f;
        ranges[2] = 7.0f;
        ranges[3] = 10.0f;
        ranges[4] = 0.0f;
        ranges[5] = 15.0f;
        ranges[6] = 20.0f;
        ranges[7] = 30.0f;
        s_partitionDescriptions[0].range = ranges[level];
        float reach = ranges[level + 4];
        s_partitionDescriptions[1].range = reach;
        s_farReachSquared = reach * reach;
        ResetMatrices();
    }
    else
    {
        s_detailLevel = level;
    }
}

} // namespace ShadowMaps

} // namespace Renderer

// Globals the exe builds at start-up, named by address; no code of ours reads them yet.
// A line marked "unit not proven" is placed only by its tu_map object range.
MapWithDescriptor DAT_00c34ffc((LocString()));
