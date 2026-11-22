// Candidate for 0x00512EB0 GUI::ScaleformManager::RegisterHandler_GUICursorLeftButtonDblClickMessage.

// The registry also declares a legacy global send facade.
#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages
#include "GUICursorLeftButtonDblClickMessage.h"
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

    void RegisterHandler_GUICursorLeftButtonDblClickMessage();
};
}

inline Messages::Private::MessageHandler::MessageHandler() {}

extern int DAT_00c31370;
extern int DAT_00c1d264;
extern int DAT_00c3139c;

// FUNCTION: 0x00512EB0
void GUI::ScaleformManager::RegisterHandler_GUICursorLeftButtonDblClickMessage() {
    typedef bool (GUI::ScaleformManagerHandlerDeclarations::*HandlerFn)(const GUICursorLeftButtonDblClickMessage&);
    HandlerFn fp = &GUI::ScaleformManagerHandlerDeclarations::HandleMessage;
    typedef Messages::Private::MemberFunctionMessageHandler<GUI::ScaleformManagerHandlerDeclarations,
        GUICursorLeftButtonDblClickMessage,
        &GUI::ScaleformManagerHandlerDeclarations::HandleMessage> Handler;
    Handler* h = (Handler*)operator_new(8);
    if (h) {
        h->Handler::MemberFunctionMessageHandler();
        h->scaleformHandlerFn = *reinterpret_cast<bool (__thiscall **)(void*, void*)>(&fp);
    } else {
        h = 0;
    }
    if ((DAT_00c31370 & 1) == 0) {
        DAT_00c31370 |= 1;
        if ((DAT_00c1d264 & 1) == 0) {
            DAT_00c1d264 |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        GUICursorLeftButtonDblClickMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((DAT_00c3139c & 1) == 0) {
        DAT_00c3139c |= 1;
        GUI::ScaleformManager::s_classInfo.parent = reinterpret_cast<Messages::ClassInfo*>(&Messages::MessageReceiver::s_classInfo);
    }
    ((MessageRegistry*)this)->Register(reinterpret_cast<unsigned int*>(&GUI::ScaleformManager::s_classInfo),
        reinterpret_cast<unsigned int*>(&GUICursorLeftButtonDblClickMessage::s_classInfo), reinterpret_cast<unsigned int>(h));
}
