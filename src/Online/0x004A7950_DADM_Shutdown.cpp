#include <windows.h>

namespace ECBase {
class ECDynArray {
public:
    void DeleteAll(bool freeStorage);
};
}

class ContentArray {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    void* GetAddress_0xC();
};

class ContentManager {
public:
    char pad0[0xa4];
    ContentArray contentArray;  // +0xa4
    void MarkProgressDirty();
};

class OnlineFeatures {
public:
    char pad0[0x6d20];
    ContentManager* contentManager;  // +0x6d20
};

class EclipseGame {
public:
    static EclipseGame* Get();
    OnlineFeatures* GetOnlineFeatures();
};

class DADM {
public:
    void Shutdown();
    void CloseHeartBeatSocket();
    void CloseControlSocket();
    void ClearContentEntries();
    void ClearMessageEntries();
    int pad0[7];
    int state;  // +0x1c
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
            ContentArray* arr = &cm->contentArray;
            ((ECBase::ECDynArray*)arr->GetAddress_0xC())->DeleteAll(false);
            arr->vf24();
            cm->MarkProgressDirty();
        }
    }
    state = 1;
}
