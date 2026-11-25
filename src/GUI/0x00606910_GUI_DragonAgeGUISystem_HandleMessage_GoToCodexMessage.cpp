#include "GUI/GUIJournal.h"
#include "GUI/DragonAgeGUISystem.h"
#include "GUI/GoToCodexMessage.h"
#include "SetFullScreenGUIMessage.h"
#include "MessageRegistry.h"

// FUNCTION: 0x00606910
bool GUI::DragonAgeGUISystem::HandleMessage_GoToCodexMessage(const ::GUI::GoToCodexMessage& message)
{
    GUIJournal* journal = static_cast<GUIJournal*>(Scene(9));
    if (journal != 0) {
        journal->GoToCodex(message.text);
    }
    Messages::Send(&SetFullScreenGUIMessage(L"Journal"), this);
    return true;
}
