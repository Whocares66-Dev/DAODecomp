namespace std {
struct wstring {
    wstring();
    wstring(const char* text);
    ~wstring();
    void operator=(const wstring& other);
    int pad[7];
};
}

namespace FMOD {
class EventGroup;
class Event {
public:
    static int __stdcall getParentGroup(Event* self, EventGroup** out);
};
}

namespace EclipsePrivate {
class CContent_FMOD {
public:
    bool GetGroupName(void* outName);
    int pad0[0x2A];
    int unkA8;
};
}

// FUNCTION: 0x005BF890
bool EclipsePrivate::CContent_FMOD::GetGroupName(void* outName)
{
    FMOD::EventGroup* group;
    char* name;
    int idx;
    if (unkA8 != 0) {
        if (FMOD::Event::getParentGroup((FMOD::Event*)unkA8, &group) == 0) {
            typedef int (__stdcall *GetInfoFn)(void*, int*, char**);
            if (((GetInfoFn)(*(void***)group)[0])(group, &idx, &name) == 0) {
                std::wstring tmp(name);
                *(std::wstring*)outName = tmp;
                return true;
            }
        }
    }
    return false;
}
