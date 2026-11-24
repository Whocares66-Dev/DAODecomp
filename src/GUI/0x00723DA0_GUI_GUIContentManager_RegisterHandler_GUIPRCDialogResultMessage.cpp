#include "Messages/MessageReceiver.h"
// Observer's legacy vector declaration is independent of the registry vector.
#include <vector>
namespace ObserverStd { using std::vector; using std::allocator; }
#define std ObserverStd
#include "Messages/Observer.h"
#undef std
#include "GUIPRCDialogResultMessage.h"
#include "Messages/Private/MessageHandler.h"
#include "MessageRegistry.h"
// Keep the header's receiver overload declarations as an empty interface base.
#define GUIContentManager GUIContentManagerReceiver
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef GUIContentManager
#undef GetClassInfo

namespace GUI {
class GUIScene {
public:
    static void* GetClassInfo();
};
class GUIContentManager : public Messages::MessageReceiver, public Messages::Observer, public GUIContentManagerReceiver {
public:
    static Messages::ClassInfo s_classInfo;
    struct GetClassInfo { static int s_guard; };
    bool HandleMessage_GUIPRCDialogResultMessage(const GUIPRCDialogResultMessage& msg);
    void RegisterHandler_GUIPRCDialogResultMessage();
};
}

inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIContentManagerReceiver,
    GUIPRCDialogResultMessage, &GUI::GUIContentManagerReceiver::HandleMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler() {
    typedef bool (GUI::GUIContentManager::*Fn)(const GUIPRCDialogResultMessage&);
    Fn fn = &GUI::GUIContentManager::HandleMessage_GUIPRCDialogResultMessage;
    *(Fn*)&handlerFn = fn;
}
Messages::ClassInfo Messages::Message::s_classInfo;
Messages::ClassInfo GUIPRCDialogResultMessage::s_classInfo;
Messages::ClassInfo GUI::GUIContentManager::s_classInfo;
unsigned int GUIPRCDialogResultMessage::GetType::s_guard;
int GUI::GUIContentManager::GetClassInfo::s_guard;

// FUNCTION: 0x00723DA0
void GUI::GUIContentManager::RegisterHandler_GUIPRCDialogResultMessage()
{
    void* h = new Handler;
    if ((GUIPRCDialogResultMessage::GetType::s_guard & 1) == 0) {
        GUIPRCDialogResultMessage::GetType::s_guard = GUIPRCDialogResultMessage::GetType::s_guard | 1;
        GUIPRCDialogResultMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    if ((GetClassInfo::s_guard & 1) == 0) {
        GetClassInfo::s_guard = GetClassInfo::s_guard | 1;
        s_classInfo.parent = (Messages::ClassInfo*)GUI::GUIScene::GetClassInfo();
    }
    MessageRegistry* self = (MessageRegistry*)this;
    self->Register((unsigned int*)&s_classInfo, (unsigned int*)&GUIPRCDialogResultMessage::s_classInfo, (unsigned int)h);
}
