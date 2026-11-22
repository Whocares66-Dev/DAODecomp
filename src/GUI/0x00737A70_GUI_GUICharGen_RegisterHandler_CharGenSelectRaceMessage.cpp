#include <string.h>
#include "GUI/IPaperdollLister.h"
#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages
#include "CharGenSelectRaceMessage.h"
#include "Messages/Private/MessageHandler.h"
// The shared handler header declares only callback overloads for these receivers.
#define GUICharGen GUICharGenCallbacks
#define GUICharGenBase GUICharGenBaseCallbacks
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef GUICharGenBase
#undef GUICharGen

inline Messages::Private::MessageHandler::MessageHandler() {}

extern unsigned int DAT_00C1D264;

namespace GUI {
class GUIScene {
public:
    static void* GetClassInfo();
};

class GUICharGenBase : public GUIScene {
public:
    static Messages::ClassInfo s_classInfo;
    struct GetClassInfo { static unsigned s_guard; };
};

class GUICharGen : public GUICharGenBase, public IPaperdollLister {
public:
    static Messages::ClassInfo s_classInfo;
    struct GetClassInfo { static unsigned s_guard; };
    bool HandleMessage_CharGenSelectRaceMessage(const CharGenSelectRaceMessage& message);
    void RegisterHandler_CharGenSelectRaceMessage();
};
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUICharGen, CharGenSelectRaceMessage,
    &GUI::GUICharGen::HandleMessage_CharGenSelectRaceMessage> Handler;

template<> inline Handler::MemberFunctionMessageHandler()
{
    bool (GUI::GUICharGen::*method)(const CharGenSelectRaceMessage&) = &GUI::GUICharGen::HandleMessage_CharGenSelectRaceMessage;
    memcpy(&handlerFn, &method, sizeof(method));
}

void* __cdecl operator_new(unsigned int size);
__forceinline void* operator new(unsigned int, void* p) { return p; }

// FUNCTION: 0x00737A70
void GUI::GUICharGen::RegisterHandler_CharGenSelectRaceMessage()
{
    Handler* h;
    void* mem = operator_new(0x10);
    if (mem != 0) {
        h = new (mem) Handler();
    } else {
        h = 0;
    }
    if ((CharGenSelectRaceMessage::GetType::s_guard & 1) == 0) {
        CharGenSelectRaceMessage::GetType::s_guard |= 1;
        if ((DAT_00C1D264 & 1) == 0) {
            DAT_00C1D264 |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        CharGenSelectRaceMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((GUICharGen::GetClassInfo::s_guard & 1) == 0) {
        GUICharGen::GetClassInfo::s_guard |= 1;
        if ((GUICharGenBase::GetClassInfo::s_guard & 1) == 0) {
            GUICharGenBase::GetClassInfo::s_guard |= 1;
            GUICharGenBase::s_classInfo.parent = (Messages::ClassInfo*)GUIScene::GetClassInfo();
        }
        GUICharGen::s_classInfo.parent = &GUICharGenBase::s_classInfo;
    }
    ((MessageRegistry*)this)->Register((unsigned int*)&GUICharGen::s_classInfo, (unsigned int*)&CharGenSelectRaceMessage::s_classInfo, (unsigned int)h);
}
