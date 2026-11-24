#define LOCSTRING_GETTEXT_REF
#include <LocString.h>


class OnlineFeatures {
public:
};

// the callee takes its object in ecx and 0x1c bytes of stack (the url)
void __fastcall OpenWebPage(OnlineFeatures* self, ECBase::ECString url);

class EclipseGame {
public:
    static EclipseGame* Get();
    OnlineFeatures* GetOnlineFeatures();
};

namespace GUI {
class DragonAgeGUISystem {
public:
    bool HandleMessage_GoToForgotPasswordMessage(void* message);
};
}

// FUNCTION: 0x00606B00
bool GUI::DragonAgeGUISystem::HandleMessage_GoToForgotPasswordMessage(void* message)
{
    ECBase::ECString text(LocString(0x61bbd).GetText());
    if (EclipseGame::Get() != 0) {
        OpenWebPage(EclipseGame::Get()->GetOnlineFeatures(), ECBase::ECString(text));
    }
    return true;
}
