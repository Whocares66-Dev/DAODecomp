// Candidate for 0x0068F280 GameModeDialog::RegisterMessageHandlers. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "GameModeDialog.h"
#include "MessageRegistry.h"  // verified class header (tools/adopt.py)



// FUNCTION: 0x0068F280
void GameModeDialog::RegisterMessageHandlers()
{
    GameModeDialog* self = (GameModeDialog*)MessageRegistry::Get();
    self->RegisterHandler_SelectResponseMessage();
    self = (GameModeDialog*)MessageRegistry::Get();
    self->RegisterHandler_SkipDialogMessage();
}
