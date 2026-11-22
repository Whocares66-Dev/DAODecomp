// Candidate for 0x005132A0 GUI::ScaleformManager::RegisterHandler_GUICursorMiddleButtonUpMessage.

// The registry also declares a legacy global send facade.
#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages
#include "GUICursorMiddleButtonUpMessage.h"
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
    bool HandleMessage_GUICursorMiddleButtonUpMessage(const GUICursorMiddleButtonUpMessage& message);
    void RegisterHandler_GUICursorMiddleButtonUpMessage();
};
}

inline Messages::Private::MessageHandler::MessageHandler() {}

extern int DAT_00C31378;
extern int DAT_00C1D264;
extern int DAT_00C3139C;

// FUNCTION: 0x005132A0
void GUI::ScaleformManager::RegisterHandler_GUICursorMiddleButtonUpMessage() {
    typedef bool (GUI::ScaleformManager::*HandlerFn)(const GUICursorMiddleButtonUpMessage&);
    HandlerFn fp = &GUI::ScaleformManager::HandleMessage_GUICursorMiddleButtonUpMessage;
    typedef Messages::Private::MemberFunctionMessageHandler<GUI::ScaleformManager,
        GUICursorMiddleButtonUpMessage,
        &GUI::ScaleformManager::HandleMessage_GUICursorMiddleButtonUpMessage> Handler;
    Handler* h = (Handler*)operator_new(8);
    if (h) {
        h->Handler::MemberFunctionMessageHandler();
        h->scaleformHandlerFn = *reinterpret_cast<bool (__thiscall **)(void*, void*)>(&fp);
    } else {
        h = 0;
    }
    if ((DAT_00C31378 & 1) == 0) {
        DAT_00C31378 |= 1;
        if ((DAT_00C1D264 & 1) == 0) {
            DAT_00C1D264 |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        GUICursorMiddleButtonUpMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((DAT_00C3139C & 1) == 0) {
        DAT_00C3139C |= 1;
        GUI::ScaleformManager::s_classInfo.parent = reinterpret_cast<Messages::ClassInfo*>(&Messages::MessageReceiver::s_classInfo);
    }
    ((MessageRegistry*)this)->Register(reinterpret_cast<unsigned int*>(&GUI::ScaleformManager::s_classInfo),
        reinterpret_cast<unsigned int*>(&GUICursorMiddleButtonUpMessage::s_classInfo), reinterpret_cast<unsigned int>(h));
}
