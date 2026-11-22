#include "Renderer/RenderCommandProcessorTask.h"  // verified class header (tools/adopt.py)
namespace Eclipse {
class IGraphicsInternal {
public:
    void WaitForRenderThread();
private:
    int pad0[0x118 / 4];
    Renderer::RenderCommandProcessorTask * unk118;
};
}

// FUNCTION: 0x00527840
void Eclipse::IGraphicsInternal::WaitForRenderThread()
{
    if (unk118 != 0)
        unk118->DrainAndReset();
}
