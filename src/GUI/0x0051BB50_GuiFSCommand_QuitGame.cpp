// Candidate for 0x0051BB50 GuiFSCommand::QuitGame. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "GuiFSCommand.h"
#include "EclipseGame.h"



// FUNCTION: 0x0051BB50
void GuiFSCommand::QuitGame()
{
    EclipseGame::Get()->Shutdown();
}
