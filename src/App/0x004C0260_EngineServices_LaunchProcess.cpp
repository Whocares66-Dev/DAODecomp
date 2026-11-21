extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
#include <windows.h>
#include <string.h>

void* operator new[](unsigned int size);
void operator delete(void* p);

namespace std {
class wstring {
public:
    int pad0;
    int inl[4];
    unsigned size;
    unsigned cap;
    const wchar_t* c_str() const {
        if (cap >= 8) return *(const wchar_t* const*)&inl[0];
        return (const wchar_t*)&inl[0];
    }
};
}

class EngineServices {
public:
    static void __stdcall LaunchProcess(const std::wstring& app, const std::wstring& cmd, bool postQuit);
    unsigned char pad0[0xe8];
};

// FUNCTION: 0x004C0260
void __stdcall EngineServices::LaunchProcess(const std::wstring& app, const std::wstring& cmd, bool postQuit)
{
    PROCESS_INFORMATION pi;
    STARTUPINFOW si;
    memset(&si, 0, sizeof(si));
    si.cb = sizeof(si);
    memset(&si, 0, sizeof(pi));
    unsigned len = cmd.size;
    wchar_t* buf = new wchar_t[len + 1];
    const wchar_t* s = cmd.c_str();
    wchar_t* d = buf;
    wchar_t c;
    do {
        c = *s;
        *d = c;
        ++s;
        ++d;
    } while (c != 0);
    buf[cmd.size] = 0;
    BOOL ok = CreateProcessW(app.c_str(), buf, NULL, NULL, FALSE, 0, NULL, NULL, &si, &pi);
    if (ok && postQuit) {
        PostQuitMessage(0);
    }
    operator delete(buf);
}
