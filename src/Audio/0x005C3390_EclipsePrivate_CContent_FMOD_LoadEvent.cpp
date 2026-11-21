// Candidate for 0x005C3390 EclipsePrivate::CContent_FMOD::LoadEvent.

namespace std {
struct wstring {
    wstring();
    __forceinline const wstring& self() const { return *this; }
    wstring(const char* text);
    ~wstring();
    wstring& operator=(const wstring& other);
    int pad[7];
};
}

namespace FMOD {
class EventCategory;
class Event;
class Event {
public:
    static int __stdcall getPropertyByIndex(Event* ev, int index, void* value, int zero);
    static int __stdcall setPropertyByIndex(Event* ev, int index, void* value, int zero);
    static int __stdcall getCategory(Event* ev, EventCategory** out);
};
}

extern int g_fmodEventSystem;
extern bool g_fmodUp;

namespace EclipsePrivate {
class CContent_FMOD {
public:
    bool GetEventFromSystem(int needChannels);
    bool LoadEvent(const std::wstring* name, unsigned int flag, unsigned char b);
    int pad0[7];
    std::wstring eventPath;
    int pad1[0x15];
    std::wstring unk8C;
    FMOD::Event* unkA8;
    int pad2[7];
    int soundDefIndex;
    unsigned char unkCC;
    unsigned char unkCD;
    char pad3[2];
    float unkD0;
    float unkD4;
    float unkD8;
    int unkDC;
};
}

// FUNCTION: 0x005C3390
bool EclipsePrivate::CContent_FMOD::LoadEvent(const std::wstring* name, unsigned int flag, unsigned char b)
{
    FMOD::EventCategory* cat;
    if (g_fmodEventSystem != 0 && g_fmodUp) {
        soundDefIndex = -1;
        eventPath = *name;
        int needCh = 0;
        if ((unsigned char)flag) needCh = 1;
        if (!GetEventFromSystem(needCh)) {
            eventPath = std::wstring().self();
            goto done;
        }
        {
            unkCD = b;
            name = 0;
            int r = FMOD::Event::getPropertyByIndex(unkA8, 0x25, &name, 0);
            if (!r && (int)name < 0x22) {
                name = (const std::wstring*)0x22;
                FMOD::Event::setPropertyByIndex(unkA8, 0x25, &name, 0);
            }
            FMOD::Event::getPropertyByIndex(unkA8, 3, &unkD0, 0);
            r = FMOD::Event::getCategory(unkA8, &cat);
            if (!r) {
                
                typedef int (__stdcall *GetNameFn)(FMOD::EventCategory*, int, const char**);
                r = ((GetNameFn)(*(void***)cat)[0])(cat, r, (const char**)&flag);
                if (!r) {
                    std::wstring tmp((const char*)flag);
                    unk8C = tmp;
                }
            }
            return r == 0 ? 1 : 0;
        }

    }
    done: return false;
}




