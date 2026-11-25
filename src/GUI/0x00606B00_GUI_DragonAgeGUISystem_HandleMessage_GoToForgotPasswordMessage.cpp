#include "GUI/DragonAgeGUISystem.h"
#define LOCSTRING_GETTEXT_REF
#include <LocString.h>


class OnlineFeatures {
public:
};

// the callee takes its object in ecx and 0x1c bytes of stack (the url)
void __fastcall OpenWebPage(OnlineFeatures* self, ECBase::ECString url);

#include "EclipseGame.h"




// FUNCTION: 0x00606B00
bool GUI::DragonAgeGUISystem::HandleMessage_GoToForgotPasswordMessage(const ::GUI::GoToForgotPasswordMessage& message)
{
    ECBase::ECString text(LocString(0x61bbd).GetText());
    if (EclipseGame::Get() != 0) {
        OpenWebPage(EclipseGame::Get()->GetOnlineFeatures(), ECBase::ECString(text));
    }
    return true;
}
