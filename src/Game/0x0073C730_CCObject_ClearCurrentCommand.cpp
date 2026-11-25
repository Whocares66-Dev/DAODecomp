#include "Command.h"
#include "CurrentActionQueue.h"
#include "SubAction.h"
#include "CClientExoApp.h"
#include "AIMaster.h"
#include "CCObject.h"

namespace std { template<> SubAction*& list<SubAction*>::front(); }  // 0x00697BF0 (out of line)

// The library's Commands::End 0x0064A510 takes the AIMaster in ecx (jumps to its CSCommandHandler's slot 3):
// no header declares a class Commands.
class Commands {
public:
    void End(CCObject* obj, Command* cmd, int p1, int p2);  // 0x0064A510
};

// FUNCTION: 0x0073C730
void CCObject::ClearCurrentCommand(int p1, int p2, unsigned char p3, unsigned char p4)
{
    Command* cmd = GetCurrentCommand();
    if (cmd != 0 && (cmd->isStatic == 0 ||
        (cmd->isStatic == 1 && (p2 == 1 || p4 != 0))))
    {
        CurrentActionQueue* q = currentActionQueue;
        SubAction* head = q->subActions.front();
        if (head == 0 || p3 == 1 || (p3 == 0 && head->uninterruptible == 0))
        {
            currentActionQueue->ReleaseSubActions();
            ((Commands*)g_clientExoApp->aiMaster)->End(this, cmd, p1, p2);
        }
    }
}
