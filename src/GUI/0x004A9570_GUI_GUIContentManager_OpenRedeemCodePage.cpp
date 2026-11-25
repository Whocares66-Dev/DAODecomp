#include <LocString.h>


class OnlineFeatures;

void __fastcall OpenWebPage(OnlineFeatures* self, ECBase::ECString url);

class OnlineFeatures {
public:
    ECBase::ECString GetOnlineToken();
};

#include "EclipseGame.h"


namespace GUI {
class GUIContentManager {
public:
    bool OpenRedeemCodePage();
};
}

// FUNCTION: 0x004A9570
bool GUI::GUIContentManager::OpenRedeemCodePage()
{
    ECBase::ECString title(*LocString(0x5b996).GetText());
    ECBase::ECString token(L"");
    if (EclipseGame::Get()) {
        token = EclipseGame::Get()->GetOnlineFeatures()->GetOnlineToken();
    }
    if (token.size() != 0) {
        title.append(ECBase::ECString(L"?token=") + token);
    }
    OpenWebPage(EclipseGame::Get()->GetOnlineFeatures(), title);
    return true;
}
