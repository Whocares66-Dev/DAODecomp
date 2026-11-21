namespace std {
class wstring {
public:
    unsigned unk0;
    wchar_t buffer[8];
    unsigned size;
    unsigned capacity;
    ~wstring();
    wstring& append(const wstring&);
    wstring& append(const wchar_t*);
};
}
namespace ECFileAccess {
class Aliases {
public:
    static Aliases* Get();
    const std::wstring& Find(const std::wstring& name);
};
}
namespace Resources {
std::wstring __stdcall BuildPackagePath(const std::wstring&);
std::wstring __stdcall BuildPackageFolder(const std::wstring&, const std::wstring&);
}
// FUNCTION: 0x005D5DD0
std::wstring __stdcall Resources::BuildPackageFolder(const std::wstring& package, const std::wstring& alias)
{
    std::wstring path = BuildPackagePath(package);
    if (alias.size != 0)
        path.append(ECFileAccess::Aliases::Get()->Find(alias));
    else
        path.append(L"\\");
    return path;
}
