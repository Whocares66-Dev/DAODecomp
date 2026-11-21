// Candidate for 0x00726660 GUI::GUICrafting::RegisterMessageHandlers. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "MessageRegistry.h"  // verified class header (tools/adopt.py)


namespace GUI {
class GUICrafting {
public:
    void RegisterHandler_CountIngredientsMessage();
    void RegisterHandler_CraftItemMessage();
    void RegisterMessageHandlers();
};
}

// FUNCTION: 0x00726660
void GUI::GUICrafting::RegisterMessageHandlers()
{
    GUI::GUICrafting* self = (GUI::GUICrafting*)MessageRegistry::Get();
    self->RegisterHandler_CountIngredientsMessage();
    self = (GUI::GUICrafting*)MessageRegistry::Get();
    self->RegisterHandler_CraftItemMessage();
}
