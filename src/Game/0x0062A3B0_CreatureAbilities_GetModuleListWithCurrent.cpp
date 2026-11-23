#include "ECBase/ECString.h"

using ECBase::ECString;

extern ECString g_emptyString;
class CCModule {
public:
    ECString ForScript_GetName();
};

class CClientExoApp {
public:
    CCModule* GetModule();
};
extern CClientExoApp* g_clientExoApp;

static inline const wchar_t& characterOrTerminator(const ECString& text, ECString::size_type index)
{
    if (index <= text.size())
        return text[index];
    return text[text.size()];
}

class CreatureAbilities {
public:
    char pad0[0x104];
    ECString moduleList;
    ECString GetModuleListWithCurrent();
};

// FUNCTION: 0x0062A3B0
ECString CreatureAbilities::GetModuleListWithCurrent()
{
    ECString name = g_clientExoApp->GetModule()->ForScript_GetName();
    if (moduleList.find(name, 0) == ECString::npos) {
        if (moduleList != &g_emptyString && characterOrTerminator(moduleList, moduleList.size() - 1) != L';') {
            struct ModuleListSeparator : ECString {
                __forceinline ModuleListSeparator() : ECString(";") {}
            };
            moduleList = moduleList + ModuleListSeparator();
        }
        return moduleList + name + L";";
    }
    return moduleList;
}
