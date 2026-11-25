#include "AIMaster.h"
#include "CSCommandHandler.h"
#include "CSSubActionHandler.h"
#include "EffectsManager.h"

// FUNCTION: 0x0064B2E0
AIMaster::AIMaster() : recordScriptNames(0)
{
    effectsManager = new EffectsManager();
    effectsManager->InitHandlerTables();
    commandHandler = new CSCommandHandler();
    commandHandler->Initialize();
    subActionHandler = new CSSubActionHandler();
    subActionHandler->Initialize();
}
