#include "DADM/PacketBuffer.h"
#include "ContentManager.h"
#include "EclipseGame.h"

class OnlineFeatures {
public:
    char pad0[0x6d20];
    ContentManager* contentManager;  // +0x6d20
};

// FUNCTION: 0x004A7950
void DADM::Shutdown()
{
    if (state == 2) {
        CloseHeartBeatSocket();
    } else if (state == 4) {
        CloseControlSocket();
    }
    if (state != 1) {
        WSACleanup();
    }
    ClearContentEntries();
    ClearMessageEntries();
    if (EclipseGame::Get() != 0) {
        OnlineFeatures* f = EclipseGame::Get()->GetOnlineFeatures();
        ContentManager* cm = f->contentManager;
        if (cm != 0) {
            AttrDownloading* arr = &cm->field_0xA4;
            arr->GetValueAddress()->DeleteAll(false);
            arr->NotifyObservers();
            cm->MarkProgressDirty();
        }
    }
    state = 1;
}
