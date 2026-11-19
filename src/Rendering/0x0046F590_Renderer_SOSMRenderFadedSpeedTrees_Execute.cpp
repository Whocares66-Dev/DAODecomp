// Candidate for 0x0046F590 Renderer::SOSMRenderFadedSpeedTrees::Execute. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Renderer {

void* GetViewState();

struct SpeedTree {
    static void DrawFadedInstances(void* renderContext);
};

class SOSMRenderFadedSpeedTrees {
public:
    virtual void Execute(void* objects);
};

}

// FUNCTION: 0x0046F590
void Renderer::SOSMRenderFadedSpeedTrees::Execute(void* objects)
{
    SpeedTree::DrawFadedInstances(GetViewState());
}
