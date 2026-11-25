#include "GUI/DragonAgeGUISystem.h"
#include "SetFullScreenGUIMessage.h"

namespace Messages {
bool Send(void* param_1, void* param_2);
}

// Integer storage keeps VC8 from adding a buffer cookie for the header's opaque bytes.
class JournalName {
    int storage[sizeof(ECBase::ECString) / sizeof(int)];
public:
    __forceinline JournalName(const wchar_t* text) {
        ((ECBase::ECString*)storage)->ECBase::ECString::ECString(text);
    }
    __forceinline ~JournalName() {
        ((ECBase::ECString*)storage)->ECBase::ECString::~ECString();
    }
    __forceinline const ECBase::ECString& Get() const {
        return *(const ECBase::ECString*)storage;
    }
};
namespace GUI {
class GUIJournal {
public:
    void GoToQuest(void* quest, unsigned char completed);
};

}

// FUNCTION: 0x00606860
bool GUI::DragonAgeGUISystem::HandleMessage_GoToQuestMessage(const ::GUI::GoToQuestMessage& message_)
{
    void* message = (void*)&message_;
    GUIJournal* journal = (GUIJournal*)Scene(9);
    if (journal != 0) {
        journal->GoToQuest((char*)message + 4, *((unsigned char*)message + 0x20));
    }
    JournalName name(L"Journal");
    {
        Messages::Send(&SetFullScreenGUIMessage(name.Get()), this);
    }
    return true;
}
