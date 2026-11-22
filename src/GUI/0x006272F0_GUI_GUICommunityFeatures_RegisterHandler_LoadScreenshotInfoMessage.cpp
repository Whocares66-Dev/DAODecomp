#include <vector>
#include "Messages/MessageReceiver.h"
// Keep the independent legacy dependency declarations in separate scopes.
namespace ObserverDeclarations {
#include "Messages/Observer.h"
}
namespace MessageObserverDeclarations {
#include "Messages/MessageObserver.h"
}
// This header supplies the handler template and minimal receiver declarations.
// The receiver below also needs the scene layout and registration metadata.
#define GUI HandlerReceiverDeclarations
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef GUI
#include "LoadScreenshotInfoMessage.h"
namespace RegistryDeclarations {
#include "MessageRegistry.h"
}

void* __cdecl operator_new(unsigned int size);
__forceinline Messages::Private::MessageHandler::MessageHandler() {}

namespace ClassMetadata {
class GUIScene {
public:
    static int* GetClassInfo();
};
}
namespace GUI {
class GUIScene : public Messages::MessageReceiver, public ObserverDeclarations::Messages::Observer {};
struct ClassNode { int unk0; void* parent; };
class GUICommunityFeatures : public GUIScene {
public:
    char pad0[0x174];
    static ClassNode s_classInfo;
    bool HandleMessage_LoadScreenshotInfoMessage(const LoadScreenshotInfoMessage& message);
    void RegisterHandler_LoadScreenshotInfoMessage();
    __forceinline virtual int* GetClassInfo() {
        static unsigned int s_guard;
        if ((s_guard & 1) == 0) {
            s_guard |= 1;
            s_classInfo.parent = ClassMetadata::GUIScene::GetClassInfo();
        }
        return reinterpret_cast<int*>(&s_classInfo);
    }
};
ClassNode GUICommunityFeatures::s_classInfo;
}
Messages::ClassInfo LoadScreenshotInfoMessage::s_classInfo;
unsigned int LoadScreenshotInfoMessage::GetType::s_guard;

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUICommunityFeatures,
    LoadScreenshotInfoMessage, &GUI::GUICommunityFeatures::HandleMessage_LoadScreenshotInfoMessage> ScreenshotInfoHandler;

__forceinline ScreenshotInfoHandler* ConstructScreenshotInfoHandler(void* mem,
    bool (GUI::GUICommunityFeatures::*fn)(const LoadScreenshotInfoMessage&)) {
    ScreenshotInfoHandler* h = new (mem) ScreenshotInfoHandler;
    *reinterpret_cast<bool (GUI::GUICommunityFeatures::**)(const LoadScreenshotInfoMessage&)>(&h->handlerFn) = fn;
    return h;
}

// FUNCTION: 0x006272F0
void GUI::GUICommunityFeatures::RegisterHandler_LoadScreenshotInfoMessage()
{
    ScreenshotInfoHandler* h;
    void* mem = operator_new(sizeof(ScreenshotInfoHandler));
    if (mem) {
        h = ConstructScreenshotInfoHandler(mem, &GUI::GUICommunityFeatures::HandleMessage_LoadScreenshotInfoMessage);
    } else {
        h = 0;
    }
    if ((LoadScreenshotInfoMessage::GetType::s_guard & 1) == 0) {
        LoadScreenshotInfoMessage::GetType::s_guard |= 1;
        LoadScreenshotInfoMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    GUICommunityFeatures::GetClassInfo();
    ((RegistryDeclarations::MessageRegistry*)this)->Register(
        reinterpret_cast<unsigned int*>(&s_classInfo),
        reinterpret_cast<unsigned int*>(&LoadScreenshotInfoMessage::s_classInfo),
        reinterpret_cast<unsigned int>(h));
}
