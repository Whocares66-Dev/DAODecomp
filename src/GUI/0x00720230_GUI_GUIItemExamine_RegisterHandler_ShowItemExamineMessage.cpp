#define wstring ObserverSDKWString
#include <vector>
#undef wstring
#include "Messages/Observer.h"
#define std RegistryContainers
#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages
#undef std
#include "ShowItemExamineMessage.h"
#define GUIItemExamine GUIItemExamineCallbacks
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef GUIItemExamine
#include "Messages/Private/MessageHandler.h"

namespace GUI {
class GUIScene {
public:
    static void* GetClassInfo();
};
class GUIItemExamine : public GUIScene, public Messages::Observer {
public:
    static Messages::ClassInfo s_classInfo;
    struct GetClassInfo { static unsigned s_guard; };
    bool HandleMessage_ShowItemExamineMessage(const ShowItemExamineMessage& message);
    void RegisterHandler_ShowItemExamineMessage();
};
}
inline Messages::Private::MessageHandler::MessageHandler() {}
void* operator_new(unsigned int size);
typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIItemExamine,
    ShowItemExamineMessage, &GUI::GUIItemExamine::HandleMessage_ShowItemExamineMessage> ExamineHandler;
template<> inline ExamineHandler::MemberFunctionMessageHandler() {}
__forceinline ExamineHandler* ConstructHandler(ExamineHandler* h,
    bool (GUI::GUIItemExamine::*callback)(const ShowItemExamineMessage&)) {
    h->ExamineHandler::MemberFunctionMessageHandler();
    *reinterpret_cast<bool (GUI::GUIItemExamine::**)(const ShowItemExamineMessage&)>(&h->handlerFn) = callback;
    return h;
}

// FUNCTION: 0x00720230
void GUI::GUIItemExamine::RegisterHandler_ShowItemExamineMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<GUIItemExamine,
        ShowItemExamineMessage, &GUIItemExamine::HandleMessage_ShowItemExamineMessage> Handler;
    void* memory = operator_new(sizeof(Handler));
    Handler* h;
    if (memory) {
        h = ConstructHandler(static_cast<Handler*>(memory), &GUIItemExamine::HandleMessage_ShowItemExamineMessage);
    } else {
        h = 0;
    }
    if ((ShowItemExamineMessage::GetType::s_guard & 1) == 0) {
        ShowItemExamineMessage::GetType::s_guard |= 1;
        ShowItemExamineMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    if ((GetClassInfo::s_guard & 1) == 0) {
        GetClassInfo::s_guard |= 1;
        s_classInfo.parent = static_cast<Messages::ClassInfo*>(GUIScene::GetClassInfo());
    }
    MessageRegistry* reg = (MessageRegistry*)this;
    reg->Register(reinterpret_cast<unsigned int*>(&s_classInfo),
        reinterpret_cast<unsigned int*>(&ShowItemExamineMessage::s_classInfo), reinterpret_cast<unsigned int>(h));
}

