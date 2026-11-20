#include <windows.h>

namespace std {
struct wstring {
    int unk0[7];
    wstring(const char* text);
    ~wstring();
};
template<class T>
struct vector {
    void push_back(const T& value);
};
}

struct EventSys;
struct EventSysVtbl {
    void* pad[26];
    int (__stdcall *getReverbPresetByIndex)(EventSys* sys, int index, void* buf, char** name);
};
struct EventSys {
    EventSysVtbl* vt;
};
extern EventSys* g_fmodEventSystem;

namespace EclipsePrivate {
class CContentRenderer_FMOD {
public:
    bool GetReverbPresetNames(std::vector<std::wstring>* out);
};
}

// FUNCTION: 0x005C45C0
bool EclipsePrivate::CContentRenderer_FMOD::GetReverbPresetNames(std::vector<std::wstring>* out)
{
    int i;
    int buf[31];
    char* name;
    EventSys* sys = g_fmodEventSystem;
    if (sys != 0) {
        bool done = false;
        i = 0;
        while (!done) {
            int r = sys->vt->getReverbPresetByIndex(sys, i, buf, &name);
            if (r != 0) {
                done = true;
            } else {
                {
                    std::wstring tmp(name);
                    out->push_back(tmp);
                }
                ++i;
            }
        }
        return true;
    }
    return false;
}
