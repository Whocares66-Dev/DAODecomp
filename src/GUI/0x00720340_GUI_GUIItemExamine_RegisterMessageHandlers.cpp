// Candidate for 0x00720340 GUI::GUIItemExamine::RegisterMessageHandlers. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "MessageRegistry.h"  // verified class header (tools/adopt.py)


namespace GUI {
class GUIItemExamine {
public:
    void RegisterHandler_ShowItemExamineMessage();
    void RegisterMessageHandlers();
};
}

// FUNCTION: 0x00720340
void GUI::GUIItemExamine::RegisterMessageHandlers()
{
    GUIItemExamine* self = (GUIItemExamine*)MessageRegistry::Get();
    self->RegisterHandler_ShowItemExamineMessage();
}
