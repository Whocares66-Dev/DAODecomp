#include "GUI/IPaperdollLister.h"
// The registry header also supplies the legacy send facade.
#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages
#include "CharGenUploadInfoMessage.h"
#include "Messages/Private/MessageHandler.h"
// Retain the receiver layout used by this registration function.
#define GUICharGen GUICharGenHandlerDeclarations
#define GUICharGenBase GUICharGenBaseHandlerDeclarations
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef GUICharGenBase
#undef GUICharGen

void* operator_new(unsigned int size);
namespace GUI {
class GUIScene {
public:
    static void* GetClassInfo();
};
class GUICharGenBase {
public:
    static Messages::ClassInfo s_classInfo;
    virtual ~GUICharGenBase() {}
};
class GUICharGen : public GUICharGenBase, public IPaperdollLister {
public:
    static Messages::ClassInfo s_classInfo;
    char pad0[0x110];
    bool HandleMessage_CharGenUploadInfoMessage(const CharGenUploadInfoMessage& msg);
    void RegisterHandler_CharGenUploadInfoMessage();
};
}
inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUICharGen,
    CharGenUploadInfoMessage, &GUI::GUICharGen::HandleMessage_CharGenUploadInfoMessage> UploadHandler;
__forceinline UploadHandler* ConstructHandler(UploadHandler* h,
    bool (GUI::GUICharGen::*callback)(const CharGenUploadInfoMessage&)) {
    h->UploadHandler::MemberFunctionMessageHandler();
    *reinterpret_cast<bool (GUI::GUICharGen::**)(const CharGenUploadInfoMessage&)>(&h->handlerFn) = callback;
    return h;
}

extern int DAT_00c36b00;
extern int DAT_00c1d264;
extern int DAT_00c36b48;
extern int DAT_00c369a8;

// FUNCTION: 0x00737F40
void GUI::GUICharGen::RegisterHandler_CharGenUploadInfoMessage() {
    void* memory = operator_new(sizeof(UploadHandler));
    UploadHandler* h;
    if (memory) {
        h = ConstructHandler(static_cast<UploadHandler*>(memory), &GUI::GUICharGen::HandleMessage_CharGenUploadInfoMessage);
    } else {
        h = 0;
    }
    if ((DAT_00c36b00 & 1) == 0) {
        DAT_00c36b00 |= 1;
        if ((DAT_00c1d264 & 1) == 0) {
            DAT_00c1d264 |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        CharGenUploadInfoMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((DAT_00c36b48 & 1) == 0) {
        DAT_00c36b48 |= 1;
        if ((DAT_00c369a8 & 1) == 0) {
            DAT_00c369a8 |= 1;
            GUI::GUICharGenBase::s_classInfo.parent = (Messages::ClassInfo*)GUI::GUIScene::GetClassInfo();
        }
        GUI::GUICharGen::s_classInfo.parent = &GUI::GUICharGenBase::s_classInfo;
    }
    ((MessageRegistry*)this)->Register(reinterpret_cast<unsigned int*>(&GUI::GUICharGen::s_classInfo), reinterpret_cast<unsigned int*>(&CharGenUploadInfoMessage::s_classInfo), reinterpret_cast<unsigned int>(h));
}
