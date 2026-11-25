#include "CClientExoApp.h"
#include "AIMaster.h"
#include "CSCommandHandler.h"
#include "CCCreature.h"

// FUNCTION: 0x006A21C0
int CCCreature::QueueDriveCommand(float x, float y, float z, bool playerIssued)
{
    CDataArrays* data = new CDataArrays();
    data->SetVector(0, &position);
    data->SetFloat(0, x);
    data->SetFloat(1, y);
    data->SetFloat(2, z);
    data->SetFlag(0, false);
    data->SetFlag(1, playerIssued);
    // The library's CommandPool::New 0x007468C0 takes the CSCommandHandler in ecx (its pool at +4, nextSequence +0x48).
    Command* cmd = reinterpret_cast<CommandPool*>(g_clientExoApp->aiMaster->commandHandler)->New();
    cmd->SetType(0x21);
    cmd->data = data;
    cmd->isStatic = 0;
    cmd->playerIssued = 1;
    AddCommand(cmd, 0, -1);
    return 1;
}
