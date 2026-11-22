#include "GUI/IPaperdollLister.h"  // verified class header (tools/adopt.py)
#include "CharGenSaveInfoMessage.h"
#include "Messages/Private/MessageHandler.h"
// The registry header's global sender facade conflicts with the namespace.
#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages
// Keep the receiver's inheritance while importing the callback-only declarations.
#define GUICharGen GUICharGenCallbacks
#define GUICharGenBase GUICharGenBaseCallbacks
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef GUICharGenBase
#undef GUICharGen

extern unsigned int DAT_00C1D264; // Messages::GameMessage::GetType::s_guard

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
    void RegisterHandler_CharGenSaveInfoMessage();
    bool HandleMessage_CharGenSaveInfoMessage(const CharGenSaveInfoMessage& msg);
};
}

inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUICharGen,
    CharGenSaveInfoMessage, &GUI::GUICharGen::HandleMessage_CharGenSaveInfoMessage> SaveInfoHandler;

template<>
inline SaveInfoHandler::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUICharGen::*Callback)(const CharGenSaveInfoMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = &GUI::GUICharGen::HandleMessage_CharGenSaveInfoMessage;
}

void* __cdecl operator_new(unsigned int size);
__forceinline void* operator new(unsigned int, void* p) { return p; }

// FUNCTION: 0x00737FF0
void GUI::GUICharGen::RegisterHandler_CharGenSaveInfoMessage()
{
    SaveInfoHandler* h;
    void* mem = operator_new(0x10);
    if (mem != 0) {
        h = new (mem) SaveInfoHandler();
    } else {
        h = 0;
    }
    if ((CharGenSaveInfoMessage::GetType::s_guard & 1) == 0) {
        CharGenSaveInfoMessage::GetType::s_guard |= 1;
        if ((DAT_00C1D264 & 1) == 0) {
            DAT_00C1D264 |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        CharGenSaveInfoMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((GUICharGen::GetClassInfo::s_guard & 1) == 0) {
        GUICharGen::GetClassInfo::s_guard |= 1;
        if ((GUICharGenBase::GetClassInfo::s_guard & 1) == 0) {
            GUICharGenBase::GetClassInfo::s_guard |= 1;
            GUICharGenBase::s_classInfo.parent = (Messages::ClassInfo*)GUIScene::GetClassInfo();
        }
        GUICharGen::s_classInfo.parent = &GUICharGenBase::s_classInfo;
    }
    ((MessageRegistry*)this)->Register((unsigned int*)&GUICharGen::s_classInfo, (unsigned int*)&CharGenSaveInfoMessage::s_classInfo, (unsigned int)h);
}
