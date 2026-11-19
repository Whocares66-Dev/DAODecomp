// Candidate for 0x0070B4E0 GameModeExplore::IsInTargetingMode. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace SmartData {
class Attribute {
public:
    void* Get();
};
}

class GameModeExplore {
public:
    static SmartData::Attribute g_abilityTargeting;
    void* IsInTargetingMode();
};

SmartData::Attribute GameModeExplore::g_abilityTargeting;

// FUNCTION: 0x0070B4E0
void* GameModeExplore::IsInTargetingMode()
{
    return g_abilityTargeting.Get();
}
