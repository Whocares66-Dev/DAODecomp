#define DAO_WSTRING_CONCAT_OPERATIONS
#include "ECBase/ECString.h"

extern ECBase::ECString g_emptyString;
class CCModule {
public:
    std::wstring ForScript_GetName();
};

class CClientExoApp {
public:
    CCModule* GetModule();
};
extern CClientExoApp* g_clientExoApp;

class CreatureAbilities {
public:
    char pad0[0x104];
    ECBase::ECString moduleList;
    std::wstring GetModuleListWithCurrent();
};

// FUNCTION: 0x0062A3B0
std::wstring CreatureAbilities::GetModuleListWithCurrent()
{
    std::wstring name = g_clientExoApp->GetModule()->ForScript_GetName();
    if (moduleList.find(name, 0) == ~0u) {
        if (moduleList != &g_emptyString && moduleList[moduleList.size() - 1] != L';') {
            moduleList = moduleList + ";";
        }
        return moduleList + name + L";";
    }
    return moduleList;
}
