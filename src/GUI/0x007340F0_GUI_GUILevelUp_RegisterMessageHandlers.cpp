// Candidate for 0x007340F0 GUI::GUILevelUp::RegisterMessageHandlers. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "MessageRegistry.h"  // verified class header (tools/adopt.py)


namespace GUI {

class GUICharGenBase {
public:
    void RegisterMessageHandlers();
};

class GUILevelUp : public GUICharGenBase {
public:
    void RegisterHandler_CharGenStartMessage();
    void RegisterHandler_CharGenSelectLevelupClassMessage();
    void RegisterMessageHandlers();
};

}

// FUNCTION: 0x007340F0
void GUI::GUILevelUp::RegisterMessageHandlers()
{
    GUICharGenBase::RegisterMessageHandlers();
    GUILevelUp* self = (GUILevelUp*)MessageRegistry::Get();
    self->RegisterHandler_CharGenStartMessage();
    self = (GUILevelUp*)MessageRegistry::Get();
    self->RegisterHandler_CharGenSelectLevelupClassMessage();
}
