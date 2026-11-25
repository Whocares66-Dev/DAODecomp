// Candidate for 0x007F6350 LookAt::GetPartConfig.
#include "LookAt.h"

// FUNCTION: 0x007F6350
LookAt::PartConfig* __cdecl LookAt::GetPartConfig(int row)
{
    EnsureConfigsLoaded();
    return &s_partConfigs[0] + row;
}
