// Candidate for 0x00523EB0 GUI::GUISystem::RegisterMessageHandlers. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "MessageRegistry.h"  // verified class header (tools/adopt.py)


namespace GUI {
    class GUISystem {
    public:
        void RegisterHandler_Message();
        void RegisterHandler_SetCursorMessage();
        void RegisterMessageHandlers();
    };
}

// FUNCTION: 0x00523EB0
void GUI::GUISystem::RegisterMessageHandlers()
{
    GUISystem* self = (GUISystem*)MessageRegistry::Get();
    self->RegisterHandler_Message();
    self = (GUISystem*)MessageRegistry::Get();
    self->RegisterHandler_SetCursorMessage();
}
