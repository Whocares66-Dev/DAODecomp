#include "GUI/ScaleformManager.h"
#include "GuiFSCommand.h"
#include "ECBase/ECString.h"

extern GUI::ScaleformManager* g_scaleformManager;

// FUNCTION: 0x0051B720
void GuiFSCommand::LoadMovie(int unused, const char* name)
{
    g_scaleformManager->PreloadMovieDef(name);
}