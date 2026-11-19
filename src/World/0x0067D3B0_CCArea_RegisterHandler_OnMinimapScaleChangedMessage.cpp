void* __cdecl operator_new(unsigned int size);

class CGameObject {
public:
    virtual ~CGameObject() {}
    int pad0[4];
};

class CResARE {
public:
    virtual ~CResARE() {}
    int pad0[4];
};

namespace Messages {
class Message {
public:
    struct ClassInfo { int unk00; void* parent; int unk08[2]; };
    static ClassInfo s_classInfo;
};

class MessageRegistry {
public:
    void Register(void* ci, void* classInfo, void* handler);
};

namespace Private {
class MessageHandler {
public:
    virtual ~MessageHandler() {}
    virtual void Handle_CCAreaReceiver(void* message);
};

template<class T, class M>
class MemberFunctionMessageHandler : public MessageHandler {
public:
    MemberFunctionMessageHandler(bool (T::*f)(const void*)) : fn(f) {}
    bool (T::*fn)(const void*);
};
}
}

class OnMinimapScaleChangedMessage {
public:
    struct ClassInfo { int unk00; void* parent; int unk08[2]; };
    static ClassInfo s_classInfo;
    struct GetType { static unsigned int s_guard; };
};

class CCArea : public CGameObject, public CResARE {
public:
    static void* GetClassInfo();
    bool HandleMessage_OnMinimapScaleChangedMessage(const void* msg);
    void RegisterHandler_OnMinimapScaleChangedMessage();
};

// FUNCTION: 0x0067D3B0
void CCArea::RegisterHandler_OnMinimapScaleChangedMessage()
{
    Messages::Private::MemberFunctionMessageHandler<CCArea, OnMinimapScaleChangedMessage>* h =
        new Messages::Private::MemberFunctionMessageHandler<CCArea, OnMinimapScaleChangedMessage>(&CCArea::HandleMessage_OnMinimapScaleChangedMessage);
    if ((OnMinimapScaleChangedMessage::GetType::s_guard & 1) == 0) {
        OnMinimapScaleChangedMessage::GetType::s_guard |= 1;
        OnMinimapScaleChangedMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    reinterpret_cast<Messages::MessageRegistry*>(this)->Register(GetClassInfo(), &OnMinimapScaleChangedMessage::s_classInfo, h);
}
