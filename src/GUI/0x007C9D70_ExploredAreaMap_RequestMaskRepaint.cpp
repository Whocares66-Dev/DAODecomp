#include "MinimapRefreshOperation.h"

void* __cdecl GetFullMapScene();

extern "C" ExploredAreaMap* DAT_00c38dec;
extern "C" float DAT_00c38df0;
#pragma comment(linker, "/alternatename:_DAT_00c38dec=?s_current@ExploredAreaMap@@2PAV1@A")
#pragma comment(linker, "/alternatename:_DAT_00c38df0=?s_exploreRadius@ExploredAreaMap@@2MA")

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
