#include <intrin.h>
namespace std {
class wstring {
public:
    int unk0;
    wchar_t buf[8];
    unsigned int size, capacity;
    wstring(const wchar_t* s);
    // Forward explicitly so the caller recomputes the temporary address.
    __forceinline wstring(const wchar_t* s, int) { this->std::wstring::wstring(s); }
    ~wstring();
    wstring operator+(const wchar_t* b) const;
};
}
namespace ECFileAccess {
class Aliases {
public:
    static Aliases* Get();
    const std::wstring& Find(const std::wstring& name);
};
class FileAccess {
public:
    virtual ~FileAccess();
    void* handle;
    int pad8[16];
    FileAccess(const std::wstring& path, unsigned int access, unsigned int disposition, int hint);
};
}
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
    std::wstring path = ECFileAccess::Aliases::Get()->Find(std::wstring(L"OPTIONS", 0)) + L"AddIns.xml";
    ECFileAccess::FileAccess fa(path, DAT_00AF0444, DAT_00AF0458, 2);

    if (fa.handle == (void*)-1) {
        ((EclipseGame*)this)->GetAddInManager()->CreateDefaultAddInsXml();
    } else {
        ((EclipseGame*)this)->GetAddInManager()->LoadAddIns();
        if (!skipRescan) ((EclipseGame*)this)->GetAddInManager()->ApplyChanges();
    }
}
