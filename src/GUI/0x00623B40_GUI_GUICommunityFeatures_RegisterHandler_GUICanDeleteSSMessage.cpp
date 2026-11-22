// Candidate for 0x00623B40 GUI::GUICommunityFeatures::RegisterHandler_GUICanDeleteSSMessage.

// The registry retains a legacy global sender facade.
#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages
#include "Messages/Private/MessageHandler.h"
// Import the callback declarations without replacing this receiver's layout.
#define GUICommunityFeatures GUICommunityFeaturesHandlerDeclarations
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef GUICommunityFeatures
#include "GUICanDeleteSSMessage.h"

void* operator_new(unsigned int size);

namespace GUI {
class GUIScene {
public:
    static void* GetClassInfo();
};
class ObserverBase {
public:
    virtual ~ObserverBase() {}
    int unkObs;
};

class GUICommunityFeatures : public GUIScene, public ObserverBase {
public:
    static Messages::ClassInfo s_classInfo;
    bool HandleMessage_GUICanDeleteSSMessage(const GUICanDeleteSSMessage& message);
    void RegisterHandler_GUICanDeleteSSMessage();
};
}

inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUICommunityFeatures,
    GUICanDeleteSSMessage, &GUI::GUICommunityFeatures::HandleMessage_GUICanDeleteSSMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler() {
    typedef bool (GUI::GUICommunityFeatures::*HandlerFn)(const GUICanDeleteSSMessage&);
    *reinterpret_cast<HandlerFn*>(&handlerFn) = &GUI::GUICommunityFeatures::HandleMessage_GUICanDeleteSSMessage;
}

extern int DAT_00c33ff8;
extern int DAT_00c34064;

// FUNCTION: 0x00623B40
void GUI::GUICommunityFeatures::RegisterHandler_GUICanDeleteSSMessage() {
    Handler* p =
        (Handler*)operator_new(0x10);
    Handler* h;
    if (p) {
        p->Handler::MemberFunctionMessageHandler();
        h = p;
    } else {
        h = 0;
    }
    if ((DAT_00c33ff8 & 1) == 0) {
        DAT_00c33ff8 |= 1;
        GUICanDeleteSSMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    if ((DAT_00c34064 & 1) == 0) {
        DAT_00c34064 |= 1;
        GUI::GUICommunityFeatures::s_classInfo.parent = (Messages::ClassInfo*)GUI::GUIScene::GetClassInfo();
    }
    ((MessageRegistry*)this)->Register((unsigned int*)&GUI::GUICommunityFeatures::s_classInfo, (unsigned int*)&GUICanDeleteSSMessage::s_classInfo, (unsigned int)h);
}
