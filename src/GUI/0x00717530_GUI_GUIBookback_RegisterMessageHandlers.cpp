#include "MessageRegistry.h"  // verified class header (tools/adopt.py)


namespace GUI {
class GUIBookback {
public:
    void RegisterHandler_ShowBookContentsMessage();
    void RegisterHandler_ShowBookFrontMessage();
    void RegisterHandler_HideBookFrontMessage();
    void RegisterHandler_HideBookBackMessage();
    void RegisterMessageHandlers();
};
}

// FUNCTION: 0x00717530
void GUI::GUIBookback::RegisterMessageHandlers()
{
    GUIBookback* self = (GUIBookback*)MessageRegistry::Get();
    self->RegisterHandler_ShowBookContentsMessage();
    self = (GUIBookback*)MessageRegistry::Get();
    self->RegisterHandler_ShowBookFrontMessage();
    self = (GUIBookback*)MessageRegistry::Get();
    self->RegisterHandler_HideBookFrontMessage();
    self = (GUIBookback*)MessageRegistry::Get();
    self->RegisterHandler_HideBookBackMessage();
}
