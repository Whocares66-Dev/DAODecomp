// Candidate for 0x00728DB0 GUI::GUIFadeToBlackLoading::RegisterMessageHandlers. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class MessageRegistry {
public:
    static void* Get();
};

namespace GUI {
class GUIFadeToBlackLoading {
public:
    void RegisterHandler_FadeCompleteMessage();
    void RegisterMessageHandlers();
};
}

// FUNCTION: 0x00728DB0
void GUI::GUIFadeToBlackLoading::RegisterMessageHandlers()
{
    GUI::GUIFadeToBlackLoading* self = (GUI::GUIFadeToBlackLoading*)MessageRegistry::Get();
    self->RegisterHandler_FadeCompleteMessage();
}
