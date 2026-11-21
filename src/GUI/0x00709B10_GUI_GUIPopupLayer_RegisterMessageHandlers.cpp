// Candidate for 0x00709B10 GUI::GUIPopupLayer::RegisterMessageHandlers. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "MessageRegistry.h"  // verified class header (tools/adopt.py)


namespace GUI {
class GUIPopupLayer {
public:
    void RegisterHandler_ScriptDialogResultMessage();
    void RegisterMessageHandlers();
};
}

// FUNCTION: 0x00709B10
void GUI::GUIPopupLayer::RegisterMessageHandlers()
{
    GUI::GUIPopupLayer* self = (GUI::GUIPopupLayer*)MessageRegistry::Get();
    self->RegisterHandler_ScriptDialogResultMessage();
}
