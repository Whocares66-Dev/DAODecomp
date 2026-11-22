// Candidate for 0x00613820 GUI::DragonAgeGUISystem::RegisterHandler_DisplayLastFullScreenGUIMessage.
#include "DisplayLastFullScreenGUIMessage.h"  // verified class header (tools/adopt.py)
#define DragonAgeGUISystem DragonAgeGUISystemCallbacks
#define GUISystem GUISystemCallbacks
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef GUISystem
#undef DragonAgeGUISystem
#pragma pointers_to_members(multiple_inheritance)

void* operator new(unsigned int size);
__forceinline void* operator new(unsigned int, void* p) { return p; }

namespace Messages {
class MessageRegistry {
public:
    void Register(ClassInfo* ownerInfo, ClassInfo* messageInfo, void* handler);
};

}

class IGUISystem {
public:
    static void* StaticClassIdPtr();
};

namespace GUI {
class GUISystem : public GUISystemCallbacks {
public:
    static Messages::ClassInfo s_classInfo;
};

class DragonAgeGUISystemSecondBase {
public:
    int unk0;
};

class DragonAgeGUISystem : public GUISystem, public DragonAgeGUISystemSecondBase, public DragonAgeGUISystemCallbacks {
public:
    static Messages::ClassInfo s_classInfo;
    bool HandleMessage_DisplayLastFullScreenGUIMessage(const DisplayLastFullScreenGUIMessage& message);
    void RegisterHandler_DisplayLastFullScreenGUIMessage();
};
}

inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, DisplayLastFullScreenGUIMessage, &GUI::DragonAgeGUISystem::HandleMessage_DisplayLastFullScreenGUIMessage> DisplayHandler;
template<> inline DisplayHandler::MemberFunctionMessageHandler() {
    bool (GUI::DragonAgeGUISystem::*callback)(const DisplayLastFullScreenGUIMessage&) =
        &GUI::DragonAgeGUISystem::HandleMessage_DisplayLastFullScreenGUIMessage;
    *reinterpret_cast<bool (GUI::DragonAgeGUISystem::**)(const DisplayLastFullScreenGUIMessage&)>(&handlerFn) = callback;
}

extern unsigned DAT_00C331C8;
extern unsigned DAT_00C1D264;
extern unsigned DAT_00C31624;
extern unsigned DAT_00C335E0;

// FUNCTION: 0x00613820
void GUI::DragonAgeGUISystem::RegisterHandler_DisplayLastFullScreenGUIMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, DisplayLastFullScreenGUIMessage, &GUI::DragonAgeGUISystem::HandleMessage_DisplayLastFullScreenGUIMessage> Handler;
    void* mem = operator new(0x10);
    Handler* h;
    if (mem != 0) {
        h = new (mem) Handler();
    } else {
        h = 0;
    }

    if ((DAT_00C331C8 & 1) == 0) {
        DAT_00C331C8 |= 1;
        if ((DAT_00C1D264 & 1) == 0) {
            DAT_00C1D264 |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        DisplayLastFullScreenGUIMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((DAT_00C335E0 & 1) == 0) {
        DAT_00C335E0 |= 1;
        if ((DAT_00C31624 & 1) == 0) {
            DAT_00C31624 |= 1;
            GUI::GUISystem::s_classInfo.parent = (Messages::ClassInfo*)IGUISystem::StaticClassIdPtr();
        }
        GUI::DragonAgeGUISystem::s_classInfo.parent = &GUI::GUISystem::s_classInfo;
    }
    ((Messages::MessageRegistry*)this)->Register(&GUI::DragonAgeGUISystem::s_classInfo, &DisplayLastFullScreenGUIMessage::s_classInfo, h);
}
