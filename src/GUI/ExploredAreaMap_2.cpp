#include "dao_vc8_intrin.h"
#include "IGameRenderOperation.h"  // verified class header (tools/adopt.py)
#include "MinimapRenderOperation.h"  // verified class header (tools/adopt.py)
#include "MinimapRefreshOperation.h"  // verified class header (tools/adopt.py)
#include "Eclipse/IGraphicsInternal.h"
#include "MinimapRefreshOperation.h"

#pragma intrinsic(_ReadWriteBarrier)
class IGameRenderOperation;
extern Eclipse::IGraphicsInternal* g_graphics;

void* __cdecl GetFullMapScene();

extern "C" ExploredAreaMap* DAT_00c38dec;
extern "C" float DAT_00c38df0;
#pragma comment(linker, "/alternatename:_DAT_00c38dec=?s_current@ExploredAreaMap@@2PAV1@A")
#pragma comment(linker, "/alternatename:_DAT_00c38df0=?s_exploreRadius@ExploredAreaMap@@2MA")

// From src/GUI/0x007C9890_ExploredAreaMap_ExploredAreaMap.cpp
// FUNCTION: 0x007C9890
ExploredAreaMap::ExploredAreaMap() {
    left = 0.0f; _ReadWriteBarrier(); bottom = 0.0f; bits = 0; _ReadWriteBarrier(); right = 0.0f; bitsSize = 0; _ReadWriteBarrier(); top = 0.0f; width = 0; height = 0; lastCellX = 0; lastCellY = 0;
    renderOperation = new MinimapRenderOperation;
    refreshOperation = new MinimapRefreshOperation;
    g_graphics->AddEndFrameTask(refreshOperation);
    g_graphics->AddEndFrameTask(renderOperation);
}

// From src/GUI/0x007C9D70_ExploredAreaMap_RequestMaskRepaint.cpp
// FUNCTION: 0x007C9D70
void ExploredAreaMap::RequestMaskRepaint()
{
    if (DAT_00c38dec == this) {
        GUI::GUIMap* scene = static_cast<GUI::GUIMap*>(GetFullMapScene());
        if (scene != 0) {
            float left = *reinterpret_cast<float*>(pad0);
            float right = *reinterpret_cast<float*>(pad0 + 8);
            float brush = (float)((DAT_00c38df0 / (right - left)) * 2.0 * 2.0 * 1.25);
            MinimapRefreshOperation*& refreshOperation =
                *reinterpret_cast<MinimapRefreshOperation**>(reinterpret_cast<char*>(this) + 0x2C);
            refreshOperation->guiMap = scene;
            refreshOperation->exploredMap = this;
            refreshOperation->brushScale = brush;
            refreshOperation->pending = 1;
        }
    }
}
