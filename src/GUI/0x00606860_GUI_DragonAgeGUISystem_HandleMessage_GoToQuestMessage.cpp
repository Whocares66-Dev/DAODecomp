#include "GUI/DragonAgeGUISystem.h"
#include "GUI/GoToQuestMessage.h"
#include "GUI/GUIJournal.h"
#include "SetFullScreenGUIMessage.h"

namespace Messages {
bool Send(const Messages::Message& message, void* target);  // 0x004D20C0
}

// FUNCTION: 0x00606860
bool GUI::DragonAgeGUISystem::HandleMessage_GoToQuestMessage(const ::GUI::GoToQuestMessage& message)
{
    GUIJournal* journal = static_cast<GUIJournal*>(Scene(9));
    if (journal != 0) {
        journal->GoToQuest(message.text, message.flag);
    }
    Messages::Send(SetFullScreenGUIMessage(L"Journal"), this);
    return true;
}
