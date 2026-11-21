#include "CommitOptionsMessage.h"  // verified class header (tools/adopt.py)
namespace Messages {

}



class CClientOptions {
public:
    void HandleMessage_CommitOptionsMessage(CommitOptionsMessage* msg);
};

extern CClientOptions* g_ClientOptions;

namespace GUI {
class GUIScene {
public:
    virtual void Close();
};

class GUIDebugOptions : public GUIScene {
public:
    virtual void Close();
};
}

// FUNCTION: 0x0072A470
void GUI::GUIDebugOptions::Close()
{
    GUIScene::Close();
    CommitOptionsMessage msg;
    g_ClientOptions->HandleMessage_CommitOptionsMessage(&msg);
}
