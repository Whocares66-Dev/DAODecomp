// Candidate for 0x0073A560 GUI::GUICharGen::RegisterHandler_CharGenStartAppearanceSceneMessage.
#include "Messages/MessageReceiver.h"
#include "GUI/IPaperdollLister.h"
// The registry's legacy sender class conflicts with the Messages namespace.
#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages
#include "CharGenStartAppearanceSceneMessage.h"
#include "Messages/Private/MessageHandler.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

void* operator_new(unsigned int size);
__forceinline void* operator new(unsigned int, void* p) { return p; }
inline Messages::Private::MessageHandler::MessageHandler() {}

struct ClassNode { int unk0; void* parent; };
namespace GUI {
class GUIScene { public: static void* GetClassInfo(); };
}
namespace Registration {
class GUICharGenBase : public GUI::GUICharGenBase {
public:
    static ClassNode s_classInfo;
    __forceinline static void* GetClassInfo() {
        static unsigned s_guard;
        if ((s_guard & 1) == 0) {
            s_guard = s_guard | 1;
            s_classInfo.parent = GUI::GUIScene::GetClassInfo();
        }
        return &s_classInfo;
    }
};
class GUICharGen : public GUICharGenBase, public GUI::IPaperdollLister {
public:
    static ClassNode s_classInfo;
    bool HandleMessage_CharGenStartAppearanceSceneMessage(const CharGenStartAppearanceSceneMessage& message);
    void RegisterHandler_CharGenStartAppearanceSceneMessage();
    __forceinline static void* GetClassInfo() {
        static unsigned s_guard;
        if ((s_guard & 1) == 0) {
            s_guard = s_guard | 1;
            GUICharGenBase::GetClassInfo();
            s_classInfo.parent = &GUICharGenBase::s_classInfo;
        }
        return &s_classInfo;
    }
};
}
extern unsigned DAT_00c1d264;
extern unsigned DAT_00c36a94;
__forceinline void InitGameMessageType() {
    if ((DAT_00c1d264 & 1) == 0) {
        DAT_00c1d264 = DAT_00c1d264 | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}
__forceinline void InitAppearanceMessageType() {
    if ((DAT_00c36a94 & 1) == 0) {
        DAT_00c36a94 = DAT_00c36a94 | 1;
        InitGameMessageType();
        CharGenStartAppearanceSceneMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
}
Messages::ClassInfo CharGenStartAppearanceSceneMessage::s_classInfo;
typedef Messages::Private::MemberFunctionMessageHandler<Registration::GUICharGen, CharGenStartAppearanceSceneMessage,
    &Registration::GUICharGen::HandleMessage_CharGenStartAppearanceSceneMessage> AppearanceHandler;
template<> inline AppearanceHandler::MemberFunctionMessageHandler() {
    union { bool (Registration::GUICharGen::*method)(const CharGenStartAppearanceSceneMessage&); void* address; } fn;
    fn.method = &Registration::GUICharGen::HandleMessage_CharGenStartAppearanceSceneMessage;
    struct MemberPointer { void* address; int adjustment; } value;
    value.address = fn.address;
    value.adjustment = 0;
    *reinterpret_cast<MemberPointer*>(&handlerFn) = value;
}
// FUNCTION: 0x0073A560
void Registration::GUICharGen::RegisterHandler_CharGenStartAppearanceSceneMessage()
{
    AppearanceHandler* p = (AppearanceHandler*)operator_new(0x10);
    AppearanceHandler* h;
    if (p) {
        new (p) AppearanceHandler();
        h = p;
    } else {
        h = 0;
    }
    InitAppearanceMessageType();
    GUICharGen::GetClassInfo();
    ((MessageRegistry*)this)->Register((unsigned int*)&GUICharGen::s_classInfo,
        (unsigned int*)&CharGenStartAppearanceSceneMessage::s_classInfo, (unsigned int)h);
}

