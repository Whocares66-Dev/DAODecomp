// Candidate for 0x0072A9F0 GUI::GUIDebugOptions::RegisterMessageHandlers. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "MessageRegistry.h"  // verified class header (tools/adopt.py)


namespace GUI {
class GUIDebugOptions {
public:
    void RegisterHandler_TestMessage();
    void RegisterMessageHandlers();
};
}

// FUNCTION: 0x0072A9F0
void GUI::GUIDebugOptions::RegisterMessageHandlers()
{
    GUI::GUIDebugOptions* self = (GUI::GUIDebugOptions*)MessageRegistry::Get();
    self->RegisterHandler_TestMessage();
}
