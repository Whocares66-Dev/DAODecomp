#include <windows.h>

void __cdecl operator delete(void*) throw();

namespace std {
struct string {
    int hdr;
    char buf[16];
    int size;
    int res;
    ~string() throw() { if ((unsigned)res >= 16) operator delete(*(void**)buf); size = 0; res = 15; buf[0] = 0; }
    const char* c_str() const { return (unsigned)res >= 16 ? *(char* const*)buf : buf; }
};
struct wstring {
    int pad[7];
    string FUN_004C3AE0();
};
}

namespace FMOD {
class Event {
public:
    static int __stdcall stop(void* ev, int immediate);
};
}

extern int* g_fmodEventSystem;
extern char g_fmodUp;

inline bool FmodReady()
{
    return g_fmodEventSystem != 0 && g_fmodUp != 0;
}

namespace EclipsePrivate {
class CContent_FMOD {
public:
    bool GetEventFromSystem(int param_1);
    int pad0[7];
    std::wstring eventPath;
    int pad1[(0xa8 - 0x38) / 4];
    void* unkA8;
    int pad2[(0xdc - 0xac) / 4];
    int unkDC;
    __forceinline void SetEvent(void* ev)
    {
        void* old = unkA8;
        unkDC = 0;
        if (old != 0)
            FMOD::Event::stop(old, 0);
        unkA8 = ev;
    }
};
}

// FUNCTION: 0x005C1C20
bool EclipsePrivate::CContent_FMOD::GetEventFromSystem(int param_1)
{
    int* piVar = g_fmodEventSystem;
    if (piVar == 0)
        return false;
    if (g_fmodUp == 0)
        return false;
    void* ev = 0;
    std::string name = eventPath.FUN_004C3AE0();
    int ok = ((int(__stdcall*)(void*, const char*, int, void**))(*(void***)piVar)[18])(
        piVar, name.c_str(), param_1, &ev);
    if (param_1 == 4) {
        bool r = ok == 0;
        unkA8 = ev;
        return r;
    }
    if (ok != 0) {
        unkA8 = 0;
        return false;
    }
    void* old = unkA8;
    unkDC = 0;
    if (old != 0)
        FMOD::Event::stop(old, 0);
    unkA8 = ev;
    return true;
}
