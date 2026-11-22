#include <windows.h>
#include "LockerUploadRequest.h"  // verified class header (tools/adopt.py)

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

#pragma strict_gs_check(on)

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
    req.name8 = a;
    req.unk60 = 0;
    req.name40 = c;
    req.unk64 = true;
    req.unk66 = true;
    EclipseGame::Get()->GetOnlineFeatures()->QueueLockerUpload(req);
    }
    return 0;
}


