#include <windows.h>
#include <stdlib.h>
#include <string.h>

typedef unsigned int SOCKET;
struct sockaddr;
unsigned int __stdcall FUN_0090A356(int af, int type, int protocol);
unsigned short __stdcall FUN_0090A3EC(unsigned short v);
int __stdcall FUN_0090A398(unsigned int s, sockaddr* name, int namelen);
int __stdcall FUN_0090A350(unsigned int s, long cmd, unsigned long* argp);

namespace ECBase {
template<class T>
class ECDynArray {
public:
    void DeleteAll(bool freeStorage);
    int unk[4];
};
}

class Stub {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    void* GetAddress_0xC();
    int unk[0x10];
};

class ContentManager;

class OnlineFeatures {
public:
    int pad0[0x6d20 / 4];
    ContentManager* contentManager;
};

class ContentManager {
public:
    int pad0[0xa4 / 4];
    Stub stub;
    void MarkProgressDirty();
};

class EclipseGame {
public:
    static EclipseGame* Get();
    OnlineFeatures* GetOnlineFeatures();
};

class DADM {
public:
    void ClearContentEntries();
    void ClearMessageEntries();
    bool QueueStartServiceTask();
    bool OpenHeartBeatSocket();
    int pad0[7];
    int unk1C;
    int pad1[1];
    int unk24;
    int pad2[(0x180 - 0x28) / 4];
    unsigned short unk180;
};

// FUNCTION: 0x004A79F0
bool DADM::OpenHeartBeatSocket()
{
    if (unk1C == 2) {
        return true;
    }
    ClearContentEntries();
    ClearMessageEntries();
    if (EclipseGame::Get() != 0) {
        OnlineFeatures* of = EclipseGame::Get()->GetOnlineFeatures();
        ContentManager* cm = of->contentManager;
        if (cm != 0) {
            ((ECBase::ECDynArray<void*>*)cm->stub.GetAddress_0xC())->DeleteAll(false);
            cm->stub.v9();
            cm->MarkProgressDirty();
        }
    }
    unk24 = (int)FUN_0090A356(2, 2, 0);
    unsigned* p = (unsigned*)malloc(16);
    memset(p, 0, 16);
    *(unsigned short*)p = 2;
    ((unsigned short*)p)[1] = FUN_0090A3EC(unk180);
    if (FUN_0090A398(unk24, (sockaddr*)p, 16) == -1) {
        free(p);
        return false;
    }
    free(p);
    unsigned long mode = 1;
    if (FUN_0090A350(unk24, 0x8004667e, &mode) == 0) {
        QueueStartServiceTask();
        return true;
    }
    return false;
}
