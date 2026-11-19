#define STDWSTRING_GS_BUFFER
#include <LocString.h>


class OnlineFeatures;

void __fastcall OpenWebPage(OnlineFeatures* self, std::wstring url);

class OnlineFeatures {
public:
    std::wstring GetOnlineToken();
};

class EclipseGame {
public:
    static EclipseGame* Get();
    OnlineFeatures* GetOnlineFeatures();
};

namespace GUI {
class GUIContentManager {
public:
    bool OpenRedeemCodePage();
};
}

// FUNCTION: 0x004A9570
bool GUI::GUIContentManager::OpenRedeemCodePage()
{
    std::wstring title(*LocString(0x5b996).GetText());
    std::wstring token(L"");
    if (EclipseGame::Get()) {
        token = EclipseGame::Get()->GetOnlineFeatures()->GetOnlineToken();
    }
    if (token.size != 0) {
        title.append(std::wstring(L"?token=") + token);
    }
    OpenWebPage(EclipseGame::Get()->GetOnlineFeatures(), title);
    return true;
}
