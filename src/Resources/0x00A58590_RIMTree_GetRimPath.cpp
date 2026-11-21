namespace std {
struct wstring {
    wstring();
    wstring(const wchar_t*);
    ~wstring();
    wstring& operator=(const wstring&);
    wstring operator+(const wchar_t*) const;
    wstring operator+(const wstring&) const;
    unsigned rfind(const wchar_t*) const;

    char pad[20]; unsigned size; unsigned res;
};
}
namespace ECBase { struct ECString : std::wstring { std::wstring Left(unsigned) const; }; }
namespace ECResMan { struct ResMan { bool ResolveFilePath(std::wstring*); }; ResMan* Manager(); }
namespace ECFileAccess { struct Aliases { static Aliases* Get(); const std::wstring& Find(const std::wstring*); }; }
std::wstring ConcatWString(const wchar_t*, const std::wstring&);
class RIMTree { public: char pad[0x60]; std::wstring addinFolder; std::wstring GetRimPath(const std::wstring& name); };
// FUNCTION: 0x00A58590
std::wstring RIMTree::GetRimPath(const std::wstring& name) {
    std::wstring result;
    if (addinFolder.size == 0) {
        std::wstring path = name + L".arl";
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
        std::wstring aliasName(L"ADDINS_ENV");
        result = addinFolder + ECFileAccess::Aliases::Get()->Find(&aliasName) + name + L"\\";
    }

    return result;
}



