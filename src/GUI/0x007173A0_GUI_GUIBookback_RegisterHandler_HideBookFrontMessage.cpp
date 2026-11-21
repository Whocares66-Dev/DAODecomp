// Candidate for 0x007173A0 GUI::GUIBookback::RegisterHandler_HideBookFrontMessage.

#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
void* __cdecl operator_new(unsigned int size);
__forceinline void* operator new(unsigned int, void* p) { return p; }

struct ClassInfo {
    int unk0;
    ClassInfo* parent;
};

namespace Messages {
class MessageRegistry {
public:
    void Register(ClassInfo* ownerInfo, ClassInfo* msgInfo, void* handler);
};

namespace Private {
class MessageHandler {
public:
    virtual ~MessageHandler();
    virtual bool Handle(void* message) = 0;
    int unk4;
};

template <class C, class M, bool (C::*F)(void*)>
class MemberFunctionMessageHandler : public MessageHandler {
public:
    MemberFunctionMessageHandler() : fn(F) {}
    virtual bool Handle(void* message);
    bool (C::*fn)(void*);
};
}
}

namespace Messages {


class Message {
public:
    static ClassInfo s_classInfo;
};
}

namespace GUI {
class GUIScene {
public:
    static void* GetClassInfo();
};

class GUIBookback : public GUI::GUIScene, public Messages::Observer {
public:
    bool HandleMessage_HideBookFrontMessage(void* message);
    static ClassInfo s_classInfo;
    void RegisterHandler_HideBookFrontMessage();
    struct GetClassInfo {
        static unsigned int s_guard;
    };
};
}

class HideBookFrontMessage {
public:
    struct GetType {
        static unsigned int s_guard;
    };
    static ClassInfo s_classInfo;
};

// FUNCTION: 0x007173A0
void GUI::GUIBookback::RegisterHandler_HideBookFrontMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIBookback, HideBookFrontMessage, &GUI::GUIBookback::HandleMessage_HideBookFrontMessage> H;
    H* handler;
    H* h = (H*)operator_new(0x10);
    if (h != 0) {
        new (h) H();
        handler = h;
    } else {
        handler = 0;
    }
    if ((HideBookFrontMessage::GetType::s_guard & 1) == 0) {
        HideBookFrontMessage::GetType::s_guard |= 1;
        HideBookFrontMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    if ((GUI::GUIBookback::GetClassInfo::s_guard & 1) == 0) {
        GUI::GUIBookback::GetClassInfo::s_guard |= 1;
        GUI::GUIBookback::s_classInfo.parent = (ClassInfo*)GUI::GUIScene::GetClassInfo();
    }
    Messages::MessageRegistry* reg = (Messages::MessageRegistry*)this;
    reg->Register(&GUI::GUIBookback::s_classInfo, &HideBookFrontMessage::s_classInfo, handler);
}
