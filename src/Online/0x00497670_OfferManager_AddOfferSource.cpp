namespace std {
class wstring {
public:
    int pad[7];
    wstring(const wchar_t* text);
    ~wstring();
    wstring operator+(const wchar_t* right);
    wstring operator+(const wstring& right);
};
}

namespace ECResMan {
class ResMan {
public:
    char AddSource(const std::wstring& path, bool flag, int priority, int a4, int a5, int a6, int a7);
};
ResMan* __cdecl Manager();
}

class OfferManager {
public:
    static bool __stdcall AddOfferSource(const std::wstring* a, const std::wstring* b, int priority, bool withSubfolders);
};

// FUNCTION: 0x00497670
bool __stdcall OfferManager::AddOfferSource(const std::wstring* a, const std::wstring* b, int priority, bool withSubfolders)
{
    bool result = false;
    if (withSubfolders) {
        bool ok = ECResMan::Manager()->AddSource(std::wstring(L"OFFERS:") + *a + L"\\" + *b, true, priority, 0, 0, 0, 0) != 0;
        if (ok) { result = true; } else {
            ok = ECResMan::Manager()->AddSource(std::wstring(L"BUILD_OFFERS:") + *a + L"\\" + *b, true, priority, 0, 0, 0, 0) != 0;
            if (ok) {
                result = true;
            }
        }
    } else {
        bool ok = ECResMan::Manager()->AddSource(std::wstring(L"OFFERS:") + *a + L"\\" + *b, false, priority, 0, 0, 0, 0) != 0;
        if (ok) { result = true; } else {
            ok = ECResMan::Manager()->AddSource(std::wstring(L"BUILD_OFFERS:") + *a + L"\\" + *b, false, priority, 0, 0, 0, 0) != 0;
            if (ok) {
                result = true;
            }
        }
    }
    return result;
}

