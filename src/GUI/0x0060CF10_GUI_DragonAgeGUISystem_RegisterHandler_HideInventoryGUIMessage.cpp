#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
namespace Messages {
struct ClassInfo {
    void* name;
    ClassInfo* parent;
};
class Message {
public:
    static ClassInfo s_classInfo;
};

namespace Private {
class MessageHandler {
public:
    virtual ~MessageHandler() {
    }
    int unk4;
};

template<class T>
class MemberFunctionMessageHandler : public MessageHandler {
public:
    MemberFunctionMessageHandler(bool (T::*f)(void*)) {
        fn = f;
    }
    bool (T::*fn)(void*);
};
}
}

namespace Messages {
class MessageReceiver {
public:
    virtual void* GetClassInfo();
};

class MessageObserver : public MessageReceiver, public Observer {
};
}

namespace SmartData {
class SmartObject : public Messages::MessageObserver {
};
}

class MessageRegistry {
public:
    void Register(void* cls, void* msgCls, void* handler);
};

class IGUISystem : public SmartData::SmartObject {
public:
    static Messages::ClassInfo* StaticClassIdPtr();
};

namespace GUI {
class HideInventoryGUIMessage {
public:
    static Messages::ClassInfo s_classInfo;
    static void* GetType() {
        static unsigned int s_guard;
        if ((s_guard & 1) == 0) {
            s_guard = s_guard | 1;
            s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        return &s_classInfo;
    }
};

class GUISystem : public IGUISystem {
public:
    virtual void* GetClassInfo() {
        static unsigned int s_guard;
        if ((s_guard & 1) == 0) {
            s_guard = s_guard | 1;
            s_classInfo.parent = IGUISystem::StaticClassIdPtr();
        }
        return &s_classInfo;
    }
    static Messages::ClassInfo s_classInfo;
};

class DragonAgeGUISystem : public GUISystem {
public:
    virtual void* GetClassInfo() {
        static unsigned int s_guard;
        if ((s_guard & 1) == 0) {
            s_guard = s_guard | 1;
            GUISystem::GetClassInfo();
            s_classInfo.parent = &GUISystem::s_classInfo;
        }
        return &s_classInfo;
    }
    bool HandleMessage_HideInventoryGUIMessage(void* message);
    void RegisterHandler_HideInventoryGUIMessage();
    static Messages::ClassInfo s_classInfo;
};
}

// FUNCTION: 0x0060CF10
void GUI::DragonAgeGUISystem::RegisterHandler_HideInventoryGUIMessage()
{
    MessageRegistry* reg = (MessageRegistry*)this;
    Messages::Private::MemberFunctionMessageHandler<DragonAgeGUISystem>* h =
        new Messages::Private::MemberFunctionMessageHandler<DragonAgeGUISystem>(&DragonAgeGUISystem::HandleMessage_HideInventoryGUIMessage);
    reg->Register(DragonAgeGUISystem::GetClassInfo(), HideInventoryGUIMessage::GetType(), h);
}
