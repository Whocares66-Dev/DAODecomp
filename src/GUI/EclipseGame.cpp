#include "CClientExoApp.h"
#include "EclipseGame.h"
#include "AddInStatusMessage.h"
#include "AddInsManager.h"
#include "GUI/GUIContentManager.h"
#include "GUI/GUILogin.h"
#include "IGUISystem.h"
#include "OnlineFeatures.h"

extern CClientExoApp *g_clientExoApp;

// From
// src/GUI/0x00722AF0_GUI_GUIContentManager_HandleMessage_AddInStatusMessage.cpp
// FUNCTION: 0x00722AF0
bool GUI::GUIContentManager::HandleMessage_AddInStatusMessage(const AddInStatusMessage &message)
{
    EclipseGame::Get()->GetAddInManager()->IsEnabled((ECBase::ECString *)&message.name);
    return true;
}
