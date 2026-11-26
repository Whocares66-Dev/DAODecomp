#include <Fesl/TitleParameters.h>

// Returns the embedded AchievementManagerParameters subobject at +0x1EC (vftable 0x00AE40E8 slots 6 and 7).
// FUNCTION: 0x004298F0
void* Fesl::TitleParameters::GetAchievementManagerParameters() {
    return achievementManagerParameters;
}
