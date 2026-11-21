// Candidate for 0x006F6050 Journal::RegisterMessageHandlers. Check: python tools/daocheck.py <this file>

#include "MessageRegistry.h"  // verified class header (tools/adopt.py)


class Journal {
public:
    void RegisterHandler_SetActiveQuestMessage();
    void RegisterHandler_AcceptChantersQuestMessage();
    void RegisterHandler_ClearChanterBoardMessage();
    void RegisterHandler_MarkCodexAsReadMessage();
    void RegisterHandler_MarkAllCodexAsReadMessage();
    void RegisterMessageHandlers();
};

// FUNCTION: 0x006F6050
void Journal::RegisterMessageHandlers()
{
    Journal* self = (Journal*)MessageRegistry::Get();
    self->RegisterHandler_SetActiveQuestMessage();
    self = (Journal*)MessageRegistry::Get();
    self->RegisterHandler_AcceptChantersQuestMessage();
    self = (Journal*)MessageRegistry::Get();
    self->RegisterHandler_ClearChanterBoardMessage();
    self = (Journal*)MessageRegistry::Get();
    self->RegisterHandler_MarkCodexAsReadMessage();
    self = (Journal*)MessageRegistry::Get();
    self->RegisterHandler_MarkAllCodexAsReadMessage();
}
