#include <vector>
#include "Messages/Observer.h"
#include "MessageRegistry.h"
#include "ShowItemExamineMessage.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "Messages/Private/MessageHandler.h"
#include "GUI/GUIScene.h"
#include "MessageRegistry.h"  // verified class header (tools/adopt.py)

namespace GUI {

class GUIItemExamine : public GUIScene, public Messages::Observer {
public:
    static Messages::ClassInfo s_classInfo;
    struct StaticClassInfo { static unsigned s_guard; };
    bool HandleMessage_ShowItemExamineMessage(const ShowItemExamineMessage& message);
    void RegisterHandler_ShowItemExamineMessage();
};
}
inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIItemExamine,
    ShowItemExamineMessage, &GUI::GUIItemExamine::HandleMessage_ShowItemExamineMessage> ExamineHandler;
template<> inline ExamineHandler::MemberFunctionMessageHandler() {}
__forceinline ExamineHandler* ConstructHandler(ExamineHandler* h,
    bool (GUI::GUIItemExamine::*callback)(const ShowItemExamineMessage&)) {
    h->ExamineHandler::MemberFunctionMessageHandler();
    *reinterpret_cast<bool (GUI::GUIItemExamine::**)(const ShowItemExamineMessage&)>(&h->handlerFn) = callback;
    return h;
}

namespace GUI {
class GUIScreenshots {
public:
    void RegisterHandler_SelectNoneAllScreenshotsMessage();
    void RegisterHandler_DeleteScreenshotsMessage();
    void RegisterHandler_UploadScreenshotsMessage();
    void RegisterMessageHandlers();
};
}

namespace GUI {
class GUIContentManager {
public:
    void RegisterHandler_AddInDetailsMessage();
    void RegisterHandler_AddInEnableMessage();
    void RegisterHandler_AddInDisableMessage();
    void RegisterHandler_AddInStatusMessage();
    void RegisterHandler_GoToRedeemCodeMessage();
    void RegisterHandler_GUIPRCDialogResultMessage();
    void RegisterMessageHandlers();
};
}

// From src/GUI/0x00720230_GUI_GUIItemExamine_RegisterHandler_ShowItemExamineMessage.cpp
// FUNCTION: 0x00720230
void GUI::GUIItemExamine::RegisterHandler_ShowItemExamineMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<GUIItemExamine,
        ShowItemExamineMessage, &GUIItemExamine::HandleMessage_ShowItemExamineMessage> Handler;
    void* memory = ::operator new(sizeof(Handler));
    Handler* h;
    if (memory) {
        h = ConstructHandler(static_cast<Handler*>(memory), &GUIItemExamine::HandleMessage_ShowItemExamineMessage);
    } else {
        h = 0;
    }
    if ((ShowItemExamineMessage::GetType::s_guard & 1) == 0) {
        ShowItemExamineMessage::GetType::s_guard |= 1;
        ShowItemExamineMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    if ((StaticClassInfo::s_guard & 1) == 0) {
        StaticClassInfo::s_guard |= 1;
        s_classInfo.parent = static_cast<Messages::ClassInfo*>(static_cast<Messages::ClassInfo* (*)(...)>(&GUI::GUIScene::GetClassInfo)());
    }
    MessageRegistry* reg = (MessageRegistry*)this;
    reg->Register(reinterpret_cast<unsigned int*>(&s_classInfo),
        reinterpret_cast<unsigned int*>(&ShowItemExamineMessage::s_classInfo), reinterpret_cast<unsigned int>(h));
}

// From src/GUI/0x007215E0_GUI_GUIScreenshots_RegisterMessageHandlers.cpp
// FUNCTION: 0x007215E0
void GUI::GUIScreenshots::RegisterMessageHandlers()
{
    GUIScreenshots* self = (GUIScreenshots*)MessageRegistry::Get();
    self->RegisterHandler_SelectNoneAllScreenshotsMessage();
    self = (GUIScreenshots*)MessageRegistry::Get();
    self->RegisterHandler_DeleteScreenshotsMessage();
    self = (GUIScreenshots*)MessageRegistry::Get();
    self->RegisterHandler_UploadScreenshotsMessage();
}

// From src/GUI/0x00723EA0_GUI_GUIContentManager_RegisterMessageHandlers.cpp
// FUNCTION: 0x00723EA0
void GUI::GUIContentManager::RegisterMessageHandlers()
{
    GUI::GUIContentManager* self = reinterpret_cast<GUI::GUIContentManager*>(MessageRegistry::Get());
    self->RegisterHandler_AddInDetailsMessage();
    self = reinterpret_cast<GUI::GUIContentManager*>(MessageRegistry::Get());
    self->RegisterHandler_AddInEnableMessage();
    self = reinterpret_cast<GUI::GUIContentManager*>(MessageRegistry::Get());
    self->RegisterHandler_AddInDisableMessage();
    self = reinterpret_cast<GUI::GUIContentManager*>(MessageRegistry::Get());
    self->RegisterHandler_AddInStatusMessage();
    self = reinterpret_cast<GUI::GUIContentManager*>(MessageRegistry::Get());
    self->RegisterHandler_GoToRedeemCodeMessage();
    self = reinterpret_cast<GUI::GUIContentManager*>(MessageRegistry::Get());
    self->RegisterHandler_GUIPRCDialogResultMessage();
}
