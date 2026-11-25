// Candidate for 0x0073D000 CCObject::QueueNewCommand.

#include "CClientExoApp.h"
#include "AIMaster.h"
#include "CSCommandHandler.h"
#include "CCObject.h"

// FUNCTION: 0x0073D000
int CCObject::QueueNewCommand(int type, int a2, int a3, int a4, int a5, int a6, unsigned char a7)
{
    // The library's CommandPool::New 0x007468C0 takes the CSCommandHandler in ecx (its pool at +4, nextSequence +0x48).
    Command* cmd = reinterpret_cast<CommandPool*>(g_clientExoApp->aiMaster->commandHandler)->New();
    cmd->SetType(type);
    cmd->data = reinterpret_cast<CDataArrays*>(a2);
    cmd->isStatic = a4;
    cmd->signalComplete = a7;
    cmd->playerIssued = a5;
    AddCommand(cmd, a3, a6);
    return 1;
}
