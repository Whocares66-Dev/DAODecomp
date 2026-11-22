#include "DeleteSaveGameMessage.h"  // verified class header (tools/adopt.py)
namespace std {
class __declspec(align(4)) wstring {
public:
    char pad[0x1c];
    ~wstring();
};
}

class Stub {
public:
    int pad[0x14];
    void* GetAddress_0xC();
};

class ECFileAccess {
public:
    static void DeleteTree(std::wstring* path, int a, int b, int c, int d);
};

struct VecHeader {
    int pad0;
    int* first;
    int* last;
};

class SaveGame {
public:
    static std::wstring SlotFolder(void* a, int b, int c);
};

class SaveLoadProxy {
public:
    char pad0[0xe4];
    Stub s0xE4;
    Stub s0x134;
    void RefreshSaves();
    void RefreshHeroes(int x);
    bool HandleMessage_DeleteSaveGameMessage(DeleteSaveGameMessage* message);
};

// FUNCTION: 0x006D16B0
bool SaveLoadProxy::HandleMessage_DeleteSaveGameMessage(DeleteSaveGameMessage* message)
{
    if (message->field4 >= 0) {
        std::wstring path = SaveGame::SlotFolder(s0xE4.GetAddress_0xC(), message->field4, message->field8);
        ECFileAccess::DeleteTree(&path, 1, 1, 1, 1);
        RefreshSaves();
        VecHeader* p = (VecHeader*)s0x134.GetAddress_0xC();
        int n = p->first == 0 ? 0 : p->last - p->first;
        if (n == 0) {
            RefreshHeroes(0);
        }
    }
    return true;
}
