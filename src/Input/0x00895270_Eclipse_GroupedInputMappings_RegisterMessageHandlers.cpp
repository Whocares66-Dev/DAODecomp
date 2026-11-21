// Candidate for 0x00895270 Eclipse::GroupedInputMappings::RegisterMessageHandlers.

#include "MessageRegistry.h"  // verified class header (tools/adopt.py)


namespace Eclipse {
namespace GroupedInputMappings {
class GroupedInputMappings {
public:
    void RegisterHandler_RawInputMessage();
    void RegisterHandler_EnableKeyRemappingMessage();
    void RegisterHandler_DisableKeyRemappingMessage();
    void RegisterMessageHandlers();
};
}
}

// FUNCTION: 0x00895270
void Eclipse::GroupedInputMappings::GroupedInputMappings::RegisterMessageHandlers()
{
    GroupedInputMappings* self = (GroupedInputMappings*)MessageRegistry::Get();
    self->RegisterHandler_RawInputMessage();
    self = (GroupedInputMappings*)MessageRegistry::Get();
    self->RegisterHandler_EnableKeyRemappingMessage();
    self = (GroupedInputMappings*)MessageRegistry::Get();
    self->RegisterHandler_DisableKeyRemappingMessage();
}
