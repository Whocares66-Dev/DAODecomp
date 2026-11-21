// Candidate for 0x005ECB30 AddInsManager::AddFolderSource.

namespace std {
class wstring {
    int pad[7];
public:
    wstring(const wchar_t* s);
    ~wstring();
    wstring operator+(const void* right);
    wstring operator+(const wchar_t* right);
};
}

namespace ECResMan {
class ResMan {
public:
    char AddSource(std::wstring* name, bool flag, int priority, unsigned a, unsigned b, unsigned c, unsigned d);
};
ResMan* __cdecl Manager();
}

class AddInsManager {
public:
    static bool __stdcall AddFolderSource(const void* addInName, const void* subfolder, int priority, bool flag);
};

// FUNCTION: 0x005ECB30
bool __stdcall AddInsManager::AddFolderSource(const void* addInName, const void* subfolder, int priority, bool flag)
{
    bool result = false;
    if (flag) {
        bool ok = ECResMan::Manager()->AddSource(&(std::wstring(L"ADDINS:") + addInName + L"\\" + subfolder), true, priority, 0, 0, 0, 0) != 0;
        if (ok) {
            result = true;
        } else {
            ok = ECResMan::Manager()->AddSource(&(std::wstring(L"BUILD_ADDINS:") + addInName + L"\\" + subfolder), true, priority + 10000, 0, 0, 0, 0) != 0;
            if (ok) {
                result = true;
            }
        }
    } else {
        bool ok = ECResMan::Manager()->AddSource(&(std::wstring(L"ADDINS:") + addInName + L"\\" + subfolder), false, priority, 0, 0, 0, 0) != 0;
        if (ok) {
            result = true;
        } else {
            ok = ECResMan::Manager()->AddSource(&(std::wstring(L"BUILD_ADDINS:") + addInName + L"\\" + subfolder), false, priority + 10000, 0, 0, 0, 0) != 0;
            if (ok) {
                result = true;
            }
        }
    }
    return result;
}
