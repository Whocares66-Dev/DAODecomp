#include "ECBase/ECString.h"
#include <vector>

namespace ECResMan {
class ResMan {
public:
    char AddSource(const ECBase::ECString& name, bool flag, int priority, unsigned a, unsigned b, unsigned c, unsigned d);
};
ResMan* __cdecl Manager();
}

class AddInsManager {
public:
    static bool __stdcall AddFolderSource(const ECBase::ECString& addInName, const ECBase::ECString& subfolder, int priority, bool flag);
};

struct OnlineRec40A { int data[16]; ~OnlineRec40A(); OnlineRec40A& operator=(const OnlineRec40A&); };
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public: void RemoveAt(unsigned int index);
};
}

// From src/Resources/0x005ECB30_AddInsManager_AddFolderSource.cpp
// FUNCTION: 0x005ECB30
bool __stdcall AddInsManager::AddFolderSource(const ECBase::ECString& addInName, const ECBase::ECString& subfolder, int priority, bool flag)
{
    bool result = false;
    if (flag) {
        bool ok = ECResMan::Manager()->AddSource((ECBase::ECString(L"ADDINS:") + addInName + L"\\" + subfolder), true, priority, 0, 0, 0, 0) != 0;
        if (ok) {
            result = true;
        } else {
            ok = ECResMan::Manager()->AddSource((ECBase::ECString(L"BUILD_ADDINS:") + addInName + L"\\" + subfolder), true, priority + 10000, 0, 0, 0, 0) != 0;
            if (ok) {
                result = true;
            }
        }
    } else {
        bool ok = ECResMan::Manager()->AddSource((ECBase::ECString(L"ADDINS:") + addInName + L"\\" + subfolder), false, priority, 0, 0, 0, 0) != 0;
        if (ok) {
            result = true;
        } else {
            ok = ECResMan::Manager()->AddSource((ECBase::ECString(L"BUILD_ADDINS:") + addInName + L"\\" + subfolder), false, priority + 10000, 0, 0, 0, 0) != 0;
            if (ok) {
                result = true;
            }
        }
    }
    return result;
}

// From src/Resources/0x005F1A70_AddInsManager_EraseVectorElementAt.cpp
// FUNCTION: 0x005F1A70
template<> void ECBase::ECDynArray<OnlineRec40A>::RemoveAt(unsigned int index) {
    if (index < size()) erase(begin() + index, begin() + index + 1);
}
