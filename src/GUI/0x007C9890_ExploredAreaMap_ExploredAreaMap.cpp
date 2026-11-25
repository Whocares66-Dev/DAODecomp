#include "dao_vc8_intrin.h"
#pragma intrinsic(_ReadWriteBarrier)
#include "IGameRenderOperation.h"  // verified class header (tools/adopt.py)
#include "MinimapRenderOperation.h"  // verified class header (tools/adopt.py)
#include "MinimapRefreshOperation.h"  // verified class header (tools/adopt.py)
class IGameRenderOperation;
#include "Eclipse/IGraphicsInternal.h"
extern Eclipse::IGraphicsInternal* g_graphics;
// FUNCTION: 0x007C9890
ExploredAreaMap::ExploredAreaMap() {
    left = 0.0f; _ReadWriteBarrier(); bottom = 0.0f; bits = 0; _ReadWriteBarrier(); right = 0.0f; bitsSize = 0; _ReadWriteBarrier(); top = 0.0f; width = 0; height = 0; lastCellX = 0; lastCellY = 0;
    renderOperation = new MinimapRenderOperation;
    refreshOperation = new MinimapRefreshOperation;
    g_graphics->AddEndFrameTask(refreshOperation);
    g_graphics->AddEndFrameTask(renderOperation);
}
