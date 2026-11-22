#pragma strict_gs_check(on)
#include "ECFileAccess/FileAccess.h"
namespace std {
    wstring operator+(const wstring& a, const wchar_t* b);
}
namespace ECFileAccess {
class Aliases {
public:
    static Aliases* Get();
    const std::wstring& Find(const std::wstring& name);
};
}
// Storage adapters preserve the linked routines' construction and calling convention.
class WStringTemporary {
    wchar_t storage[sizeof(std::wstring) / sizeof(wchar_t)];
public:
    __forceinline WStringTemporary(const wchar_t* s) {
        ((std::wstring*)storage)->std::wstring::wstring(s);
    }
    __forceinline ~WStringTemporary() { ((std::wstring*)storage)->~wstring(); }
    __forceinline operator const std::wstring&() const { return *(const std::wstring*)storage; }
};
class ConcatenatedWString {
    wchar_t storage[sizeof(std::wstring) / sizeof(wchar_t)];
public:
    __forceinline ConcatenatedWString(const WStringTemporary& key, const wchar_t* b) {
        union {
            std::wstring (*function)(const std::wstring&, const wchar_t*);
            void (std::wstring::*member)(std::wstring*, const wchar_t*) const;
        } call;
        call.function = &std::operator+;
        (ECFileAccess::Aliases::Get()->Find(key).*call.member)((std::wstring*)storage, b);
    }
    __forceinline ~ConcatenatedWString() { ((std::wstring*)storage)->~wstring(); }
    __forceinline operator std::wstring&() { return *(std::wstring*)storage; }
};
class AddInsManager;
class EclipseGame {
public:
    AddInsManager* GetAddInManager();
};
class AddInsManager {
public:
    bool CreateDefaultAddInsXml();
    void ApplyChanges();
    bool LoadAddIns();
    void LoadAddInsXml(bool skipRescan);
};
extern AddInsManager g_addInsManager;
__declspec(noinline) AddInsManager* EclipseGame::GetAddInManager()
{
    return &g_addInsManager;
}
extern unsigned int DAT_00AF0444;
extern unsigned int DAT_00AF0458;
// FUNCTION: 0x00402CE0
void AddInsManager::LoadAddInsXml(bool skipRescan)
{
    ConcatenatedWString path(WStringTemporary(L"OPTIONS"), L"AddIns.xml");
    ECFileAccess::FileAccess fa(path, DAT_00AF0444, DAT_00AF0458, 2);

    if (fa.handle == (void*)-1) {
        ((EclipseGame*)this)->GetAddInManager()->CreateDefaultAddInsXml();
    } else {
        ((EclipseGame*)this)->GetAddInManager()->LoadAddIns();
        if (!skipRescan) ((EclipseGame*)this)->GetAddInManager()->ApplyChanges();
    }
}
