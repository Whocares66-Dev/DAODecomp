// Candidate for 0x007CD3F0 EC::Cutscene::Actor::ActionSetFog::Reset. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Graphics {
void SetFogOverride(const void* fog_or_null);
}

namespace EC {
namespace Cutscene {
namespace Actor {
class ActionSetFog {
public:
    void Reset();
};
}
}
}

// FUNCTION: 0x007CD3F0
void EC::Cutscene::Actor::ActionSetFog::Reset()
{
    Graphics::SetFogOverride(0);
}
