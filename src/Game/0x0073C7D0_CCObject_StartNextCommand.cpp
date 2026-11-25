// Candidate for 0x0073C7D0 CCObject::StartNextCommand.

#include "CClientExoApp.h"
#include "AIMaster.h"
#include "CCObject.h"

// The library's Commands::Start 0x0064A500 takes the AIMaster in ecx (jumps to its CSCommandHandler's slot 2):
// no header declares a class Commands.
class Commands {
public:
    int Start(void* a, void* b);  // 0x0064A500
};

// FUNCTION: 0x0073C7D0
void CCObject::StartNextCommand()
{
    if (!commandQueue.empty()) {
        Command* cmd = commandQueue.PopFront();
        if (cmd != 0) {
            Commands* m = (Commands*)g_clientExoApp->aiMaster;
            if (m != 0) {
                m->Start(this, cmd);
            }
        }
    }
}
