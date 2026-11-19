// Candidate for 0x007FC540 GUI::GUICharGenBase::HandleMessage_ResetMessage. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class CClientExoApp {
public:
    void NewSaveGame();
};

extern CClientExoApp* g_clientExoApp;

namespace GUI {
class GUICharGenBase {
public:
    bool HandleMessage_ResetMessage(int message);
};
}

// FUNCTION: 0x007FC540
bool GUI::GUICharGenBase::HandleMessage_ResetMessage(int message)
{
    g_clientExoApp->NewSaveGame();
    return true;
}
