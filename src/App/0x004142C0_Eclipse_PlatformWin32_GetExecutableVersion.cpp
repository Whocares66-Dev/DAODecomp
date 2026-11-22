#include <windows.h>

namespace std {
class wstring {
public:
    wstring();
    wstring(const wstring& s);
    ~wstring();
    int unk0;
    union {
        wchar_t* ptr;
        wchar_t buf[8];
    } storage;
    int size;
    unsigned capacity;
};
}

namespace ECBase {
class ECString {
public:
    std::wstring text;
    ECString* Assign(const wchar_t* s);
    static void __cdecl Format(ECString* dest, const wchar_t* format, ...);
};
}

void operator_delete(void* p);

namespace Eclipse {
class IPlatform {
public:
    IPlatform();
    virtual ~IPlatform();
    virtual bool IsWindowActive();
    virtual void CreateMainWindow();
    virtual bool DestroyMainWindow();
    virtual void vf10();
    virtual void CreateSplashScreen();
    virtual bool PumpSplashScreenMessages();
    virtual void DestroySplashScreen();
    virtual int SetForegroundWindow();
    virtual int ShowMainWindow();
    virtual bool PumpMessages(int* exitCode);
    virtual void ClipCursorToWindow();
    virtual void UnclipCursor();
    virtual void HoldCursor();
    virtual void ReleaseCursor();
    virtual void SetCursorByName();
    virtual bool GetCursorEdge(int* out);
    virtual void SetCursorClientPosition(int x, int y);
    virtual void ApplyPendingDisplayMode();
    virtual void* GetClientRect(int* out) = 0;
    virtual void SetPendingDisplayMode(int a, int b, bool windowed);
    virtual bool IsSSESupported();
    virtual void InitializePhysics() = 0;
    virtual std::wstring GetExecutableVersion();
};
}

namespace Eclipse {
class PlatformWin32 : public IPlatform {
public:
    virtual std::wstring GetExecutableVersion();
};
}

// FUNCTION: 0x004142C0
std::wstring Eclipse::PlatformWin32::GetExecutableVersion()
{
    unsigned valueLength;
    wchar_t* volatile versionText;
    wchar_t modulePath[MAX_PATH];
    DWORD infoSize;
    void* info;
    BOOL success;
    unsigned index;
    unsigned translation;

    static ECBase::ECString s_version;
    if (s_version.text.size != 0)
        return s_version.text;
    s_version.Assign(L"1.0");
    GetModuleFileNameW(NULL, modulePath, MAX_PATH);
    DWORD handle;
    infoSize = GetFileVersionInfoSizeW(modulePath, &handle);
    if (infoSize == 0)
        return s_version.text;
    info = new wchar_t[infoSize];
    success = GetFileVersionInfoW(modulePath, handle, infoSize, info);
    if (success == 0) {
        if (info != 0) {
            operator_delete(info);
        }
        return s_version.text;
    }
    translation = 0xffffffff;
    unsigned* translations;
    success = VerQueryValueW(info, L"\\VarFileInfo\\Translation", (LPVOID*)&translations, &valueLength);
    if (success != 0) {
        for (index = 0; index < valueLength / sizeof(*translations); ++index) {
            if (LOWORD(translations[index]) == MAKELANGID(LANG_ENGLISH, SUBLANG_ENGLISH_US)) {
                translation = translations[index];
                break;
            }
        }
        if (translation == 0xffffffff && valueLength) {
            translation = *translations;
        }
    }
    {
        ECBase::ECString key;
        ECBase::ECString::Format(&key,
                                 L"\\StringFileInfo\\%04X%04X\\FileVersion",
                                 translation & 0xffff, translation >> 16);

        versionText = 0;
        const wchar_t* text = key.text.storage.ptr;
        if (key.text.capacity < 8)
            text = key.text.storage.buf;
        success = VerQueryValueW(info, text, (LPVOID*)&versionText, &valueLength);
        if (success != 0) {
            s_version.Assign(versionText);
        }
        if (info != 0) {
            operator_delete(info);
        }
    }
    return s_version.text;
}
