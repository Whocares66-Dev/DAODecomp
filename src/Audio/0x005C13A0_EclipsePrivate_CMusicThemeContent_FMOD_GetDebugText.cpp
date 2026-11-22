// Get the formatted debug text for the current music theme.
namespace std {
struct wstring {
    int _Alval;
    union {
        wchar_t _Buf[8];
        wchar_t* _Ptr;
    } _Bx;
    unsigned int _Mysize;
    unsigned int _Myres;
    wstring();
    ~wstring();
    wstring& append(const wstring& s);
    wstring& append(const wchar_t* s);
    const wchar_t* c_str() const { return _Myres >= 8 ? _Bx._Ptr : _Bx._Buf; }
    bool empty() const { return _Mysize == 0; }
};
}


namespace ECBase {
class ECString {
public:
    int pad[7];
    ~ECString() { ((std::wstring*)this)->~wstring(); }
    static ECString __thiscall FromLong(long value, const wchar_t* format);
    static void Format(void* dest, const wchar_t* format, ...);
};
}

namespace FMOD {
class Event;
class EventParameter;
class ChannelGroup;
class Event {
public:
    static int __stdcall getParameter(Event* ev, const char* name, EventParameter** out);
    static int __stdcall getPaused(Event* ev, bool* out);
    static int __stdcall getState(Event* ev, unsigned int* out);
    static int __stdcall getChannelGroup(Event* ev, ChannelGroup** out);
};
class EventParameter {
public:
    static int __stdcall getValue(EventParameter* p, float* out);
};
}

bool GetChannelGroupPositionMs(FMOD::ChannelGroup* group, unsigned int ms);

namespace EclipsePrivate {
class CMusicThemeContent_FMOD {
public:
    virtual void GetDebugText(std::wstring* out);
    bool IsMusicEventPlaying(void* event, bool needChannels);
    std::wstring unk04;
    int unk20;
    int unk24;
    int unk28;
    int unk2C;
    int unk30;
    int unk34;
    int unk38;
    int unk3C;
    int unk40;
    FMOD::Event* unk44;
    FMOD::Event* unk48;
    std::wstring unk4C;
    std::wstring unk68;
    std::wstring unk84;
    std::wstring unkA0;
    std::wstring unkBC;
    std::wstring unkD8;
    std::wstring unkF4;
    char pad110[0x18];
    int unk128;
};
}

// FUNCTION: 0x005C13A0
void EclipsePrivate::CMusicThemeContent_FMOD::GetDebugText(std::wstring* out)
{
    std::wstring s;
    ECBase::ECString::Format(&s, L"Music theme= '%s', track= '%s' ", unkBC.c_str(), unkA0.c_str());
    out->append(s);
    if (unkD8._Mysize != 0) {
        ECBase::ECString::Format(&s, L"sw to track= '%s'", unkD8.c_str());
        out->append(s);
    }
    if (unkF4._Mysize != 0) {
        ECBase::ECString::Format(&s, L"sw to theme= '%s'", unkF4.c_str());
        out->append(s);
    }
    float musicState = -2.0f;
    out->append(L"(int = ");
    {
        out->append(*(std::wstring*)&ECBase::ECString::FromLong(unk128, 0));
    }
    out->append(L")");
    if (unk44 != 0) {
        FMOD::EventParameter* p1;
        if (FMOD::Event::getParameter(unk44, "music_state", &p1) == 0)
            FMOD::EventParameter::getValue(p1, &musicState);
        if (IsMusicEventPlaying(unk44, false)) {
            float vol = -1.0f;
            FMOD::EventParameter* p2;
            if (FMOD::Event::getParameter(unk44, "volume", &p2) == 0)
                FMOD::EventParameter::getValue(p2, &vol);
            ECBase::ECString::Format(&s, L" main fdin=%2.2f ", (double)vol);
            out->append(s);
            bool paused = true;
            FMOD::Event::getPaused(unk44, &paused);
            if (paused)
                out->append(L" (paused) ");
        }
    }
    if (unk48 != 0 && IsMusicEventPlaying(unk48, false)) {
        float vol = -1.0f;
        FMOD::EventParameter* p3;
        if (FMOD::Event::getParameter(unk48, "volume", &p3) == 0)
            FMOD::EventParameter::getValue(p3, &vol);
        ECBase::ECString::Format(&s, L" combat fdin=%2.2f ", (double)vol);
        out->append(s);
        bool paused = true;
        FMOD::Event::getPaused(unk48, &paused);
        if (paused)
            out->append(L" (paused) ");
    }
    if (unk38 != 0 && IsMusicEventPlaying((void*)unk38, false))
        out->append(L" playin sting main ");
    bool b3 = IsMusicEventPlaying(unk44, false);
    bool b4 = IsMusicEventPlaying(unk44, true);
    int pos = 1;
    bool starving = false;
    if (unk44 != 0) {
        FMOD::ChannelGroup* grp;
        if (FMOD::Event::getChannelGroup(unk44, &grp) == 0)
            GetChannelGroupPositionMs(grp, (unsigned int)&pos);
        unsigned int st;
        if (FMOD::Event::getState(unk44, &st) == 0 && (st & 0x40))
            starving = true;
    }
    if (starving)
        ECBase::ECString::Format(&s, L" : STARVING! : music state= %2.1f, pPlaying = %d active = %d  pos = %d", (double)musicState, b3, b4, pos);
    else
        ECBase::ECString::Format(&s, L" : music state= %2.1f, pPlaying = %d active = %d  pos = %d", (double)musicState, b3, b4, pos);
    out->append(s);
}





