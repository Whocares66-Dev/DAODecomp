// Isolate the older LoadGameMessage base declarations from the resume header.
#define Messages LoadGameMessageBases
#include "LoadGameMessage.h"  // verified class header (tools/adopt.py)
#undef Messages
#include "ResumeGameMessage.h"  // verified class header (tools/adopt.py)
namespace std {
class wstring {
public:
    wstring(const wchar_t* s);
    ~wstring();
    int pad[7];
};
}

namespace SmartData {
class NoMemberLookup {};
class InternalStorage {};
class ObserverNotification {};
template<class T, class A, class B, class C> class Attribute {
public:
    int Get();
    int pad[4];
};
}


class Stub {
public:
    void* GetAddress_0xC();
};

namespace GUI {
class GUIManager {
public:
    static GUIManager* Get();
    void PlayGUISound(int row, std::wstring* column);
};
}

class CClientExoApp {
public:
    bool LoadGameFromSlot(void* path, unsigned int a2, unsigned int a3);
};

extern CClientExoApp* g_clientExoApp;

class SaveLoadProxy {
public:
    char pad0[0x58];
    unsigned char savingAllowed;
    char pad59[0xac - 0x59];
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> mode;
    char padBC[0xe4 - 0xbc];
    Stub stubE4;
    static bool CanSaveOrLoad();
    void ChooseHeroAndRefreshSaves();
    void HandleMessage_ResumeGameMessage(void* message);
    void SetMode(int value);
    bool HandleMessage_LoadGameMessage(LoadGameMessage* message);
};

// FUNCTION: 0x006D1E60
bool SaveLoadProxy::HandleMessage_LoadGameMessage(LoadGameMessage* message)
{
    if (CanSaveOrLoad()) {
        {
            std::wstring click(L"Click");
            GUI::GUIManager::Get()->PlayGUISound(0x45, &click);
        }
        if (mode.Get() != 2) {
            ChooseHeroAndRefreshSaves();
        }
        int type = message->field8;
        int value = message->field4;
        if (type == 2) {
            if (value == -1) {
                ResumeGameMessage msg;
                HandleMessage_ResumeGameMessage(&msg);
                return true;
            }
            goto type2;
        } else if (type == 0) {
            if (value < 0) {
                return true;
            }
            if (value >= 501) {
                return true;
            }
        } else if (type == 1) {
            if (value < 0) {
                return true;
            }
            if (value >= 5) {
                return true;
            }
        } else if (type == 2) {
        type2:
            if (value < 0) return true;
            if (value >= 2) return true;
        } else if (type == 3) {
            if (value < 0 || value > 1) {
                return true;
            }
        } else {
            return true;
        }
        if (g_clientExoApp->LoadGameFromSlot(stubE4.GetAddress_0xC(), value, type)) {
            SetMode(0);
            return true;
        }
        return true;
    }
    return true;
}

