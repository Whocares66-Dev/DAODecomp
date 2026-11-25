#include "SmartData/Attribute.h"
class CClientExoApp {
public:
    void* LoadGameFromFile(void* path);
};

extern CClientExoApp* g_clientExoApp;

class SaveLoadProxy {
public:
    static bool CanSaveOrLoad();
    char pad0[0xac];
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> mode;
    char pad1[0x16c - 0xac - 0x10];
    float keyFrameSeconds;
    bool HandleMessage_LoadExternalSaveMessage(int message);
};

// FUNCTION: 0x006CBAC0
bool SaveLoadProxy::HandleMessage_LoadExternalSaveMessage(int message)
{
    if (CanSaveOrLoad()) {
        if (mode.Get() != 1) {
            g_clientExoApp->LoadGameFromFile((void*)(message + 4));
        }
    }
    return true;
}
