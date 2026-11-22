#include "GUI/IPaperdollLister.h"  // verified class header (tools/adopt.py)
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "CharGenSelectAppearanceAndSoundSetMessage.h"
#include "Messages/Private/MessageHandler.h"
// This header's legacy dispatch facade shares the message namespace's name.
#define Messages RegistryMessageDispatch
#include "MessageRegistry.h"
#undef Messages
#undef GetClassInfo

namespace GUI {
struct ClassNode { int unk0; void* parent; };
class GUIScene { public: static void* GetClassInfo(); };
ClassNode DAT_00c0b33c;
ClassNode DAT_00c0b79c;
unsigned DAT_00c369a8;
unsigned DAT_00c36b48;
__forceinline void* InitCharGenBaseInfo() {
    if ((DAT_00c369a8 & 1) == 0) {
        DAT_00c369a8 = DAT_00c369a8 | 1;
        DAT_00c0b33c.parent = GUIScene::GetClassInfo();
    }
    return &DAT_00c0b33c;
}
__forceinline void* InitCharGenInfo() {
    if ((DAT_00c36b48 & 1) == 0) {
        DAT_00c36b48 = DAT_00c36b48 | 1;
        InitCharGenBaseInfo();
        DAT_00c0b79c.parent = &DAT_00c0b33c;
    }
    return &DAT_00c0b79c;
}
// Registration uses only the incoming receiver address.
class CharGenRegistration {
public:
    void RegisterHandler_CharGenSelectAppearanceAndSoundSetMessage();
};
}
Messages::ClassInfo Messages::GameMessage::s_classInfo;
Messages::ClassInfo CharGenSelectAppearanceAndSoundSetMessage::s_classInfo;
__forceinline void InitAppearanceMessageType() {
    unsigned int& s_guard = CharGenSelectAppearanceAndSoundSetMessage::GetType::s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        unsigned int& gameGuard = Messages::GameMessage::GetType::s_guard;
        if ((gameGuard & 1) == 0) {
            gameGuard = gameGuard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        CharGenSelectAppearanceAndSoundSetMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
}
unsigned int CharGenSelectAppearanceAndSoundSetMessage::GetType::s_guard;
unsigned int Messages::GameMessage::GetType::s_guard;
inline Messages::Private::MessageHandler::MessageHandler() {}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUICharGen, CharGenSelectAppearanceAndSoundSetMessage,
    &GUI::GUICharGen::HandleMessage> AppearanceHandler;
// Address-library spelling predates the shared header's overloaded HandleMessage.
// This address alias retains the header receiver's member-pointer representation.
class AppearanceHandlerAddress : public GUI::GUICharGen {
public:
    bool FUN_00736e10(const CharGenSelectAppearanceAndSoundSetMessage&);
};
struct AppearanceHandlerStorage {
    AppearanceHandler handler;
    AppearanceHandlerStorage(bool (GUI::GUICharGen::*member)(const CharGenSelectAppearanceAndSoundSetMessage&)) {
        typedef bool (GUI::GUICharGen::*Member)(const CharGenSelectAppearanceAndSoundSetMessage&);
        *reinterpret_cast<Member*>(&handler.handlerFn) = member;
    }
};
// FUNCTION: 0x00737D30
void GUI::CharGenRegistration::RegisterHandler_CharGenSelectAppearanceAndSoundSetMessage()
{
    AppearanceHandlerStorage* h = new AppearanceHandlerStorage(static_cast<bool (GUICharGen::*)(const CharGenSelectAppearanceAndSoundSetMessage&)>(&AppearanceHandlerAddress::FUN_00736e10));
    InitAppearanceMessageType();
    InitCharGenInfo();
    ((MessageRegistry*)this)->Register((unsigned int*)&DAT_00c0b79c,
        (unsigned int*)&CharGenSelectAppearanceAndSoundSetMessage::s_classInfo, (unsigned int)h);
}



