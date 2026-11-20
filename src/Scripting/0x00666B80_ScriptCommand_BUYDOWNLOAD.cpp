#include <windows.h>

namespace std {
class wstring {
public:
    int pad0[5];
    unsigned size;
    int pad1[1];
    wstring();
    ~wstring();
    wstring& operator=(const wstring& other);
};
}

class CVirtualMachine {
public:
    int StackPopString(std::wstring* value);
    int StackPushInteger(int value);
};

extern CVirtualMachine* g_pVirtualMachine;

class OnlineFeatures {
public:
    char pad0[0x6d24];
    void* field_6d24;
};

class EclipseGame {
public:
    static EclipseGame* Get();
    OnlineFeatures* GetOnlineFeatures();
};

class BuyDownloadMessage {
public:
    BuyDownloadMessage();
    ~BuyDownloadMessage();
    char pad0[4];
    int text[7];
};

namespace Messages {
bool Send(void* param_1, void* param_2);
}

class ScriptCommand {
public:
    int BUYDOWNLOAD(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x00666B80
int ScriptCommand::BUYDOWNLOAD(int, int)
{
    std::wstring s;
    unsigned value = 0;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return -639;
    if (s.size != 0) {
        if (EclipseGame::Get() != 0) {
            EclipseGame* g = EclipseGame::Get();
            OnlineFeatures* f = g->GetOnlineFeatures();
            void* target = f->field_6d24;
            if (target) {
                BuyDownloadMessage m;
                reinterpret_cast<std::wstring*>(m.text)->operator=(s);
                Messages::Send(&m, target);
                value = 1;
            }
        }
    }
    if (g_pVirtualMachine->StackPushInteger(value) == 0)
        return -638;
    return 0;
}
