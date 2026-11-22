// The registry's legacy Messages facade is distinct from the message namespace.
#define Messages RegistryMessages
#include "MessageRegistry.h"
#undef Messages
// The metadata header declares CameraZoomInMessage's guard but omits the
// nested guard type on GameMessage. Forward-declare it alongside the metadata;
// a nested type declaration adds no data or virtual slots to the classes.
#define s_classInfo s_classInfo; struct GetType
#include "CameraZoomInMessage.h"
#undef s_classInfo

struct Messages::GameMessage::GetType {
    static unsigned int s_guard;
};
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

class CameraZoomInHandler {
public:
    int* vptr;
    int pad4;
    struct Target {
        bool (GameModeExplore::*fn)(void*);
        int adj;
    } target;
};

extern int DAT_00B16578;

// FUNCTION: 0x0070DD00
void GameModeExplore::RegisterHandler_CameraZoomInMessage() {
    CameraZoomInHandler* h = (CameraZoomInHandler*)operator_new(0x10);
    CameraZoomInHandler* result;
    if (h != 0) {
        h->vptr = &DAT_00B16578;
        CameraZoomInHandler::Target v;
        v.fn = &GameModeExplore::HandleMessage_CameraZoomInMessage;
        v.adj = 0;
        h->target = v;
        result = h;
    } else {
        result = 0;
    }
    h = result;
    if ((CameraZoomInMessage::GetType::s_guard & 1) == 0) {
        CameraZoomInMessage::GetType::s_guard = CameraZoomInMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        CameraZoomInMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    {
        if ((GameModeExplore::GetClassInfo::s_guard & 1) == 0) {
            GameModeExplore::GetClassInfo::s_guard = GameModeExplore::GetClassInfo::s_guard | 1;
            GameModeExplore::s_classInfo.parent = GameMode::StaticClassInfo();
        }
    }
    ((MessageRegistry*)this)->Register((unsigned int*)&GameModeExplore::s_classInfo, (unsigned int*)&CameraZoomInMessage::s_classInfo, (unsigned int)h);
}
