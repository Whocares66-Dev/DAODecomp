#include "Math/Vector4f.h"
// Candidate for 0x00530DB0
// GraphicsStructures::SpeedTreeModel::UpdateShaderConstants.
#include <windows.h>
#include <math.h>
#include "Math/VectorUA4f.h"

struct __declspec(align(16)) Vector3
{
    float x, y, z;
    static void Normalized(Vector3 *__restrict out, const Vector3 *v);
};

struct Six
{
    float a, b, c;
};

namespace ECBase
{
template <class T> struct ECDynArray
{
    int unk0;
    T *first;
    T *last;
};
} // namespace ECBase

namespace SpeedTree
{
extern float LightDirection[4];
extern float LightDiffuse[4];
void GetShaderMatrices(ECBase::ECDynArray<Math::VectorUA4f> *dest);
} // namespace SpeedTree

extern float g_treeColorLevelTint[4];

class CSpeedTreeRT
{
  public:
    float GetLeafLightingAdjustment();
    static void GetCamera(void *a, void *b);
    static void UpdateBillboardLighting(void *b);
    struct SGeometry
    {
        struct __declspec(align(16)) S360Billboard
        {
            S360Billboard();
            int pad[7];
            float *ptr1c;
            float *ptr20;
            float *ptr24;
        };
    };
};

namespace GraphicsStructures
{
class SpeedTreeModel : public CSpeedTreeRT
{
  public:
    int pad0[0x100 / 4];
    float branchMaterialColors[13];
    float leafMaterialColors[13];
    float frondMaterialColors[13];
    float lightScalarGlobal;
    float lightScalarBranch;
    float lightScalarFrond;
    float lightScalarLeaf;
    int pad2[(0xab0 - 0x1ac) / 4];
    float leafRockScalar;
    float leafRustleScalar;
    int pad3[(0xac8 - 0xab8) / 4];
    float cameraAzimuth;
    int pad4[(0xad0 - 0xacc) / 4];
    Math::Vector4f billboardNormals[4];
    Math::Vector4f billboardBinormals[4];
    Math::Vector4f billboardTangents[4];
    ECBase::ECDynArray<Math::VectorUA4f> irradianceParams;
    int pad5[3];
    Math::VectorUA4f lightDirection;
    Math::VectorUA4f lightDiffuse;
    int pad6[(0xbdc - 0xbc8) / 4];
    Math::VectorUA4f branchAmbient;
    Math::VectorUA4f frondAmbient;
    Math::VectorUA4f leafMeshAmbient;
    Math::VectorUA4f leafCardAmbient;
    int pad7[(0xc3c - 0xc1c) / 4];
    Math::VectorUA4f leafMeshDiffuse;
    Math::VectorUA4f leafCardDiffuse;
    int pad8[(0xc6c - 0xc5c) / 4];
    Math::VectorUA4f leafAngleScalars;
    Math::VectorUA4f branchDiffuseScale;
    Math::VectorUA4f frondDiffuseScale;
    Math::VectorUA4f leafMeshDiffuseScale;
    Math::VectorUA4f leafCardDiffuseScale;
    float leafLightingAdjust;
    void UpdateAlphaMultiplier();
    void UpdateShaderConstants();
};
} // namespace GraphicsStructures

// FUNCTION: 0x00530DB0
void GraphicsStructures::SpeedTreeModel::UpdateShaderConstants()
{
    lightDirection.Math::VectorUA4f::VectorUA4f(SpeedTree::LightDirection);
    lightDiffuse.Math::VectorUA4f::VectorUA4f(SpeedTree::LightDiffuse);
    SpeedTree::GetShaderMatrices(&irradianceParams);
    Math::VectorUA4f local_a0(&g_treeColorLevelTint);
    local_a0.x = local_a0.w * local_a0.x;
    local_a0.y = local_a0.y * local_a0.w;
    local_a0.z = local_a0.w * local_a0.z;
    (&branchDiffuseScale)->Math::VectorUA4f::VectorUA4f((const void *)&local_a0);
    (&frondDiffuseScale)->Math::VectorUA4f::VectorUA4f((const void *)&local_a0);
    (&leafMeshDiffuseScale)->Math::VectorUA4f::VectorUA4f((const void *)&local_a0);
    (&leafCardDiffuseScale)->Math::VectorUA4f::VectorUA4f((const void *)&local_a0);
    branchAmbient.Set(branchMaterialColors[3], branchMaterialColors[4], branchMaterialColors[5], 0.0f);
    float fVar3 = lightScalarBranch * lightScalarGlobal;
    ((volatile Math::VectorUA4f *)&branchDiffuseScale)->x =
        fVar3 * ((volatile Math::VectorUA4f *)&branchDiffuseScale)->x;
    this->branchDiffuseScale.y = this->branchDiffuseScale.y * fVar3;
    this->branchDiffuseScale.z = fVar3 * this->branchDiffuseScale.z;
    frondAmbient.Set(frondMaterialColors[3], frondMaterialColors[4], frondMaterialColors[5], 0.0f);
    frondDiffuseScale.x *= (double)(float)(lightScalarFrond * lightScalarGlobal);
    const double frondScale = (double)(float)(lightScalarFrond * lightScalarGlobal);
    frondDiffuseScale.y *= frondScale;
    frondDiffuseScale.z *= frondScale;
    Six local_1c;
    struct
    {
        float x, y, z;
    } cam;
    CSpeedTreeRT::GetCamera(&local_1c, &cam);
    Vector3 local_90;
    local_90.x = cam.x;
    local_90.y = cam.y;
    local_90.z = cam.z;
    cam.x = -cam.x;
    cam.y = -cam.y;
    cam.z = -cam.z;
    float local_ac = cam.x, local_a8 = cam.y, local_a4 = cam.z;
    fVar3 = (float)atan2((double)local_a8, (double)local_ac);
    cameraAzimuth = fVar3;
    if (fVar3 < 0.0f)
    {
        cameraAzimuth = (float)(fVar3 + 6.2831854820251465);
    }
    else if (fVar3 >= 6.2831854820251465)
    {
        volatile float wrapped = (float)fmod((double)fVar3, 6.2831854820251465);
        cameraAzimuth = wrapped;
    }
    Vector3 VStack_80, VStack_70, out1;
    Vector3 auStack_60;
    Vector3::Normalized(&VStack_70, &local_90);
    VStack_80.x = lightDirection.x;
    VStack_80.y = lightDirection.y;
    VStack_80.z = 0.0f;
    VStack_70.x = local_90.x;
    VStack_70.y = local_90.y;
    VStack_70.z = 0.0f;
    Vector3::Normalized(&auStack_60, &VStack_80);
    Vector3::Normalized(&auStack_60, &VStack_70);
    float zero = 0.0f;
    float dot = VStack_80.x * local_90.x + VStack_80.y * local_90.y + zero * zero;
    float half = (float)((dot + 1.0f) * 0.5);
    lightDiffuse.w = 1.0f - half;
    CSpeedTreeRT::SGeometry::S360Billboard billboard;
    CSpeedTreeRT::UpdateBillboardLighting(&billboard);
    float *p = billboard.ptr1c;
    billboardNormals[0].x = p[0];
    billboardNormals[0].y = p[1];
    billboardNormals[0].z = p[2];
    billboardNormals[0].w = 0.0f;
    billboardNormals[1].x = p[3];
    billboardNormals[1].y = p[4];
    billboardNormals[1].z = p[5];
    billboardNormals[1].w = 0.0f;
    billboardNormals[2].x = p[6];
    billboardNormals[2].y = p[7];
    billboardNormals[2].z = p[8];
    billboardNormals[2].w = 0.0f;
    billboardNormals[3].x = p[9];
    billboardNormals[3].y = p[10];
    billboardNormals[3].z = p[11];
    billboardNormals[3].w = 0.0f;
    p = billboard.ptr20;
    billboardBinormals[0].x = p[0];
    billboardBinormals[0].y = p[1];
    billboardBinormals[0].z = p[2];
    billboardBinormals[0].w = 0.0f;
    billboardBinormals[1].x = p[3];
    billboardBinormals[1].y = p[4];
    billboardBinormals[1].z = p[5];
    billboardBinormals[1].w = 0.0f;
    billboardBinormals[2].x = p[6];
    billboardBinormals[2].y = p[7];
    billboardBinormals[2].z = p[8];
    billboardBinormals[2].w = 0.0f;
    billboardBinormals[3].x = p[9];
    billboardBinormals[3].y = p[10];
    billboardBinormals[3].z = p[11];
    billboardBinormals[3].w = 0.0f;
    p = billboard.ptr24;
    billboardTangents[0].x = p[0];
    billboardTangents[0].y = p[1];
    billboardTangents[0].z = p[2];
    billboardTangents[0].w = 0.0f;
    billboardTangents[1].x = p[3];
    billboardTangents[1].y = p[4];
    billboardTangents[1].z = p[5];
    billboardTangents[1].w = 0.0f;
    billboardTangents[2].x = p[6];
    billboardTangents[2].y = p[7];
    billboardTangents[2].z = p[8];
    billboardTangents[2].w = 0.0f;
    billboardTangents[3].x = p[9];
    billboardTangents[3].y = p[10];
    billboardTangents[3].z = p[11];
    billboardTangents[3].w = 0.0f;
    UpdateAlphaMultiplier();
    leafLightingAdjust = GetLeafLightingAdjustment();
    leafMeshAmbient.Set(leafMaterialColors[3], leafMaterialColors[4], leafMaterialColors[5], 0.0f);
    leafMeshDiffuse.Set(leafMaterialColors[0], leafMaterialColors[1], leafMaterialColors[2], 0.0f);
    leafCardAmbient.Set(leafMaterialColors[3], leafMaterialColors[4], leafMaterialColors[5], 0.0f);
    leafCardDiffuse.Set(leafMaterialColors[0], leafMaterialColors[1], leafMaterialColors[2], 0.0f);
    fVar3 = lightScalarLeaf * lightScalarGlobal;
    leafMeshDiffuseScale.x = fVar3 * leafMeshDiffuseScale.x;
    leafMeshDiffuseScale.y = leafMeshDiffuseScale.y * fVar3;
    leafMeshDiffuseScale.z = fVar3 * leafMeshDiffuseScale.z;
    ((volatile Math::VectorUA4f *)&leafCardDiffuseScale)->x =
        ((volatile Math::VectorUA4f *)&leafCardDiffuseScale)->x * fVar3;
    leafCardDiffuseScale.y = leafCardDiffuseScale.y * fVar3;
    leafCardDiffuseScale.z = fVar3 * leafCardDiffuseScale.z;
    leafAngleScalars.Set(leafRockScalar, leafRustleScalar, 0.0f, 0.0f);
}
