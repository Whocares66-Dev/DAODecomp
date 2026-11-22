#include "CharGenSelectLevelupClassMessage.h"
// This header supplies callback-only receiver declarations.
#define GUILevelUp GUILevelUpCallbacks
#define GUICharGenBase GUICharGenBaseCallbacks
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef GUICharGenBase
#undef GUILevelUp
// The registry declares a legacy global send facade.
#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages

void* __cdecl operator_new(unsigned int size);
inline Messages::Private::MessageHandler::MessageHandler() {}

// Type initialization guards for the message and its base.
extern unsigned DAT_00c36984;
extern unsigned DAT_00c1d264;

namespace GUI {
class GUIScene {
public:
    static Messages::ClassInfo* GetClassInfo();
};

class GUICharGenBase {
public:
    static Messages::ClassInfo s_classInfo;
    struct GetClassInfo { static unsigned s_guard; };
};

class ExtraBase {
public:
    int unk0;
};

class GUILevelUp : public GUICharGenBase, public ExtraBase {
public:
    static Messages::ClassInfo s_classInfo;
    struct GetClassInfo { static unsigned s_guard; };
    bool HandleMessage_CharGenSelectLevelupClassMessage(const CharGenSelectLevelupClassMessage&);
    void RegisterHandler_CharGenSelectLevelupClassMessage();
};

typedef bool (GUILevelUp::*LevelUpCallback)(const CharGenSelectLevelupClassMessage&);
typedef Messages::Private::MemberFunctionMessageHandler<GUILevelUp,
    CharGenSelectLevelupClassMessage, &GUILevelUp::HandleMessage_CharGenSelectLevelupClassMessage> LevelUpHandler;

__forceinline LevelUpHandler* ConstructHandler(LevelUpHandler* h, LevelUpCallback callback)
{
    h->LevelUpHandler::MemberFunctionMessageHandler();
    *reinterpret_cast<LevelUpCallback*>(&h->handlerFn) = callback;
    return h;
}

// FUNCTION: 0x00733F40
void GUILevelUp::RegisterHandler_CharGenSelectLevelupClassMessage()
{
    void* memory = operator_new(0x10);
    LevelUpHandler* h;
    if (memory) {
        h = ConstructHandler(static_cast<LevelUpHandler*>(memory), &GUILevelUp::HandleMessage_CharGenSelectLevelupClassMessage);
    } else {
        h = 0;
    }
    if ((DAT_00c36984 & 1) == 0) {
        DAT_00c36984 |= 1;
        if ((DAT_00c1d264 & 1) == 0) {
            DAT_00c1d264 |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        CharGenSelectLevelupClassMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((GUILevelUp::GetClassInfo::s_guard & 1) == 0) {
        GUILevelUp::GetClassInfo::s_guard |= 1;
        if ((GUICharGenBase::GetClassInfo::s_guard & 1) == 0) {
            GUICharGenBase::GetClassInfo::s_guard |= 1;
            GUICharGenBase::s_classInfo.parent = GUIScene::GetClassInfo();
        }
        GUILevelUp::s_classInfo.parent = &GUICharGenBase::s_classInfo;
    }
    reinterpret_cast<MessageRegistry*>(this)->Register(reinterpret_cast<unsigned int*>(&GUILevelUp::s_classInfo),
        reinterpret_cast<unsigned int*>(&CharGenSelectLevelupClassMessage::s_classInfo),
        reinterpret_cast<unsigned int>(h));
}
}
