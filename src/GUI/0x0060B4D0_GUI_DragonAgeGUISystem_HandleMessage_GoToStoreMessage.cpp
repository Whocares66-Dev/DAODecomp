#include "ECBase/ECString.h"
#define LOCSTRING_GETTEXT_REF
#include "LocString.h"
class OnlineFeatures { public: void SendOnlineTelemetry(unsigned int, unsigned int, const ECBase::ECString&, int); ECBase::ECString GetOnlineToken(); };
class EclipseGame { public: static EclipseGame* Get(); OnlineFeatures* GetOnlineFeatures(); };
void __fastcall OpenWebPage(OnlineFeatures*, ECBase::ECString);
namespace GUI { class DragonAgeGUISystem { public: bool HandleMessage_GoToStoreMessage(void*); }; }
// FUNCTION: 0x0060B4D0
bool GUI::DragonAgeGUISystem::HandleMessage_GoToStoreMessage(void* message) {
    ECBase::ECString text(LocString(0x5b995).GetText());
    if (EclipseGame::Get()) {
        EclipseGame::Get()->GetOnlineFeatures()->SendOnlineTelemetry(0x47414d45, 0x50535452, L"", 0);
    }
    ECBase::ECString token(L"");
    if (EclipseGame::Get())
        token = EclipseGame::Get()->GetOnlineFeatures()->GetOnlineToken();
    if (token.size()) {
        text.append(ECBase::ECString(L"?token=") + token);
    }
    OpenWebPage(EclipseGame::Get()->GetOnlineFeatures(), ECBase::ECString(text));
    return true;
}
