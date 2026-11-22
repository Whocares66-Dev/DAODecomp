// The registry's legacy Send facade is distinct from the Messages namespace.
#define Messages RegistryMessages
#include <MessageRegistry.h>
#undef Messages
// Supply the omitted guard declaration at GameMessage's first constructor.
// This adds only a nested type/static declaration, not object storage.
#pragma push_macro("GameMessage")
#define GameMessage(...) struct GetType { static unsigned int s_guard; }; GameMessage(__VA_ARGS__) __pragma(pop_macro("GameMessage"))
#include <CameraZoomOutMessage.h>

void* operator_new(unsigned int size);

struct GameModeClassInfo {
    int unk0;
    void* parent;
};

class GameMode {
public:
    static void* StaticClassInfo();
};

#define DAOH_GCI_GUARD_T unsigned
#define DAOH_STATIC_s_classInfo GameModeClassInfo
#include <GameModeExplore.h>

class CameraZoomOutHandler {
public:
    int* vptr;
    int pad4;
    struct Target {
        bool (GameModeExplore::*fn)(void*);
        int adj;
    } target;
};

extern int DAT_00B16584;

// FUNCTION: 0x0070DD90
void GameModeExplore::RegisterHandler_CameraZoomOutMessage() {
    CameraZoomOutHandler* h = (CameraZoomOutHandler*)operator_new(0x10);
    CameraZoomOutHandler* result;
    if (h != 0) {
        h->vptr = &DAT_00B16584;
        CameraZoomOutHandler::Target v;
        v.fn = &GameModeExplore::HandleMessage_CameraZoomOutMessage;
        v.adj = 0;
        h->target = v;
        result = h;
    } else {
        result = 0;
    }
    h = result;
    if ((CameraZoomOutMessage::GetType::s_guard & 1) == 0) {
        CameraZoomOutMessage::GetType::s_guard = CameraZoomOutMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        CameraZoomOutMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    {
        if ((GameModeExplore::GetClassInfo::s_guard & 1) == 0) {
            GameModeExplore::GetClassInfo::s_guard = GameModeExplore::GetClassInfo::s_guard | 1;
            GameModeExplore::s_classInfo.parent = GameMode::StaticClassInfo();
        }
    }
    ((MessageRegistry*)this)->Register((unsigned int*)&GameModeExplore::s_classInfo, (unsigned int*)&CameraZoomOutMessage::s_classInfo, (unsigned int)h);
}
