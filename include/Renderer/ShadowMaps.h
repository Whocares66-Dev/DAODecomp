#pragma once
#include "Graphics/IRenderableNode.h"
namespace Umbra { class Cell; }
namespace Math
{
struct Float4;
}

namespace ECBase
{
template <class T> class ECDynArray;
}
namespace Graphics
{
class ISceneInstance;
} // namespace Graphics

namespace Renderer
{
class ICameraInternal;

namespace ShadowMaps
{
class Partition;
struct PartitionDescription
{
    float range;
    unsigned int mapSize;
    int format;
};

void SetEnabled(unsigned char enabled);        // 0x00451800
bool IsEnabled();                              // 0x00451820
Partition *GetNearPartition();                     // 0x00451830
Partition *GetFarPartition();                      // 0x00451850
Partition *GetCurrentPartition();                 // 0x00451870
unsigned int GetPartitionMask(int index);      // 0x004518A0
void GetFrameStamp(Graphics::IRenderableNode::Head *out); // 0x004518C0
void BlurPartition(int index);                 // 0x004518E0
void BindBackbuffer();                         // 0x00451910
void ReleaseCommander();                       // 0x00451930
void ResetPartitions();                        // 0x00452910
void SetCamera(ICameraInternal *camera);       // 0x00452960
void SetLightDirection(const Math::Float4 &direction); // 0x00452A90
void ResetMatrices();                          // 0x00452CB0
void StopPartition();                          // 0x00452D40
void ResolveCasterVisibility(Partition *partition); // 0x00452E90
void StartPartition(unsigned int index);       // 0x00453440
void Update(Graphics::ISceneInstance *scene,
            ICameraInternal *camera);                                      // 0x00453900
void Shutdown();                                                           // 0x00453AB0
void CollectCasters(ECBase::ECDynArray<Graphics::IRenderableNode *> *out); // 0x00453E50
void UpdatePartitionCells(Umbra::Cell *cell);                                     // 0x00453F20
void CreateBlurFilters();                                                  // 0x00454510
void CreateTargets();                                                      // 0x00454F60
void SetPartitions(PartitionDescription *descriptions,
                   unsigned int count); // 0x00455420
void Create();                          // 0x00455580
void SetDetailLevel(int level);         // 0x004556E0
} // namespace ShadowMaps
} // namespace Renderer
