// Candidate for 0x00613820 GUI::DragonAgeGUISystem::RegisterHandler_DisplayLastFullScreenGUIMessage.
#pragma pointers_to_members(multiple_inheritance)

void* operator new(unsigned int size);
__forceinline void* operator new(unsigned int, void* p) { return p; }

namespace Messages {
struct ClassInfo {
    int unk0;
    const ClassInfo* parent;
};

class MessageRegistry {
public:
    void Register(ClassInfo* ownerInfo, ClassInfo* messageInfo, void* handler);
};

class Message {
public:
    static ClassInfo s_classInfo;
};

class GameMessage {
public:
    static ClassInfo s_classInfo;
};

namespace Private {
template<class T, class M, bool (T::*F)(void*)>
class MemberFunctionMessageHandler {
public:
    MemberFunctionMessageHandler(bool (T::*f)(void*)) { fn = f; }
    virtual ~MemberFunctionMessageHandler() {}
    virtual bool Handle(void* message);
    bool (T::*fn)(void*);
};
}
}

class DisplayLastFullScreenGUIMessage {
public:
    static Messages::ClassInfo s_classInfo;
};

class IGUISystem {
public:
    static void* StaticClassIdPtr();
};

namespace GUI {
class GUISystem {
public:
    static Messages::ClassInfo s_classInfo;
};

class DragonAgeGUISystemSecondBase {
public:
    int unk0;
};

class DragonAgeGUISystem : public GUISystem, public DragonAgeGUISystemSecondBase {
public:
    static Messages::ClassInfo s_classInfo;
    bool HandleMessage_DisplayLastFullScreenGUIMessage(void* message);
    void RegisterHandler_DisplayLastFullScreenGUIMessage();
};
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
        h = new (mem) Handler(&GUI::DragonAgeGUISystem::HandleMessage_DisplayLastFullScreenGUIMessage);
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
            GUI::GUISystem::s_classInfo.parent = (const Messages::ClassInfo*)IGUISystem::StaticClassIdPtr();
        }
        GUI::DragonAgeGUISystem::s_classInfo.parent = &GUI::GUISystem::s_classInfo;
    }
    ((Messages::MessageRegistry*)this)->Register(&GUI::DragonAgeGUISystem::s_classInfo, &DisplayLastFullScreenGUIMessage::s_classInfo, h);
}
