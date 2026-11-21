#include "CommandPool.h"  // verified class header (tools/adopt.py)
class Command;



class CommandOwner {
public:
    int pad0;
    CommandPool commandPool;
};

class AIMaster {
public:
    int pad0[0x1B];
    CommandOwner* owner;
};

class ClientExoApp {
public:
    int pad0[0x6B];
    AIMaster* aiMaster;
};

extern ClientExoApp* g_clientExoApp;

class CCObject {
public:
    int pad0[0xB2];
    Command* previousCommand;
    void SetPreviousCommand(void* command);
};

// FUNCTION: 0x0073CB20
void CCObject::SetPreviousCommand(void* command)
{
    if (previousCommand != 0) {
        g_clientExoApp->aiMaster->owner->commandPool.Release(&previousCommand);
        previousCommand = (Command*)command;
        return;
    }
    previousCommand = (Command*)command;
}
