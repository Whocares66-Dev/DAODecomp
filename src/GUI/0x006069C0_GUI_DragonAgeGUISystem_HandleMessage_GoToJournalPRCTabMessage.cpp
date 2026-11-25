#include "GUI/DragonAgeGUISystem.h"
#include "SetFullScreenGUIMessage.h"  // verified class header (tools/adopt.py)

__forceinline void* operator new(unsigned int, void* storage, int) { return storage; }

template<class T> class LocalObject {
    int storage[sizeof(T) / sizeof(int)];
public:
    template<class A> __forceinline LocalObject(const A& arg) { new (storage, 0) T(arg); }
    __forceinline ~LocalObject() { get().T::~T(); }
    __forceinline T& get() { return *reinterpret_cast<T*>(storage); }
};
namespace Messages {
bool Send(void* param_1, void* param_2);
}

namespace GUI {
class GUIJournal {
public:
    void GoToJournalPRCTab(void* contentId);
};

}

// FUNCTION: 0x006069C0
bool GUI::DragonAgeGUISystem::HandleMessage_GoToJournalPRCTabMessage(const ::GUI::GoToJournalPRCTabMessage& message_)
{
    void* message = (void*)&message_;
    GUI::GUIJournal* journal = (GUI::GUIJournal*)Scene(9);
    if (journal != 0) {
        journal->GoToJournalPRCTab((char*)message + 4);
    }
    LocalObject<ECBase::ECString> name(L"Journal");
    {
        Messages::Send(&SetFullScreenGUIMessage(name.get()), this);
    }
    return true;
}
