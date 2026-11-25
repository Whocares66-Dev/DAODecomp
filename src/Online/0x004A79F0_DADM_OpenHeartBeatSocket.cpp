#include "DADM/PacketBuffer.h"
#include "ContentManager.h"
#include "EclipseGame.h"
#include <stdlib.h>
#include <string.h>

class OnlineFeatures {
public:
    int pad0[0x6d20 / 4];
    ContentManager* contentManager;
};

// FUNCTION: 0x004A79F0
bool DADM::OpenHeartBeatSocket()
{
    if (state == 2) {
        return true;
    }
    ClearContentEntries();
    ClearMessageEntries();
    if (EclipseGame::Get() != 0) {
        OnlineFeatures* of = EclipseGame::Get()->GetOnlineFeatures();
        ContentManager* cm = of->contentManager;
        if (cm != 0) {
            cm->field_0xA4.GetValueAddress()->DeleteAll(false);
            cm->field_0xA4.NotifyObservers();
            cm->MarkProgressDirty();
        }
    }
    heartBeatSocket = socket(2, 2, 0);
    unsigned* p = (unsigned*)malloc(16);
    memset(p, 0, 16);
    *(unsigned short*)p = 2;
    ((unsigned short*)p)[1] = htons((unsigned short)udpPort);
    if (bind(heartBeatSocket, (sockaddr*)p, 16) == -1) {
        free(p);
        return false;
    }
    free(p);
    unsigned long mode = 1;
    if (ioctlsocket(heartBeatSocket, 0x8004667e, &mode) == 0) {
        QueueStartServiceTask();
        return true;
    }
    return false;
}
