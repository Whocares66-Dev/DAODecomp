#include "GUI/GUIJournal.h"
#include "GUI/DragonAgeGUISystem.h"
#include "GUI/GoToJournalPRCTabMessage.h"
#include "SetFullScreenGUIMessage.h"
#include "MessageRegistry.h"

// FUNCTION: 0x006069C0
bool GUI::DragonAgeGUISystem::HandleMessage_GoToJournalPRCTabMessage(const ::GUI::GoToJournalPRCTabMessage& message)
{
    GUIJournal* journal = static_cast<GUIJournal*>(Scene(9));
    if (journal != 0) {
        journal->GoToJournalPRCTab(message.name);
    }
    Messages::Send(&SetFullScreenGUIMessage(L"Journal"), this);
    return true;
}
