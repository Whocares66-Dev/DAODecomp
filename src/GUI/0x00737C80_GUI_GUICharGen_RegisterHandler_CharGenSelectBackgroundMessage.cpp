#include "GUI/IPaperdollLister.h"  // verified class header (tools/adopt.py)
#define Messages RegistryMessageSender
#include "MessageRegistry.h"  // verified class header (tools/adopt.py)
#undef Messages
#include "CharGenSelectBackgroundMessage.h"  // verified class header (tools/adopt.py)
// The shared handler header supplies callback declarations, not receiver layouts.
#define GUICharGen GUICharGenCallbacks
#define GUICharGenBase GUICharGenBaseCallbacks
#include "Messages/Private/MemberFunctionMessageHandler.h"  // verified class header (tools/adopt.py)
#undef GUICharGenBase
#undef GUICharGen

namespace GUI {
class GUIScene {
public:
    static void* GetClassInfo();
};
class GUICharGenBase : public GUIScene, public GUICharGenBaseCallbacks {
public:
    struct GetClassInfo { static unsigned s_guard; };
    static Messages::ClassInfo s_classInfo;
};
class __multiple_inheritance GUICharGen : public GUICharGenBase, public IPaperdollLister, public GUICharGenCallbacks {
public:
    struct GetClassInfo { static unsigned s_guard; };
    static Messages::ClassInfo s_classInfo;
    void RegisterHandler_CharGenSelectBackgroundMessage();
    bool HandleMessage_CharGenSelectBackgroundMessage(const CharGenSelectBackgroundMessage& msg);
};
}

extern unsigned DAT_00C1D264;
inline Messages::Private::MessageHandler::MessageHandler() {}
void* operator_new(unsigned int size);

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUICharGen,
    CharGenSelectBackgroundMessage, &GUI::GUICharGen::HandleMessage_CharGenSelectBackgroundMessage> BackgroundHandler;
template<> inline BackgroundHandler::MemberFunctionMessageHandler() {
    typedef bool (GUI::GUICharGen::*Callback)(const CharGenSelectBackgroundMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = &GUI::GUICharGen::HandleMessage_CharGenSelectBackgroundMessage;
}

// FUNCTION: 0x00737C80
void GUI::GUICharGen::RegisterHandler_CharGenSelectBackgroundMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<GUICharGen, CharGenSelectBackgroundMessage, &GUICharGen::HandleMessage_CharGenSelectBackgroundMessage> Handler;
    Handler* h = new Handler();

    if ((CharGenSelectBackgroundMessage::GetType::s_guard & 1) == 0) {
        CharGenSelectBackgroundMessage::GetType::s_guard |= 1;
        if ((DAT_00C1D264 & 1) == 0) {
            DAT_00C1D264 |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        CharGenSelectBackgroundMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((GUICharGen::GetClassInfo::s_guard & 1) == 0) {
        GUICharGen::GetClassInfo::s_guard |= 1;
        if ((GUICharGenBase::GetClassInfo::s_guard & 1) == 0) {
            GUICharGenBase::GetClassInfo::s_guard |= 1;
            GUICharGenBase::s_classInfo.parent = (Messages::ClassInfo*)GUIScene::GetClassInfo();
        }
        GUICharGen::s_classInfo.parent = &GUICharGenBase::s_classInfo;
    }
    reinterpret_cast<MessageRegistry*>(this)->Register(
        reinterpret_cast<unsigned int*>(&GUICharGen::s_classInfo),
        reinterpret_cast<unsigned int*>(&CharGenSelectBackgroundMessage::s_classInfo),
        reinterpret_cast<unsigned int>(h));
}
