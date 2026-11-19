#include <windows.h>

extern void* g_fmodEventSystem;
void __cdecl operator delete(void* p) throw();

namespace EclipsePrivate {

class FmodNameSource {
public:
    void FUN_004C3AE0(void* out);
};

struct FmodName {
    int header;
    char buf[16];
    unsigned size;
    unsigned cap;
    __forceinline FmodName(int id) {
        reinterpret_cast<FmodNameSource*>(id)->FUN_004C3AE0(this);
    }
    ~FmodName() throw() {
        if (cap >= 16) {
            ::operator delete(*(void**)buf);
        }
    }
};

class CContentRenderer_FMOD {
public:
    bool SetCategoryPaused(int id, int paused);
};
}

typedef int (__stdcall *FmodGetCategoryFn)(void* self, const char* name, void** out);
typedef int (__stdcall *FmodSetPausedFn)(void* self, int paused);

// FUNCTION: 0x005C1A70
bool EclipsePrivate::CContentRenderer_FMOD::SetCategoryPaused(int id, int paused)
{
    void* category;
    FmodName name(id);
    const char* s = *(const char**)name.buf;
    if (name.cap < 16) {
        s = name.buf;
    }
    void* sys = g_fmodEventSystem;
    int r = ((FmodGetCategoryFn)(*(void***)sys)[14])(sys, s, &category);
    if (r == 0) {
        void** cvt = *(void***)category;
        bool ok = ((FmodSetPausedFn)cvt[11])(category, paused) == 0;
        return ok;
    }
    return false;
}
