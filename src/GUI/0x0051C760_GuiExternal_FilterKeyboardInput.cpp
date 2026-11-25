#include "GUI/ScaleformManager.h"
#include "GuiExternal.h"
#include "EclipseGame.h"
#include "ECBase/ECString.h"
#include "gfx/GFxPlayer.h"

extern GUI::ScaleformManager* g_scaleformManager;

// FUNCTION: 0x0051C760
void GuiExternal::FilterKeyboardInput(int unused, const GFxValue* args, int argc)
{
    if (argc == 1) {
        if (EclipseGame::Get() != 0) {
            ECBase::ECString filter(args->GetString());
            g_scaleformManager->SetKeyboardFilter(filter);
        }
    }
}