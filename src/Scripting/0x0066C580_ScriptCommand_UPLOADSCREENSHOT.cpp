#include <windows.h>

namespace std {
class wstring {
public:
    wchar_t pad[14];
    wstring();
    ~wstring();
    wstring& operator=(const wstring& other);
};
}

class LockerUploadRequest {
public:
    int unk0;
    int unk4;
    std::wstring f08;
    int unk24[7];
    std::wstring f40;
    int unk5c;
    int unk60;
    bool flags[4];
    LockerUploadRequest();
    LockerUploadRequest(const LockerUploadRequest& other);
    ~LockerUploadRequest();
};

class CVirtualMachine {
public:
    int StackPopString(std::wstring* out);
};

class OnlineFeatures {
public:
    int QueueLockerUpload(LockerUploadRequest req);
};

class EclipseGame {
public:
    static EclipseGame* Get();
    OnlineFeatures* GetOnlineFeatures();
};

extern CVirtualMachine* g_pVirtualMachine;

class ScriptCommand {
public:
    int UPLOADSCREENSHOT(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x0066C580
int ScriptCommand::UPLOADSCREENSHOT(int, int)
{
    int tmp = 0;
    std::wstring a;
    std::wstring b;
    std::wstring c;
    if (g_pVirtualMachine->StackPopString(&a) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopString(&b) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopString(&c) == 0)
        return -639;
    if (EclipseGame::Get() != 0) {
    LockerUploadRequest req;
    req.f08 = a;
    req.unk60 = 0;
    req.f40 = c;
    req.flags[0] = true;
    req.flags[2] = true;
    EclipseGame::Get()->GetOnlineFeatures()->QueueLockerUpload(req);
    }
    return 0;
}


