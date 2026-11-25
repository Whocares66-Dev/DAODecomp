#include "Renderer/RenderCommandProcessorTask.h"  // verified class header (tools/adopt.py)
#include "Eclipse/IGraphicsInternal.h"
// FUNCTION: 0x00527840
void Eclipse::IGraphicsInternal::WaitForRenderThread()
{
    if (unk118 != 0)
        unk118->DrainAndReset();
}
