// Candidate for 0x0073C7D0 CCObject::StartNextCommand.

namespace Core {
class ListQueue {
public:
    int pad[2];
    unsigned int PopFront();
};
}

class Commands {
public:
    int Start(void* a, void* b);
};

class CClientExoApp {
public:
    int pad0[0x6b];
    Commands* aiMaster;
};

extern CClientExoApp* g_clientExoApp;

class CCObject {
public:
    int pad0[0xB3];
    Core::ListQueue commandQueue;
    int commandsPending;
    void StartNextCommand();
};

// FUNCTION: 0x0073C7D0
void CCObject::StartNextCommand()
{
    if (commandsPending != 0) {
        unsigned int cmd = commandQueue.PopFront();
        if (cmd != 0) {
            Commands* m = g_clientExoApp->aiMaster;
            if (m != 0) {
                m->Start(this, (void*)cmd);
            }
        }
    }
}
