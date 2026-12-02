#include "CClientExoApp.h"
#include "EclipseGame.h"
#include "AddInStatusMessage.h"
#include "AddInsManager.h"
#include "GUI/GUIContentManager.h"
#include "GUI/GUILogin.h"
#include "IGUISystem.h"
#include "OnlineFeatures.h"

extern CClientExoApp *g_clientExoApp;

// From src/GUI/0x0061B050_GUI_GUILogin_HandleMessage_DoCancelLoginMessage.cpp
// FUNCTION: 0x0061B050
bool GUI::GUILogin::HandleMessage_DoCancelLoginMessage(void *message)
{
    if (!flag308)
    {
        EclipseGame::Get()->GetOnlineFeatures()->LogoutByPlayer();
    }
    else
    {
        EclipseGame::Get()->GetOnlineFeatures()->CancelLogin();
        flag309 = false;
    }
    if (g_clientExoApp != 0)
    {
        IGUISystem *gs = g_clientExoApp->guiSystem;
        if (gs != 0)
        {
            gs->CloseScene(0x31);
        }
    }
    OnlineFeatures *f = EclipseGame::Get()->GetOnlineFeatures();
    if (f->prcRebootFlag != 0)
    {
        EclipseGame::Get()->GetOnlineFeatures()->SetPrcRebootFlag(0);
    }
    return true;
}

// From
// src/GUI/0x00722AF0_GUI_GUIContentManager_HandleMessage_AddInStatusMessage.cpp
// FUNCTION: 0x00722AF0
bool GUI::GUIContentManager::HandleMessage_AddInStatusMessage(const AddInStatusMessage &message)
{
    EclipseGame::Get()->GetAddInManager()->IsEnabled((ECBase::ECString *)&message.name);
    return true;
}
