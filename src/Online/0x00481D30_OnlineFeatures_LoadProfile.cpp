#include "OnlineFeatures.h"
#include "ECFileAccess/Aliases.h"
#include "ECFileAccess/FileAccess.h"
#include "EngineServices.h"
#include "ECLog.h"
#include "Stub.h"

#ifdef DeleteFile
#undef DeleteFile
#endif

extern unsigned int DAT_00AF0444;
extern unsigned int DAT_00AF0458;

namespace ECFileAccess {
bool __cdecl DeleteFile(ECBase::ECString* path);
}

// FUNCTION: 0x00481D30
bool OnlineFeatures::LoadProfile()
{
    ECBase::ECString path;
    bool needDelete = false;
    path = ECFileAccess::Aliases::Get()->Find(static_cast<const ECBase::ECString&>(L"OPTIONS")) + L"Profile.dap";
    path = ECFileAccess::Aliases::Get()->Path(path);
    {
        ECFileAccess::FileAccess file(path, DAT_00AF0444, DAT_00AF0458, 2);
        if (!LoadProfileFile(&file, (int)&path)) {
            if (!Stub::ReturnFalse() && EngineServices::Get()) {
                ECLog::Log((ECLog*)EngineServices::GetLog(), L".\\OnlineFeatures.cpp", 0x14d4, 0x2e,
                    L"LoadProfile() : Failed to load profile save file: %ls", path.c_str());
            }
            if (file.handle != (void*)-1) {
                if (file.Size() == 0) {
                    needDelete = true;
                }
            }
        }
    }
    if (needDelete) {
        ECFileAccess::DeleteFile(&path);
    }
    SyncAchievementsFromAwards();
    LoadProfileOfferList();
    LoadProfileAddinList();
    return false;
}
