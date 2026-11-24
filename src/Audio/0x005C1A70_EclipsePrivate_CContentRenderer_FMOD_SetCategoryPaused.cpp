#include <windows.h>
#ifndef WIN32
#define WIN32
#endif
#include <fmod_event.hpp>

extern FMOD::EventSystem* g_fmodEventSystem;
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
    bool SetCategoryPaused(int id, bool paused);
};
}

// FUNCTION: 0x005C1A70
bool EclipsePrivate::CContentRenderer_FMOD::SetCategoryPaused(int id, bool paused)
{
    FMOD::EventCategory* category;
    FmodName name(id);
    const char* s = *(const char**)name.buf;
    if (name.cap < 16) {
        s = name.buf;
    }
    FMOD::EventSystem* sys = g_fmodEventSystem;
    FMOD_RESULT r = sys->getCategory(s, &category);
    if (r == FMOD_OK) {
        bool ok = category->setPaused(paused) == FMOD_OK;
        return ok;
    }
    return false;
}
