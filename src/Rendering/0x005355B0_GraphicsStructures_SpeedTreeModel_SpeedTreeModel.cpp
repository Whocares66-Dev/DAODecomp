#include "GraphicsStructures/SpeedTreeModel.h"
#include "Math/Float4.h"
namespace std { template<> void vector<Math::Float4>::resize(size_type); }

// FUNCTION: 0x005355B0
GraphicsStructures::SpeedTreeModel::SpeedTreeModel(int modelId, void* lib)
    : library(lib), index(-1), irradianceParams(0), colorMultiplier(1.0f, 1.0f, 1.0f, 1.0f), branchMaterial(0), frondMaterial(0), leafCardMaterial(0), leafMeshMaterial(0), selectedMaterial(0), indexBufferHandles(0)
{
    unk1C0 = -1.0f;
    unk1C4 = -1.0f;
    field_0xD4C = 0;
    leafRockScalar = 0.0f;
    field_0xD50 = 0;
    leafRustleScalar = 0.0f;
    d58 = 0;
    cameraAzimuth = 0.0f;
    flags = 0;
    this->modelId = modelId;
    alphaMultiplier = 1.0f;
    instanceCount = 0;
    kindMask = 0;
    field_0xAB8 = 0;
    field_0xABC = 0;
    field_0xAC0 = 0;
    lodCounts = 0;
    currentGeometry = 0;
    windMatrixOffset = 0.0f;
    treeScale = 0.0f;
    field_0xD14 = 0;
    field_0xD18 = 0;
    field_0xD1C = 0;
    field_0xD20 = 0;
    field_0xD24 = 0;
    int local[4];
    ((Math::VectorUA4f*)branchDiffuseScale)->Math::VectorUA4f::VectorUA4f((const void*)&(((Math::VectorUA4f*)local)->Math::VectorUA4f::VectorUA4f(1.0f, 1.0f, 1.0f, 1.0f)));
    ((Math::VectorUA4f*)frondDiffuseScale)->Math::VectorUA4f::VectorUA4f((const void*)&(((Math::VectorUA4f*)local)->Math::VectorUA4f::VectorUA4f(1.0f, 1.0f, 1.0f, 1.0f)));
    ((Math::VectorUA4f*)leafMeshDiffuseScale)->Math::VectorUA4f::VectorUA4f((const void*)&(((Math::VectorUA4f*)local)->Math::VectorUA4f::VectorUA4f(1.0f, 1.0f, 1.0f, 1.0f)));
    ((Math::VectorUA4f*)leafCardDiffuseScale)->Math::VectorUA4f::VectorUA4f((const void*)&(((Math::VectorUA4f*)local)->Math::VectorUA4f::VectorUA4f(1.0f, 1.0f, 1.0f, 1.0f)));
    leafLightingAdjust = 0.0f;
    s_instanceCount = s_instanceCount + 1;
    irradianceParams.resize(0xc);
}
