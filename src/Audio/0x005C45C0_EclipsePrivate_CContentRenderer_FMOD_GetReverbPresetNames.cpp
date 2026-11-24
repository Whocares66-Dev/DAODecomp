#include <windows.h>
#ifndef WIN32
#define WIN32
#endif
#include <fmod_event.hpp>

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

extern FMOD::EventSystem* g_fmodEventSystem;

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
    FMOD_REVERB_PROPERTIES buf;
    char* name;
    FMOD::EventSystem* sys = g_fmodEventSystem;
    if (sys != 0) {
        bool done = false;
        i = 0;
        while (!done) {
            FMOD_RESULT r = sys->getReverbPresetByIndex(i, &buf, &name);
            if (r != FMOD_OK) {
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
