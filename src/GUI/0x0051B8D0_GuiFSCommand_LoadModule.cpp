#include "GuiFSCommand.h"
#include "GuiMovie.h"
#include "PushGUIScreenMessage.h"
#include "EclipseGame.h"
#include "CClientExoApp.h"
#include "OnlineFeatures.h"
#include "AddInsManager.h"
#include "ECBase/ECString.h"

extern AddInsManager g_addInsManager;
extern CClientExoApp* g_clientExoApp;

#include "IGUISystem.h"
#include "MessageRegistry.h"

__forceinline bool IsAddInEnabled(const ECBase::ECString& name)
{
    return g_addInsManager.IsEnabled(const_cast<ECBase::ECString*>(&name));
}

__forceinline void SendOnlineTelemetryLiteral(unsigned int a, unsigned int b, const ECBase::ECString& s, bool d)
{
    EclipseGame::Get()->GetOnlineFeatures()->SendOnlineTelemetry(a, b, const_cast<ECBase::ECString*>(&s), d);
}

// FUNCTION: 0x0051B8D0
void GuiFSCommand::LoadModule(GuiMovie* movie, const char* text)
{
    if (movie && text && EclipseGame::Get()) {
        ECBase::ECString moduleName(text);
        ECBase::ECString screenName(movie->name);
        if (screenName.EqualsNoCase(L"startmenu2")) {
            if (moduleName.EqualsNoCase(L"single player") && IsAddInEnabled(L"DAO_PRC_EP_1")) {
                Messages::Send(&PushGUIScreenMessage(L"NewGame"), g_clientExoApp->GetGUISystem());
                return;
            }
            goto sendTelemetry;
        } else if (screenName.EqualsNoCase(L"ep1_NewGame")) {
        sendTelemetry:
            SendOnlineTelemetryLiteral('GAME', 'MCOP', text, false);
        }
    }
    g_clientExoApp->LoadModule(text, 0);
}
