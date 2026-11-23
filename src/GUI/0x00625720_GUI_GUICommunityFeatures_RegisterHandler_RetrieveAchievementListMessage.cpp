// Candidate for 0x00625720 GUI::GUICommunityFeatures::RegisterHandler_RetrieveAchievementListMessage

#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)
#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
#include "RetrieveAchievementListMessage.h"  // verified class header (tools/adopt.py)
// The specialization catalog supplies a minimal receiver interface.
#define GUICommunityFeatures GUICommunityFeaturesHandlerInterface
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef GUICommunityFeatures
#include "Messages/Private/MessageHandler.h"  // verified class header (tools/adopt.py)
// The registry has legacy sender and vector declarations.
#define Messages RegistryMessages
#define vector RegistryVector
#define std RegistryContainers
#include "MessageRegistry.h"
#undef std
#undef vector
#undef Messages
void* __cdecl operator new(unsigned int size);

namespace Messages {



}

namespace GUI {
class GUIScene : public Messages::MessageReceiver, public Messages::Observer {
public:
    static void* GetClassInfo();
};

class __multiple_inheritance GUICommunityFeatures : public GUIScene {
public:
    static struct {
        int id;
        void* parent;
    } s_classInfo;
    struct GetClassInfo {
        static int s_guard;
    };
    bool HandleMessage_RetrieveAchievementListMessage(const RetrieveAchievementListMessage& message);
    void RegisterHandler_RetrieveAchievementListMessage();
};
}



inline Messages::Private::MessageHandler::MessageHandler() {}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUICommunityFeatures, RetrieveAchievementListMessage, &GUI::GUICommunityFeatures::HandleMessage_RetrieveAchievementListMessage> AchievementListHandler;
inline AchievementListHandler* ConstructHandler(void* storage, bool (GUI::GUICommunityFeatures::*fn)(const RetrieveAchievementListMessage&))
{
    AchievementListHandler* h = (AchievementListHandler*)storage;
    h->AchievementListHandler::MemberFunctionMessageHandler();
    *(bool (GUI::GUICommunityFeatures::**)(const RetrieveAchievementListMessage&))(&h->handlerFn) = fn;
    return h;
}

// FUNCTION: 0x00625720
void GUI::GUICommunityFeatures::RegisterHandler_RetrieveAchievementListMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<GUICommunityFeatures, RetrieveAchievementListMessage, &GUICommunityFeatures::HandleMessage_RetrieveAchievementListMessage> Handler;
    void* storage = operator new(0x10);
    Handler* h;
    if (storage != 0) {
        h = ConstructHandler(storage, &GUICommunityFeatures::HandleMessage_RetrieveAchievementListMessage);
    } else {
        h = 0;
    }
    if ((RetrieveAchievementListMessage::GetType::s_guard & 1) == 0) {
        RetrieveAchievementListMessage::GetType::s_guard |= 1;
        RetrieveAchievementListMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    if ((GUICommunityFeatures::GetClassInfo::s_guard & 1) == 0) {
        GUICommunityFeatures::GetClassInfo::s_guard |= 1;
        GUICommunityFeatures::s_classInfo.parent = GUIScene::GetClassInfo();
    }
    ((MessageRegistry*)this)->Register((unsigned int*)&GUICommunityFeatures::s_classInfo,
                                       (unsigned int*)&RetrieveAchievementListMessage::s_classInfo, (unsigned int)h);
}
