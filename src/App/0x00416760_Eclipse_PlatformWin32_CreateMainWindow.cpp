#include <windows.h>

namespace std {
class wstring {
public:
    wstring();
    wstring(const char* text);
    ~wstring();
    wstring& operator=(const wstring& other);
    int unk0;
    union {
        wchar_t* ptr;
        wchar_t buf[8];
    } storage;
    int size;
    unsigned int capacity;
};
}

namespace SmartData {
class Attribute {
public:
    int Get();
};
}

class Stub {
public:
    bool GetByte_0xC();
};

class CClientOptions {
public:
    char pad0[0x410];
    unsigned char unk410;
    char pad1[0x420 - 0x411];
    int attr420[4];
    int attr430[4];
};

extern CClientOptions* g_ClientOptions;

namespace Eclipse {
class PlatformWin32 {
public:
    bool CreateMainWindow();
    void* MakeWindow(int a, int b);
    void LoadCursors();
    static LRESULT CALLBACK WindowProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);

    char pad0[4];
    WNDCLASSEXW wc;      // +0x04
    char pad1[0x44 - 0x34];
    void* hInst44;       // +0x44
    void* unk48;         // +0x48 hwnd
    void* hIcon4C;       // +0x4C
    void* unk50;
    void* unk54;
    int pad2;
    bool unk5C;
    char pad3[2];
    bool fullscreen;     // +0x5F
};
}

// FUNCTION: 0x00416760
bool Eclipse::PlatformWin32::CreateMainWindow()
{
    if (!unk5C) {
        memset(&wc, 0, 0x30);
        wc.cbSize = 0x30;
        wc.style = 0xb;
        wc.lpfnWndProc = WindowProc;
        wc.cbClsExtra = 0;
        wc.cbWndExtra = 0;
        wc.hInstance = (HINSTANCE)hInst44;
        wc.hIcon = (HICON)hIcon4C;
        wc.hCursor = 0;
        wc.hbrBackground = (HBRUSH)GetStockObject(4);
        wc.lpszMenuName = 0;
        wc.lpszClassName = L"DragonAge";
        if (!RegisterClassExW(&wc)) {
            return false;
        }
        unk5C = true;
    }

    CClientOptions* pCVar1 = g_ClientOptions;
    void* hwnd = MakeWindow(((SmartData::Attribute*)pCVar1->attr420)->Get(),
                            ((SmartData::Attribute*)pCVar1->attr430)->Get());
    unk48 = hwnd;
    unk50 = (void*)((SmartData::Attribute*)pCVar1->attr420)->Get();
    unk54 = (void*)((SmartData::Attribute*)pCVar1->attr430)->Get();
    bool bVar2 = ((Stub*)&pCVar1->unk410)->GetByte_0xC();
    fullscreen = bVar2;

    if (hwnd == 0) {
        return false;
    }
    std::wstring s;
    s = "Dragon Age";
    wchar_t* p = s.storage.ptr;
    if (s.capacity < 8) {
        p = s.storage.buf;
    }
    SetWindowTextW((HWND)unk48, p);
    LoadCursors();
    return true;
}
