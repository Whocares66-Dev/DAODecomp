#pragma once
// Drafted by tools/gen_headers.py for Renderer::ShadowMaps: verify and fix; every line is from what matched files prove.
// sizeof 0x1 (structs.csv / matched files), 0 virtual slots own, 0 overrides.
#include <stddef.h>
class PartitionDescription;
namespace Renderer { class ICameraInternal; }

namespace Renderer {
class ShadowMaps {
public:
    static void CreateBlurFilters();  // 0x00454510
    static void CreateTargets();  // 0x00454F60
    static void SetCamera(ICameraInternal* camera);  // 0x00452960
    static void SetDetailLevel(int level);  // 0x004556E0
    static void __cdecl SetLightDirection(float* direction);  // 0x00452A90
    static void SetPartitions(PartitionDescription* descs, unsigned int count);  // 0x00455420
    static void StopPartition();  // 0x00452D40
    static void __cdecl UpdateSplits(void* arg);  // 0x00453740

    char pad_0000[0x1];  // +0x0 to the end, nothing proves a field
};
}
typedef char Renderer__ShadowMaps_size[sizeof(Renderer::ShadowMaps) == 0x1 ? 1 : -1];
