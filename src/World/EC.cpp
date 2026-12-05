// The original translation unit of the object 0x005D1FF0..0x005D2100 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/WorldPCH.h"
#include "ECBase/ECString.h"
#include "ECResMan/ResMan.h"

namespace EC
{
// FUNCTION: 0x005D1FF0
void __cdecl GetRoomResourceSizes(int mode, void *resourceName, bool, int *outSize, int *outGpuSize)
{
    ECBase::ECString *name = static_cast<ECBase::ECString *>(resourceName);
    int &size = *outSize;
    int &gpuSize = *outGpuSize;
    size = 0;
    gpuSize = 0;
    ECResMan::ResMan *manager = ECResMan::Manager();
    unsigned int dot = name->find_last_of(L".", ECBase::ECString::npos);
    ECBase::ECString gpuName = name->Left(dot) + L".gpu.rim";
    if (mode == 0)
    {
        size = manager->GetRimSize(name, true);
        gpuSize += manager->GetRimSize(&gpuName, true);
    }
    else if (mode == 1)
    {
        size = manager->GetRimSize(name, mode);
        gpuSize += manager->GetRimSize(&gpuName, true);
    }
}

} // namespace EC
