#pragma strict_gs_check(on)
#include "ECFileAccess/FileAccess.h"
#include "ECBase/ECString.h"
namespace ECFileAccess {
class Aliases {
public:
    static Aliases* Get();
    const ECBase::ECString& Find(const ECBase::ECString& name);
};
}
class AddInsManager;
class EclipseGame {
public:
    AddInsManager* GetAddInManager();
};
class AddInsManager {
public:
    bool CreateDefaultAddInsXml();
    void ApplyChanges();
    bool LoadAddIns();
    void LoadAddInsXml(bool skipRescan);
};
extern AddInsManager g_addInsManager;
__declspec(noinline) AddInsManager* EclipseGame::GetAddInManager()
{
    return &g_addInsManager;
}
extern unsigned int DAT_00AF0444;
extern unsigned int DAT_00AF0458;
// FUNCTION: 0x00402CE0
void AddInsManager::LoadAddInsXml(bool skipRescan)
{
    ECBase::ECString path = ECFileAccess::Aliases::Get()->Find(L"OPTIONS") + L"AddIns.xml";
    ECFileAccess::FileAccess fa(path, DAT_00AF0444, DAT_00AF0458, 2);

    if (fa.handle == (void*)-1) {
        ((EclipseGame*)this)->GetAddInManager()->CreateDefaultAddInsXml();
    } else {
        ((EclipseGame*)this)->GetAddInManager()->LoadAddIns();
        if (!skipRescan) ((EclipseGame*)this)->GetAddInManager()->ApplyChanges();
    }
}
