// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/AchievementManagerParametersImpl.h"
#include "Fesl/DebugImpl.h"

extern Fesl::Debug *DAT_00C1D9E8;

namespace Fesl
{
// FUNCTION: 0x0041ECB0
void AchievementManagerParametersImpl::SetOfflineAwardIds(OfflineAwardId *ids, unsigned count)
{
    offlineAwardIds = ids;
    offlineAwardIdCount = count;
}

// FUNCTION: 0x0041ECD0
void AchievementManagerParametersImpl::Dump() const
{
    Debug *log = DAT_00C1D9E8;
    log->Write("  AchievementManagerParameters:\n");
    log->Printf(0, "\tOfflineAwardIds: (%d total)\n", offlineAwardIdCount);
    for (unsigned i = 0; i < offlineAwardIdCount; ++i)
    {
        const OfflineAwardId *e = &offlineAwardIds[i];
        log->Printf(0, "\t  Achievement #%d  - (Group: %s)(Id: %s)(Xbox360Id: %i [0x%x])\n", i, e->group, e->id,
                    e->xboxId, e->xboxId);
    }
}
} // namespace Fesl
