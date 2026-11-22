// M2DA.h below preserves the verified classes and supplements the string
// constructors, comparison declarations, and inline string-buffer layout.
// The shared include/M2DA.h cannot yet express this function's string uses.
#include "../../scratch/0x006FBA00/M2DA.h"
#include <ResRef.h>

namespace ECResMan {
class NameList {
public:
    NameList(std::wstring);
    ~NameList();
    ECBase::ECList<ECBase::ECString> list;
};
class ResMan {
public:
    bool ListNames(NameList*, std::wstring*, std::wstring*, void*, std::wstring*);
};
ResMan* __cdecl Manager();
}

class CCModule {
public:
    std::wstring ForScript_GetName();
};
class CClientExoApp {
public:
    CCModule* GetModule();
};
extern CClientExoApp* g_clientExoApp;
extern std::wstring g_emptyString;

class CSAreaList {
public:
    char pad0[0x68];
    ResRef name;
    char padA9[0xcc - 0xa9];
    std::vector<std::wstring> prcScripts;

    int CollectPRCScripts();
    __forceinline ResRef GetResRef() const { return name; }
};

// FUNCTION: 0x006FBA00
int CSAreaList::CollectPRCScripts()
{
    ECResMan::NameList names((std::wstring()));
    M2DA parts((void*)L"PRCSCR_");
    {
        std::wstring gda(L"GDA");
        std::wstring empty(L"");
        ECResMan::Manager()->ListNames(&names, &empty, &gda, 0, &g_emptyString);
    }

    int added = parts.AddMatchingParts(&names.list, false);
    if (added == 0)
        goto finished;
    {
        int count = parts.unk44;
        int col1 = parts.M2DA::FindColumn(0xf41e4134);
        int col2 = parts.M2DA::FindColumn(0xf333fe09);
        std::wstring module;
        std::wstring area(GetResRef().ToCString());
        std::wstring script;
        for (int i = 0; i < count; ++i) {
            if (parts.M2DA::GetStringByIndices(i, col1, &module) &&
                (((ECBase::ECString*)&module)->EqualsNoCase(L"any") == true ||
                 ((ECBase::ECString*)&module)->EqualsNoCase((ECBase::ECString*)&area) == true) &&
                parts.M2DA::GetStringByIndices(i, col2, &script) == true) {
                if (((ECBase::ECString*)&script)->EqualsNoCase(L"mem000_additem") &&
                    !((ECBase::ECString*)&g_clientExoApp->GetModule()->ForScript_GetName())->EqualsNoCase(L"Single Player"))
                    continue;
                else
                    prcScripts.push_back(script);
            }
        }
    }
finished:
    return prcScripts.size();
}
