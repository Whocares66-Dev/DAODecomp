#define std ObserverContainers
#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
#undef std
#include "UploadScreenshotsMessage.h"  // verified class header (tools/adopt.py)
// Isolate the registry's legacy send facade and independent containers.
#define Messages RegistryMessageSender
#define std RegistryContainers
#include "MessageRegistry.h"
#undef std
#undef Messages
// The template header supplies a separate receiver overload inventory.
#define GUIScreenshots GUIScreenshotsCallbacks
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef GUIScreenshots
#include "Messages/Private/MessageHandler.h"
inline Messages::Private::MessageHandler::MessageHandler() {}
class UploadScreenshotsMessage;

namespace GUI {
class __multiple_inheritance GUIScreenshots;
}

namespace GUI {
struct ClassNode {
    int unk0;
    void* parent;
};
class GUIScene;
}

void* operator_new(unsigned int size);

__forceinline void* operator new(unsigned int, void* p) { return p; }



namespace GUI {
class GUIScene {
public:
    static void* GetClassInfo();
};

class __multiple_inheritance GUIScreenshots : public GUIScene, public Messages::Observer {
public:
    static ClassNode s_classInfo;
    struct GetClassInfo {
        static unsigned s_guard;
    };
    bool HandleMessage_UploadScreenshotsMessage(const UploadScreenshotsMessage& m);
    void RegisterHandler_UploadScreenshotsMessage();
};
}

// FUNCTION: 0x00721560
void GUI::GUIScreenshots::RegisterHandler_UploadScreenshotsMessage()
{
    void* mem = operator_new(0x10);
    typedef Messages::Private::MemberFunctionMessageHandler<GUIScreenshots, UploadScreenshotsMessage, &GUIScreenshots::HandleMessage_UploadScreenshotsMessage> Handler;
    Handler* h;
    if (mem != 0) {
        h = (Handler*)mem;
        h->Handler::MemberFunctionMessageHandler();
        typedef bool (GUIScreenshots::*Callback)(const UploadScreenshotsMessage&);
        Callback callback = &GUIScreenshots::HandleMessage_UploadScreenshotsMessage;
        *reinterpret_cast<Callback*>(&h->handlerFn) = callback;
        h = (Handler*)mem;
    } else {
        h = 0;
    }
    if (!(UploadScreenshotsMessage::GetType::s_guard & 1)) {
        UploadScreenshotsMessage::GetType::s_guard |= 1;
        UploadScreenshotsMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    if (!(GUIScreenshots::GetClassInfo::s_guard & 1)) {
        GUIScreenshots::GetClassInfo::s_guard |= 1;
        GUIScreenshots::s_classInfo.parent = GUI::GUIScene::GetClassInfo();
    }
    ((MessageRegistry*)this)->Register(reinterpret_cast<unsigned int*>(&GUIScreenshots::s_classInfo), reinterpret_cast<unsigned int*>(&UploadScreenshotsMessage::s_classInfo), reinterpret_cast<unsigned int>(h));
}
