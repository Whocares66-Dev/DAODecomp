#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
void* operator_new(unsigned int size);

namespace Messages {

}

namespace Messages {
class Message {
public:
    struct ClassNode {
        int unk0;
        void* parent;
    };
    static ClassNode s_classInfo;
};

namespace Private {
class MessageHandler {
public:
    virtual ~MessageHandler() {}
};

template<class T, class M, bool (T::*F)(const M&)>
class MemberFunctionMessageHandler : public MessageHandler {
public:
    MemberFunctionMessageHandler() { fn = F; }
    bool (T::*fn)(const M&);
};
}
}

class SetItemListFilterMessage {
public:
    struct ClassNode {
        int unk0;
        void* parent;
    };
    static ClassNode s_classInfo;
    __forceinline static void* GetType();
};

namespace GUI {
class GUIScene {
public:
    static void* GetClassInfo();
};

class GUIStore : public GUIScene, public Messages::Observer {
public:
    struct ClassNode {
        int unk0;
        void* parent;
    };
    static ClassNode s_classInfo;
    __forceinline void* GetClassInfo();
    bool HandleMessage_SetItemListFilterMessage(const SetItemListFilterMessage& message);
    void RegisterHandler_SetItemListFilterMessage();
};
}

class MessageRegistry {
public:
    void Register(void* owner, void* msgClass, void* handler);
};

SetItemListFilterMessage::ClassNode SetItemListFilterMessage::s_classInfo;
GUI::GUIStore::ClassNode GUI::GUIStore::s_classInfo;

__forceinline void* SetItemListFilterMessage::GetType()
{
    static unsigned s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

__forceinline void* GUI::GUIStore::GetClassInfo()
{
    static unsigned s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        s_classInfo.parent = GUI::GUIScene::GetClassInfo();
    }
    return &s_classInfo;
}

// FUNCTION: 0x00729C40
void GUI::GUIStore::RegisterHandler_SetItemListFilterMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIStore, SetItemListFilterMessage, &GUI::GUIStore::HandleMessage_SetItemListFilterMessage> HandlerT;
    HandlerT* h;
    void* p = operator_new(0x10);
    if (p != 0) {
        ((HandlerT*)p)->HandlerT::MemberFunctionMessageHandler();
        h = (HandlerT*)p;
    } else {
        h = 0;
    }
    SetItemListFilterMessage::GetType();
    GetClassInfo();
    ((MessageRegistry*)this)->Register(&GUI::GUIStore::s_classInfo, &SetItemListFilterMessage::s_classInfo, h);
}
