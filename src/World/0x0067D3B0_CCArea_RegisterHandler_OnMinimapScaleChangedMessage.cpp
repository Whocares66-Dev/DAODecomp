#include "CGameObject.h"  // verified class header (tools/adopt.py)
#include "OnMinimapScaleChangedMessage.h"  // verified class header (tools/adopt.py)
void* __cdecl operator_new(unsigned int size);



class CResARE {
public:
    virtual ~CResARE() {}
    int pad0[4];
};

namespace Messages {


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
