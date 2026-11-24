#include "ECBase/ECString.h"

namespace ECResMan { struct ResMan { bool ResolveFilePath(ECBase::ECString*); }; ResMan* Manager(); }
namespace ECFileAccess { struct Aliases { static Aliases* Get(); const ECBase::ECString& Find(const ECBase::ECString*); }; }
ECBase::ECString ConcatWString(const wchar_t*, const ECBase::ECString&);
class RIMTree { public: char pad[0x60]; ECBase::ECString addinFolder; ECBase::ECString GetRimPath(const ECBase::ECString& name); };
// FUNCTION: 0x00A58590
ECBase::ECString RIMTree::GetRimPath(const ECBase::ECString& name) {
    ECBase::ECString result;
    if (addinFolder.size() == 0) {
        ECBase::ECString path = name + L".arl";
        if (ECResMan::Manager()->ResolveFilePath(&path)) {
            unsigned pos = path.rfind(L".arl");
            if (pos != -1) {
                result = static_cast<ECBase::ECString&>(path).Left(pos) + L"\\";
                goto found;
            }
        }
        result = ConcatWString(L"ENV:", name) + L"\\";
found:;
    } else {
        ECBase::ECString aliasName(L"ADDINS_ENV");
        result = addinFolder + ECFileAccess::Aliases::Get()->Find(&aliasName) + name + L"\\";
    }

    return result;
}



