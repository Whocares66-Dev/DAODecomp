#include <windows.h>
#include <string.h>
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

extern unsigned char g_fmodUp;

namespace std {
struct wstring {
    int pad[7];
    wstring& operator=(const wstring& other);
};
}

namespace ECBase {
class ECString {
public:
    int Find(const wchar_t* s, int start);
};
}

namespace FMOD {
class EventCategory {
public:
    virtual int __stdcall GetName(int flags, char** name);
};
class Event {
public:
    int __stdcall getCategory(EventCategory** out);
};
}

namespace EclipsePrivate {
class CContent_FMOD {
public:
    int pad0[7];
    std::wstring eventPath;
    int pad1[28];
    FMOD::Event* unkA8;
    bool GetEventFromSystem(int flags);
    bool IsAmbientVO(std::wstring* param);
};
}


// FUNCTION: 0x005C32D0
bool EclipsePrivate::CContent_FMOD::IsAmbientVO(std::wstring* param)
{
    if (!g_fmodUp)
        return false;
    _ReadWriteBarrier();
    std::wstring* path = param;
    char* name;
    if (((ECBase::ECString*)path)->Find(L"/VO/", 0) > 0) {
        eventPath = *path;
        if (GetEventFromSystem(4)) {
            FMOD::EventCategory* category;
            if (unkA8->getCategory(&category) == 0) {
                if (category->GetName(0, &name) == 0) {
                    if (strcmp(name, "CRambient_ss") == 0)
                        return true;
                    if (strcmp(name, "VOambient_ss") == 0)
                        return true;
                    if (strcmp(name, "VOambient") == 0)
                        return true;
                }
            }
        }
    }
    return false;
}




