#include "Messages/Observer.h"
// The registry has an independent container declaration and global send facade.
#define std RegistryContainers
#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages
#undef std
#include "FadeCompleteMessage.h"
// Import the callback-only receiver separately from its full local layout.
#define GUIFadeToBlackLoading GUIFadeToBlackLoadingCallbacks
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef GUIFadeToBlackLoading

namespace GUI {
class GUIScene {
public:
    static void* GetClassInfo();
};
class GUIFadeToBlackLoading : public GUIScene, public Messages::Observer {
public:
    struct ClassNode { int unk0; void* parent; };
    static ClassNode s_classInfo;
    struct GetClassInfo { static unsigned s_guard; };
    bool HandleMessage_FadeCompleteMessage(const FadeCompleteMessage& message);
    void RegisterHandler_FadeCompleteMessage();
};
}
GUI::GUIFadeToBlackLoading::ClassNode GUI::GUIFadeToBlackLoading::s_classInfo;
unsigned GUI::GUIFadeToBlackLoading::GetClassInfo::s_guard;
// The verified GameMessage declaration omits its inline type guard.
extern unsigned DAT_00C1D264;
inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIFadeToBlackLoading,
    FadeCompleteMessage, &GUI::GUIFadeToBlackLoading::HandleMessage_FadeCompleteMessage> FadeHandler;
template<> inline FadeHandler::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUIFadeToBlackLoading::*Callback)(const FadeCompleteMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = &GUI::GUIFadeToBlackLoading::HandleMessage_FadeCompleteMessage;
}

// FUNCTION: 0x007287C0
void GUI::GUIFadeToBlackLoading::RegisterHandler_FadeCompleteMessage()
{
    FadeHandler* h = new FadeHandler;
    if ((FadeCompleteMessage::GetType::s_guard & 1) == 0) {
        FadeCompleteMessage::GetType::s_guard = FadeCompleteMessage::GetType::s_guard | 1;
        if ((DAT_00C1D264 & 1) == 0) {
            DAT_00C1D264 = DAT_00C1D264 | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        FadeCompleteMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((GUI::GUIFadeToBlackLoading::GetClassInfo::s_guard & 1) == 0) {
        GUI::GUIFadeToBlackLoading::GetClassInfo::s_guard = GUI::GUIFadeToBlackLoading::GetClassInfo::s_guard | 1;
        GUI::GUIFadeToBlackLoading::s_classInfo.parent = GUI::GUIScene::GetClassInfo();
    }
    ((MessageRegistry*)this)->Register(reinterpret_cast<unsigned int*>(&GUI::GUIFadeToBlackLoading::s_classInfo), reinterpret_cast<unsigned int*>(&FadeCompleteMessage::s_classInfo), reinterpret_cast<unsigned int>(h));
}
