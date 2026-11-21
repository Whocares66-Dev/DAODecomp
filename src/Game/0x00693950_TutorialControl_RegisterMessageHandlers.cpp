// Candidate for 0x00693950 TutorialControl::RegisterMessageHandlers. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "MessageRegistry.h"  // verified class header (tools/adopt.py)


class TutorialControl {
public:
    void RegisterHandler_ConsumeTutorialMessage();
    void RegisterMessageHandlers();
};

// FUNCTION: 0x00693950
void TutorialControl::RegisterMessageHandlers()
{
    TutorialControl* self = (TutorialControl*)MessageRegistry::Get();
    self->RegisterHandler_ConsumeTutorialMessage();
}
