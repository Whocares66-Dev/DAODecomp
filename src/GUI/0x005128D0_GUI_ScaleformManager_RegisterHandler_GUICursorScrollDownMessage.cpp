// Candidate for 0x005128D0 GUI::ScaleformManager::RegisterHandler_GUICursorScrollDownMessage.

// The registry also declares a legacy global send facade.
#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages
#include "GUICursorScrollDownMessage.h"
#include "Messages/MessageReceiver.h"
#include "Messages/Private/MessageHandler.h"
// Keep this source's receiver layout alongside the template's overload list.
#define ScaleformManager ScaleformManagerHandlerDeclarations
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef ScaleformManager

void* operator_new(unsigned int size);

namespace GUI {
class __single_inheritance ScaleformManager {
public:
    static Messages::ClassInfo s_classInfo;
    char pad0[0x204];
    virtual int* GetClassInfo();
    virtual void* Clone();
    virtual int RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~ScaleformManager();
    bool HandleMessage_GUICursorScrollDownMessage(const GUICursorScrollDownMessage& message);
    void RegisterHandler_GUICursorScrollDownMessage();
};
}

inline Messages::Private::MessageHandler::MessageHandler() {}

extern int DAT_00C31390;
extern int DAT_00C1D264;
extern int DAT_00C3139C;

// FUNCTION: 0x005128D0
void GUI::ScaleformManager::RegisterHandler_GUICursorScrollDownMessage() {
    typedef bool (GUI::ScaleformManager::*HandlerFn)(const GUICursorScrollDownMessage&);
    HandlerFn fp = &GUI::ScaleformManager::HandleMessage_GUICursorScrollDownMessage;
    typedef Messages::Private::MemberFunctionMessageHandler<GUI::ScaleformManager,
        GUICursorScrollDownMessage,
        &GUI::ScaleformManager::HandleMessage_GUICursorScrollDownMessage> Handler;
    Handler* h = (Handler*)operator_new(8);
    if (h) {
        h->Handler::MemberFunctionMessageHandler();
        h->scaleformHandlerFn = *reinterpret_cast<bool (__thiscall **)(void*, void*)>(&fp);
    } else {
        h = 0;
    }
    if ((DAT_00C31390 & 1) == 0) {
        DAT_00C31390 |= 1;
        if ((DAT_00C1D264 & 1) == 0) {
            DAT_00C1D264 |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        GUICursorScrollDownMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((DAT_00C3139C & 1) == 0) {
        DAT_00C3139C |= 1;
        GUI::ScaleformManager::s_classInfo.parent = reinterpret_cast<Messages::ClassInfo*>(&Messages::MessageReceiver::s_classInfo);
    }
    ((MessageRegistry*)this)->Register(reinterpret_cast<unsigned int*>(&GUI::ScaleformManager::s_classInfo),
        reinterpret_cast<unsigned int*>(&GUICursorScrollDownMessage::s_classInfo), reinterpret_cast<unsigned int>(h));
}
