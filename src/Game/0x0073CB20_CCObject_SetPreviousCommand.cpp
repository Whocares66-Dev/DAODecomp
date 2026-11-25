#include "CClientExoApp.h"
#include "AIMaster.h"
#include "CSCommandHandler.h"
#include "CCObject.h"

// FUNCTION: 0x0073CB20
void CCObject::SetPreviousCommand(void* command)
{
    if (previousCommand != 0) {
        g_clientExoApp->aiMaster->commandHandler->pool.Release((unsigned int*)&previousCommand);
        previousCommand = (Command*)command;
        return;
    }
    previousCommand = (Command*)command;
}
