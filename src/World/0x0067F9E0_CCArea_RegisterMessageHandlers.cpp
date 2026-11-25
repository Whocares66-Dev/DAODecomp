#include "MessageRegistry.h"
#include "CCArea.h"

// FUNCTION: 0x0067F9E0
void CCArea::RegisterMessageHandlers()
{
    CCArea* self = (CCArea*)MessageRegistry::Get();
    self->RegisterHandler_OnMinimapScaleChangedMessage();
}
