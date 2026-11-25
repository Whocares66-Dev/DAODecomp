#include "Eclipse/UpdateAndRenderLoadingGUITask.h"  // verified class header (tools/adopt.py)
#include "Eclipse/IGraphicsInternal.h"
class EclipseGame {
public:
    static EclipseGame* Get();
    char pad0[0x25b];
    unsigned char field25b;
};

// FUNCTION: 0x00527850
void Eclipse::IGraphicsInternal::SetLoadingScreenRendering(bool on)
{
    static bool s_loadingScreenRenderingEnabled;
    if (s_loadingScreenRenderingEnabled && loadingScreenOn != on) {
        loadingScreenOn = on;
        if (!on && loadingTask != 0) {
            if (EclipseGame::Get() != 0) {
                if (EclipseGame::Get()->field25b == 0)
                    loadingTask->WaitUntilFinished();
            }
        }
    }
}
