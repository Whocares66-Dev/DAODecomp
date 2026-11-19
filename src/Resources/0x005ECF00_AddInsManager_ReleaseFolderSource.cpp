// Candidate for 0x005ECF00 AddInsManager::ReleaseFolderSource.

namespace std {
class wstring {
    int pad[7];
public:
    wstring(const wchar_t* s);
    ~wstring();
    wstring operator+(const void* right);
};
}

namespace ECResMan {
class ResMan {
public:
    bool ReleaseSource(const std::wstring& param_1);
};
ResMan* __cdecl Manager();
}

class AddInsManager {
public:
    static bool __stdcall ReleaseFolderSource(const void* addInName);
};

// FUNCTION: 0x005ECF00
bool __stdcall AddInsManager::ReleaseFolderSource(const void* addInName)
{
    bool failed;
    failed = !ECResMan::Manager()->ReleaseSource(std::wstring(L"ADDINS:") + addInName);
    if (failed) {
        failed = !ECResMan::Manager()->ReleaseSource(std::wstring(L"BUILD_ADDINS:") + addInName);
        if (failed) {
            return false;
        }
    }
    return true;
}
