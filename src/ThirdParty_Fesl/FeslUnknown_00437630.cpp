#include "Fesl/FeslUnknown_00437630.h"
#include "Fesl/FeslUnknown_0041F960.h"
#include "Fesl/FeslUnknown_0042F830.h"
#include "Fesl/TitleParameters.h"
#include <string.h>

extern Fesl::TitleParameters *DAT_00C1DA08;
extern Fesl::FeslUnknown_0042F830 *DAT_00C1D9E4;
extern const char *DAT_00BF1088;

namespace Fesl
{
// Initializes the offline award IDs from the title configuration.
// FUNCTION: 0x00441F80
void FeslUnknown_00437630::vf04()
{
    TitleParameters *title = DAT_00C1DA08;
    const FeslUnknown_0041CBD0 *params =
        static_cast<const FeslUnknown_0041CBD0 *>(title->GetAchievementManagerParameters());
    const FeslUnknown_0041CBD0::OfflineAwardId *ids = params->GetOfflineAwardIds();
    unsigned count = params->GetOfflineAwardIdCount();
    strcpy(client.GetText(), DAT_00BF1088);
    if (!FUN_004419B0(ids, count))
        state = 2;
}

// Advances a successful request or records its mapped error code.
// FUNCTION: 0x00442090
void FeslUnknown_00437630::FUN_00442090(FeslUnknown_0041F960 *response, int)
{
    if (!response->HasError())
    {
        FUN_00441FE0();
        return;
    }
    state = 5;
    int status = response->GetStatus();
    FeslUnknown_00437630 *manager = static_cast<FeslUnknown_00437630 *>(DAT_00C1D9E4->GetManager0());
    error = manager->FUN_00437650(status);
}
} // namespace Fesl
