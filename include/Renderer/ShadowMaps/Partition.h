#pragma once
// Renderer::ShadowMaps::Partition: one cascade of the shadow map set. Size
// 0x6D0 (structs.csv: `push 0x6D0` as the element size of the vector
// constructor iterator at 0x004554C0 in SetPartitions; constructor 0x00453B40,
// destructor 0x00453870). Not polymorphic (no RTTI, no vftable store in the
// constructor); 16-aligned through its Matrix4x4f and Vector4f members (0x6D0
// is a multiple of 16). Members: structs.csv rows, each with its witness there;
// the gaps keep their proven extent as pad. unk670/unk674: the constructor
// stores 0 and -1 (0x00453B40, matched).
#include "Math/Matrix4x4f.h"
#include "Math/Vector4f.h"
#include "Math/Vector3f.h"
#include "Math/Plane.h"
#include "Math/AABB.h"
#include "ECBase/ECDynArray.h"

namespace Umbra
{
class Camera;
}

namespace Renderer
{
class FBRenderTargetResource;
class FrameBufferFilter;
class FrameBufferStage;
class FBIAssignFloat32;
class ICameraInternal;

namespace ShadowMaps
{
class Partition
{
  public:
    Partition();                                               // 0x00453B40
    ~Partition();                                              // 0x00453870
    void Reset();                                              // 0x00451D00
    void SetUmbraCameraParameters(void *settings, void *desc); // 0x00451790
    bool HasCasters() const;                                   // 0x004517D0
    void SetCell(void *cell);                                  // 0x004517E0
    void Invalidate();                                         // 0x004517F0
    void BuildFrustum(ICameraInternal *camera, float *value);  // 0x00451DB0
    void BuildShadowMatrices();                                // 0x004523B0
    void AddSphere(float *center, float radius);               // 0x00452570
    unsigned char SetUpLightCamera(void *arg);                 // 0x00452F90
    void FitProjection(float *params);                         // 0x00453240
    void ComputeLightSpaceBounds();                            // 0x004534A0
    void BuildLightSpaceHull();                                // 0x00453680
    void BeginFrame(void *camera);                             // 0x00453710
    bool SetCellAndCamera(void *settings, void *cell);         // 0x00453E20

    static float s_boundsSmoothing; // 0x00BF2088

    Math::Matrix4x4f projection;                       // +0x000
    Math::Matrix4x4f projectionView;                   // +0x040
    Math::Matrix4x4f textureMatrix;                    // +0x080
    float sliceStart;                                  // +0x0C0
    float sliceEnd;                                    // +0x0C4
    char pad0C8[8];                                    // +0x0C8
    Vector3f sliceCorners[8];                          // +0x0D0
    Math::Plane endPlane;                              // +0x150 (0x20; constructor calls Plane::Plane 0x004D4250)
    Math::AABB sliceBounds;                            // +0x170 (0x140)
    Math::AABB sliceWorldBounds;                       // +0x2B0
    Math::AABB casterBounds;                           // +0x3F0
    Math::AABB previousCasterBounds;                   // +0x530
    int partitionMask;                                 // +0x670
    int partitionIndex;                                // +0x674
    bool previousBoundsValid;                          // +0x678
    char pad679[3];                                    // +0x679
    unsigned int casterCount;                          // +0x67C
    Umbra::Camera *umbraCamera;                        // +0x680
    char pad684[12];                                   // +0x684
    Math::Vector4f sliceCenter;                        // +0x690
    FBRenderTargetResource *shadowTarget;              // +0x6A0
    FrameBufferFilter *clearFilter;                    // +0x6A4
    FrameBufferStage *blurStage;                       // +0x6A8
    float depthReachFactor;                            // +0x6AC
    float depthReach;                                  // +0x6B0
    ECBase::ECDynArray<unsigned int> invisibleCasters; // +0x6B4 (ECDynArray<unsigned int>(unsigned)
                                                       // 0x0040D610)
    FBIAssignFloat32 *horizontalBlurWidth;             // +0x6C4 (Update and CreateBlurFilters)
    FBIAssignFloat32 *verticalBlurWidth;               // +0x6C8
    char pad6CC[4];                                    // +0x6CC
};
typedef char Renderer_ShadowMaps_Partition_size[sizeof(Partition) == 0x6D0 ? 1 : -1];
} // namespace ShadowMaps
} // namespace Renderer
