#include <string>
#include "MessageRegistry.h"  // verified class header (tools/adopt.py)

template<> std::basic_string<wchar_t>::basic_string(const std::basic_string<wchar_t>&);
template<> std::basic_string<wchar_t>::~basic_string();


namespace Eclipse {
namespace GroupedInputMappings {
class GroupedInputs {
public:
    int pad0[0x47];
    std::wstring name;
    std::wstring GetName();
};
}
}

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

// From src/Input/0x008927F0_Eclipse_GroupedInputMappings_GroupedInputs_GetName.cpp
// FUNCTION: 0x008927F0
std::wstring Eclipse::GroupedInputMappings::GroupedInputs::GetName()
{
    return name;
}

// From src/Input/0x00895270_Eclipse_GroupedInputMappings_RegisterMessageHandlers.cpp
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
