// Candidate for 0x007379C0 GUI::GUICharGen::RegisterHandler_CharGenSelectGenderMessage
#include "GUI/IPaperdollLister.h"  // verified class header (tools/adopt.py)
#include "CharGenSelectGenderMessage.h"  // verified class header (tools/adopt.py)
// The registry has a legacy sender facade with the namespace's name.
#define Messages RegistryMessageSender
#include "MessageRegistry.h"  // verified class header (tools/adopt.py)
#undef Messages
// Keep the local receiver layout and registration declarations.
#define GUICharGen GUICharGenReceiverDeclarations
#define GUICharGenBase GUICharGenBaseReceiverDeclarations
#include "Messages/Private/MemberFunctionMessageHandler.h"  // verified class header (tools/adopt.py)
#undef GUICharGenBase
#undef GUICharGen

void* operator_new(unsigned int size);
__forceinline void* operator new(unsigned int, void* p) { return p; }
typedef Messages::ClassInfo ClassNode;
extern unsigned int DAT_00c1d264;

namespace GUI {
class GUIScene {
public:
    static void* GetClassInfo();
};

class GUICharGenBase {
public:
    struct GetClassInfo {
        static unsigned s_guard;
    };
    static ClassNode s_classInfo;
};



class GUICharGen : public GUICharGenBase, public IPaperdollLister {
public:
    struct GetClassInfo {
        static unsigned s_guard;
    };
    static ClassNode s_classInfo;
    void RegisterHandler_CharGenSelectGenderMessage();
    bool HandleMessage_CharGenSelectGenderMessage(const CharGenSelectGenderMessage& msg);
};
}

inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUICharGen, CharGenSelectGenderMessage, &GUI::GUICharGen::HandleMessage_CharGenSelectGenderMessage> GenderHandler;
template<> inline GenderHandler::MemberFunctionMessageHandler()
{
    *(bool (GUI::GUICharGen::**)(const CharGenSelectGenderMessage&))&handlerFn = &GUI::GUICharGen::HandleMessage_CharGenSelectGenderMessage;
}

// FUNCTION: 0x007379C0
void GUI::GUICharGen::RegisterHandler_CharGenSelectGenderMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<GUICharGen, CharGenSelectGenderMessage, &GUICharGen::HandleMessage_CharGenSelectGenderMessage> Handler;
    Handler* h;
    void* mem = operator_new(0x10);
    if (mem != 0) {
        new (mem) Handler();
        h = (Handler*)mem;
    } else {
        h = 0;
    }
    if (!(CharGenSelectGenderMessage::GetType::s_guard & 1)) {
        CharGenSelectGenderMessage::GetType::s_guard |= 1;
        if (!(DAT_00c1d264 & 1)) {
            DAT_00c1d264 |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        CharGenSelectGenderMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if (!(GUICharGen::GetClassInfo::s_guard & 1)) {
        GUICharGen::GetClassInfo::s_guard |= 1;
        if (!(GUICharGenBase::GetClassInfo::s_guard & 1)) {
            GUICharGenBase::GetClassInfo::s_guard |= 1;
            GUICharGenBase::s_classInfo.parent = (ClassNode*)GUI::GUIScene::GetClassInfo();
        }
        GUICharGen::s_classInfo.parent = &GUICharGenBase::s_classInfo;
    }
    ((MessageRegistry*)this)->Register((unsigned int*)&GUICharGen::s_classInfo, (unsigned int*)&CharGenSelectGenderMessage::s_classInfo, (unsigned int)h);
}
