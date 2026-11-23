#include "../../include/EclipsePrivate/CMusicThemeContent_FMOD.h"
#include <map>

// These VC8 instantiations are called out of line in the executable.
extern template __declspec(noinline) std::basic_string<wchar_t>::basic_string();
extern template __declspec(noinline) std::basic_string<wchar_t>::basic_string(const std::wstring&);
extern template __declspec(noinline) std::basic_string<wchar_t>::~basic_string();
extern template __declspec(noinline) std::wstring& std::wstring::operator=(const std::wstring&);
extern template __declspec(noinline) std::wstring& std::wstring::append(const std::wstring&);
extern template __declspec(noinline) std::wstring& std::wstring::append(const wchar_t*);
extern template __declspec(noinline) std::vector<void*>::vector(std::vector<void*>::size_type);
extern template __declspec(noinline) void std::vector<void*>::push_back(void* const&);
extern template __declspec(noinline) __declspec(nothrow) void std::vector<void*>::_Tidy();

extern unsigned short DAT_00adef14;
extern unsigned short DAT_00afed2c;
namespace ECResMan {
class ResMan {
public:
    bool ResolveFilePath(void* inOutName);
};
}

namespace ECResMan {
ResMan* Manager();
}

__forceinline void Normalize(ECBase::ECString& path, const ECBase::ECString& from, const ECBase::ECString& to) {
    path.ReplaceAll(const_cast<ECBase::ECString*>(&from), const_cast<ECBase::ECString*>(&to));
}

bool GetChannelGroupPositionMs(FMOD::ChannelGroup* group, unsigned int ms);
extern int* g_fmodEventSystem;
extern "C" __declspec(noinline) void _invalid_parameter_noinfo();

struct CategoryData {
    char pad0[0x20];
    float volume;
    char pad1[4];
    float pitch;
};

struct CategoryNode {
    char pad0[0x28];
    CategoryData* data;
};

struct CategoryHead {
    int pad0;
    CategoryNode* end;
};

struct CategoryIterator {
 CategoryHead* head;
 CategoryNode* iter;
 __forceinline CategoryNode* operator->() const {
 if (!head) _invalid_parameter_noinfo();
 if (iter == head->end) _invalid_parameter_noinfo();
 return iter;
 }
};

struct FindResult { CategoryIterator it; unsigned char found; };
struct CategoryTable : std::map<std::wstring, CategoryData*> {
    FindResult find(const ECBase::ECString& key);
};
extern CategoryTable g_audioCategoryTable;

extern std::wstring g_emptyString;

#include <stddef.h>
namespace {
typedef EclipsePrivate::CMusicThemeContent_FMOD StdLayoutClass0;
typedef char StdOffset0_unk04[offsetof(StdLayoutClass0, unk04) == 0x4 ? 1 : -1];
typedef char StdOffset0_unk20[offsetof(StdLayoutClass0, unk20) == 0x20 ? 1 : -1];
typedef char StdOffset0_unk24[offsetof(StdLayoutClass0, unk24) == 0x24 ? 1 : -1];
typedef char StdOffset0_unk28[offsetof(StdLayoutClass0, unk28) == 0x28 ? 1 : -1];
typedef char StdOffset0_unk2C[offsetof(StdLayoutClass0, unk2C) == 0x2C ? 1 : -1];
typedef char StdOffset0_unk30[offsetof(StdLayoutClass0, unk30) == 0x30 ? 1 : -1];
typedef char StdOffset0_unk34[offsetof(StdLayoutClass0, unk34) == 0x34 ? 1 : -1];
typedef char StdOffset0_unk38[offsetof(StdLayoutClass0, unk38) == 0x38 ? 1 : -1];
typedef char StdOffset0_unk3C[offsetof(StdLayoutClass0, unk3C) == 0x3C ? 1 : -1];
typedef char StdOffset0_unk40[offsetof(StdLayoutClass0, unk40) == 0x40 ? 1 : -1];
typedef char StdOffset0_unk44[offsetof(StdLayoutClass0, unk44) == 0x44 ? 1 : -1];
typedef char StdOffset0_unk48[offsetof(StdLayoutClass0, unk48) == 0x48 ? 1 : -1];
typedef char StdOffset0_unk4C[offsetof(StdLayoutClass0, unk4C) == 0x4C ? 1 : -1];
typedef char StdOffset0_unk68[offsetof(StdLayoutClass0, unk68) == 0x68 ? 1 : -1];
typedef char StdOffset0_unk84[offsetof(StdLayoutClass0, unk84) == 0x84 ? 1 : -1];
typedef char StdOffset0_unkA0[offsetof(StdLayoutClass0, unkA0) == 0xA0 ? 1 : -1];
typedef char StdOffset0_unkBC[offsetof(StdLayoutClass0, unkBC) == 0xBC ? 1 : -1];
typedef char StdOffset0_unkD8[offsetof(StdLayoutClass0, unkD8) == 0xD8 ? 1 : -1];
typedef char StdOffset0_unkF4[offsetof(StdLayoutClass0, unkF4) == 0xF4 ? 1 : -1];
typedef char StdOffset0_unk110[offsetof(StdLayoutClass0, unk110) == 0x110 ? 1 : -1];
typedef char StdOffset0_unk114[offsetof(StdLayoutClass0, unk114) == 0x114 ? 1 : -1];
typedef char StdOffset0_unk118[offsetof(StdLayoutClass0, unk118) == 0x118 ? 1 : -1];
typedef char StdOffset0_unk11C[offsetof(StdLayoutClass0, unk11C) == 0x11C ? 1 : -1];
typedef char StdOffset0_unk120[offsetof(StdLayoutClass0, unk120) == 0x120 ? 1 : -1];
typedef char StdOffset0_unk124[offsetof(StdLayoutClass0, unk124) == 0x124 ? 1 : -1];
typedef char StdOffset0_unk128[offsetof(StdLayoutClass0, unk128) == 0x128 ? 1 : -1];
typedef char StdOffset0_pad_012C[offsetof(StdLayoutClass0, pad_012C) == 0x12C ? 1 : -1];
typedef char StdOffset0_unk138[offsetof(StdLayoutClass0, unk138) == 0x138 ? 1 : -1];
typedef char StdOffset0_unk13C[offsetof(StdLayoutClass0, unk13C) == 0x13C ? 1 : -1];
typedef char StdOffset0_unk140[offsetof(StdLayoutClass0, unk140) == 0x140 ? 1 : -1];
typedef char StdOffset0_unk144[offsetof(StdLayoutClass0, unk144) == 0x144 ? 1 : -1];
typedef char StdOffset0_unk148[offsetof(StdLayoutClass0, unk148) == 0x148 ? 1 : -1];
typedef char StdOffset0_unk14C[offsetof(StdLayoutClass0, unk14C) == 0x14C ? 1 : -1];
typedef char StdOffset0_unk15C[offsetof(StdLayoutClass0, unk15C) == 0x15C ? 1 : -1];
typedef char StdOffset0_unk15D[offsetof(StdLayoutClass0, unk15D) == 0x15D ? 1 : -1];
}

// From src/Audio/0x005BFDF0_EclipsePrivate_CMusicThemeContent_FMOD_SetTrack.cpp
// FUNCTION: 0x005BFDF0
bool EclipsePrivate::CMusicThemeContent_FMOD::SetTrack(std::wstring* name, bool p2, bool p3)
{
    if (unkD8.operator==(&DAT_00adef14) && unkA0.operator==((void*)name) && unk128 == 8)
        return true;
    if (p3 || ((ECBase::ECString*)name)->operator==(&DAT_00afed2c))
        unk15C = 0;
    unkD8 = *name;
    unk15D = p2;
    return true;
}

// From src/Audio/0x005BFE60_IsMusicEventPlaying.cpp
// FUNCTION: 0x005BFE60
bool EclipsePrivate::CMusicThemeContent_FMOD::IsMusicEventPlaying(void* event, bool needChannels)
{
    if (event == 0)
        return false;
    int res = FMOD::Event::getState(event, (unsigned*)&event);
    if (res != 0)
        return false;
    unsigned char flags = *(unsigned char*)&event;
    bool result = false;
    if (needChannels != (res != 0)) {
        if (!(flags & 8))
            return false;
        if (flags & 0x10)
            result = true;
    } else {
        if (flags & 0x18)
            result = true;
    }
    if (!result)
        return false;
    return true;
}

// From src/Audio/0x005BFEA0_StopMusicEvent.cpp
// FUNCTION: 0x005BFEA0
void EclipsePrivate::CMusicThemeContent_FMOD::StopMusicEvent(void* event, bool immediate)
{
    if (event != 0) {
        FMOD::Event::setPaused(event, false);
        FMOD::Event::stop(event, immediate);
    }
}

// From src/Audio/0x005BFEC0_EclipsePrivate_CMusicThemeContent_FMOD_StopAllEvents.cpp
// FUNCTION: 0x005BFEC0
void EclipsePrivate::CMusicThemeContent_FMOD::StopAllEvents(bool param_1)
{
    StopMusicEvent(unk44, param_1);
    StopMusicEvent(unk2C, param_1);
    StopMusicEvent(unk30, param_1);
    StopMusicEvent(unk38, param_1);
    StopMusicEvent(unk34, param_1);
    StopMusicEvent(unk3C, param_1);
    StopMusicEvent(unk40, param_1);
}

// From src/Audio/0x005BFF20_EclipsePrivate_CMusicThemeContent_FMOD_SetPaused.cpp
// FUNCTION: 0x005BFF20
void EclipsePrivate::CMusicThemeContent_FMOD::SetPaused(int paused)
{
    if (unk2C != 0)
        FMOD::Event::setPaused((FMOD::Event*)unk2C, paused);
    if (unk30 != 0)
        FMOD::Event::setPaused((FMOD::Event*)unk30, paused);
    if (unk34 != 0)
        FMOD::Event::setPaused((FMOD::Event*)unk34, paused);
    if (unk38 != 0)
        FMOD::Event::setPaused((FMOD::Event*)unk38, paused);
}

// From src/Audio/0x005BFF70_SetMusicEventVolume.cpp
// FUNCTION: 0x005BFF70
void EclipsePrivate::CMusicThemeContent_FMOD::SetMusicEventVolume(void* event, float volume)
{
    if (event != 0) {
        float cur = 1.0f;
        if (FMOD::Event::getVolume(event, &cur) == 0 && cur != volume) {
            FMOD::Event::setVolume(event, volume);
        }
    }
}

// From src/Audio/0x005BFFC0_EclipsePrivate_CMusicThemeContent_FMOD_SetVolume.cpp
// FUNCTION: 0x005BFFC0
void EclipsePrivate::CMusicThemeContent_FMOD::SetVolume(float volume)
{
    unk114 = volume;
    float s;
    double v = volume * unk110;
    volume = (float)v;
    s = (float)(v * unk138);
    SetMusicEventVolume(unk44, s);
    SetMusicEventVolume(unk48, volume);
    SetMusicEventVolume(unk34, volume);
    SetMusicEventVolume(unk38, volume);
    SetMusicEventVolume(unk3C, volume);
    SetMusicEventVolume(unk40, volume);
}

// From src/Audio/0x005C0060_SetMusicEventPitch.cpp
// FUNCTION: 0x005C0060
void EclipsePrivate::CMusicThemeContent_FMOD::SetMusicEventPitch(void* event, float pitch)
{
    if (event != 0) {
        float cur = 1.0f;
        if (FMOD::Event::getPitch(event, &cur, 0) == 0 && cur != pitch) {
            FMOD::Event::setPitch(event, pitch, 0);
        }
    }
}

// From src/Audio/0x005C00B0_EclipsePrivate_CMusicThemeContent_FMOD_SetPitch.cpp
// FUNCTION: 0x005C00B0
void EclipsePrivate::CMusicThemeContent_FMOD::SetPitch(float pitch)
{
    unk11C = pitch;
    float p = pitch + unk118;
    SetMusicEventPitch(unk2C, p);
    SetMusicEventPitch(unk30, p);
    SetMusicEventPitch(unk34, p);
}

// From src/Audio/0x005C0110_SetMusicStateParameter.cpp
// FUNCTION: 0x005C0110
void EclipsePrivate::CMusicThemeContent_FMOD::SetMusicStateParameter(FMOD::Event* ev, float value)
{
    if (ev) {
        FMOD::EventParameter* p;
        if (FMOD::Event::getParameter(ev, "music_state", &p) == 0) {
            p->setValue(value);
        }
    }
}

// From src/Audio/0x005C0150_EclipsePrivate_CMusicThemeContent_FMOD_SetMusicState.cpp
// FUNCTION: 0x005C0150
bool EclipsePrivate::CMusicThemeContent_FMOD::SetMusicState(float value)
{
    int state = unk128;
    unk124 = value;
    if (state != 9 && state != 2)
    {
        SetMusicStateParameter(unk2C, value);
        SetMusicStateParameter(unk30, value);
        SetMusicStateParameter(unk34, value);
    }
    return true;
}

// From src/Audio/0x005C01B0_EclipsePrivate_CMusicThemeContent_FMOD_IsPlaying.cpp
// FUNCTION: 0x005C01B0
bool EclipsePrivate::CMusicThemeContent_FMOD::IsPlaying(bool needChannels)
{
    if (unk128 == 1) {
        return false;
    }
    if (IsMusicEventPlaying(unk44, needChannels)) {
        return true;
    }
    return IsMusicEventPlaying(unk48, needChannels) ? true : false;
}

// From src/Audio/0x005C0200_EclipsePrivate_CMusicThemeContent_FMOD_HasTrackEnded.cpp
// FUNCTION: 0x005C0200
bool EclipsePrivate::CMusicThemeContent_FMOD::HasTrackEnded()
{
    if (unk128 != 8)
        return false;
    if (unk44 != 0) {
        unsigned int state;
        if (FMOD::Event::getState(unk44, &state) == 0 && (state & 0x10) != 0)
            return false;
    }
    if (unk48 != 0) {
        unsigned int state;
        if (FMOD::Event::getState(unk48, &state) == 0 && (state & 0x10) != 0)
            return false;
    }
    return true;
}

// VC8 reproduces the string temporary offsets with GetDebugText before the strict /GS methods.
// From src/Audio/0x005C13A0_EclipsePrivate_CMusicThemeContent_FMOD_GetDebugText.cpp
// FUNCTION: 0x005C13A0
void EclipsePrivate::CMusicThemeContent_FMOD::GetDebugText(std::wstring* out)
{
    ECBase::ECString s;
    ECBase::ECString::Format(&s, L"Music theme= '%s', track= '%s' ", unkBC.c_str(), unkA0.c_str());
    out->append(s);
    if (!unkD8.empty()) {
        ECBase::ECString::Format(&s, L"sw to track= '%s'", unkD8.c_str());
        out->append(s);
    }
    if (!unkF4.empty()) {
        ECBase::ECString::Format(&s, L"sw to theme= '%s'", unkF4.c_str());
        out->append(s);
    }
    float musicState = -2.0f;
    out->append(L"(int = ");
    out->append(ECBase::ECString::FromLong(unk128, 0));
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

// From src/Audio/0x005C0D50_EclipsePrivate_CMusicThemeContent_FMOD_HasProjectFileChanged.cpp
#pragma strict_gs_check(push, on)
// FUNCTION: 0x005C0D50
bool EclipsePrivate::CMusicThemeContent_FMOD::HasProjectFileChanged()
{
    if (unk4C.empty())
        return false;
    ECBase::ECString tmp = unk4C + L".fev";
    ECBase::ECString name(tmp);
    ECResMan::Manager()->ResolveFilePath(&name);
    return name != &unk04;
}

#pragma strict_gs_check(pop)

// From src/Audio/0x005C0E20_EclipsePrivate_CMusicThemeContent_FMOD_SetTheme.cpp
#pragma strict_gs_check(push, on)
// FUNCTION: 0x005C0E20
bool EclipsePrivate::CMusicThemeContent_FMOD::SetTheme(const std::wstring& name, int delay)
{
    ECBase::ECString copy(name);
    Normalize(copy, L"\\", L"/");
    if (unkF4 == copy)
        return true;
    if (unkBC == copy && unk128 != 1)
        return true;
    int idx = copy.Find(L"/", 0);
    if (idx < 0)
        return false;
    unk4C = copy.Left(idx);
    unk68 = copy.substr(idx + 1, 0xffffffff);
    unkD8.Assign(L"");
    unkF4 = copy;
    if (delay > 0) {
        unk120 = delay;
        unk128 = 9;
    } else {
        StopAllEvents(0);
        unk128 = 2;
        unk120 = 0;
    }
    return true;
}

#pragma strict_gs_check(pop)

// From src/Audio/0x005C1010_EclipsePrivate_CMusicThemeContent_FMOD_Stop.cpp
// FUNCTION: 0x005C1010
void EclipsePrivate::CMusicThemeContent_FMOD::Stop(int unused)
{
    StopAllEvents(0);
    unk128 = 1;
    unkD8.Assign((const char*)&DAT_00adef14);
    unk120 = 0;
}

// From src/Audio/0x005C38F0_EclipsePrivate_CMusicThemeContent_FMOD_CMusicThemeContent_FMOD.cpp
// FUNCTION: 0x005C38F0
EclipsePrivate::CMusicThemeContent_FMOD::~CMusicThemeContent_FMOD()
{
    Stop(1);
    unk24 = 0;
    int* sys = g_fmodEventSystem;
    if (sys != 0) {
        std::string name = unk4C.FUN_004C3AE0();
        const char* p = name.c_str();
        int* ev;
        int r = ((int (__stdcall*)(int*, const char*, int**))((*(int**)sys)[11]))(sys, p, &ev);
        if (r == 0)
            ((void (__stdcall*)(int*))(*(int**)ev)[0])(ev);
    }
}

// From src/Audio/0x005C3A50_EclipsePrivate_CMusicThemeContent_FMOD_GetReturnToMainOnEnd.cpp
// FUNCTION: 0x005C3A50
bool EclipsePrivate::CMusicThemeContent_FMOD::GetReturnToMainOnEnd()
{
    return unk15C;
}

// From src/Audio/0x005C3A60_EclipsePrivate_CMusicThemeContent_FMOD_GetCurrentTrackName.cpp
// FUNCTION: 0x005C3A60
bool EclipsePrivate::CMusicThemeContent_FMOD::GetCurrentTrackName(std::wstring* out)
{
    *out = unkA0;
    return true;
}

// From src/Audio/0x005C3E60_EclipsePrivate_CMusicThemeContent_FMOD_UpdateVolumeAndPitch.cpp
// FUNCTION: 0x005C3E60
void EclipsePrivate::CMusicThemeContent_FMOD::UpdateVolumeAndPitch(float param_1)
{
    unk110 = 1.0f;
    FindResult res = g_audioCategoryTable.find(L"music");
    if (res.found) {
        CategoryHead* head = (CategoryHead* volatile&)res.it.head;
        if (!head) _invalid_parameter_noinfo();
        CategoryNode* iter = (CategoryNode* volatile&)res.it.iter;
        if (iter == head->end) _invalid_parameter_noinfo();
        CategoryData* data = iter->data;
        unk110 = data->volume;
        unk118 = data->pitch;
    }
    SetVolume(unk114);
    SetPitch(unk11C);
    if (unk138 < 1.0f && unk138 > 0.0f) {
        int iVar = unk13C;
        if (iVar < 1) {
            unk138 = 1.0f;
            return;
        }
        float t = (float)((double)iVar * 0.0010000000474974513);
        float r = param_1 / t + unk138;
        unk138 = r;
        if (r > 1.0f) {
            unk138 = 1.0f;
            return;
        }
        return;
    }
}

// From src/Audio/0x005C4060_EclipsePrivate_CMusicThemeContent_FMOD_Restart.cpp
// FUNCTION: 0x005C4060
void EclipsePrivate::CMusicThemeContent_FMOD::Restart()
{
    if (HasProjectFileChanged()) {
        unkD8 = g_emptyString;
        unkF4 = (unk4C + L'/') + unk68;
        StopAllEvents(0);
        unk128 = 2;
        unk120 = 0;
        unkD8 = unkA0;
        unk15D = 0;
    }
}

// From src/Audio/0x005C4680_EclipsePrivate_CMusicThemeContent_FMOD_CMusicThemeContent_FMOD.cpp
// FUNCTION: 0x005C4680
EclipsePrivate::CMusicThemeContent_FMOD::CMusicThemeContent_FMOD() : unk14C(0)
{
    unk124 = 0.0f;
    unk44 = 0;
    unk2C = 0;
    unk110 = 1.0f;
    unk30 = 0;
    unk114 = 1.0f;
    unk48 = 0;
    unk34 = 0;
    unk118 = 0.0f;
    unk38 = 0;
    unk11C = 0.0f;
    unk24 = 0;
    unk28 = 0;
    unk128 = 0;
    unk120 = 0;
    unk138 = 1.0f;
    unk13C = 0;
    unk140 = 0;
    unk144 = 0;
    unk15C = 0;
    unk15D = 0;
    unk3C = 0;
    unk40 = 0;
    unk20 = 0;
    unk148 = 0;
}

// From src/Audio/0x005C47D0_EclipsePrivate_CMusicThemeContent_FMOD_CollectSyncPoints.cpp
// FUNCTION: 0x005C47D0
bool EclipsePrivate::CMusicThemeContent_FMOD::CollectSyncPoints(FMOD::ChannelGroup* group)
{
    int numChannels;
    struct Locals { int numGroups; FMOD::Channel* channel; FMOD::SyncPoint* point; unsigned int value; FMOD::ChannelGroup* g; } local;
    int numSyncPoints;
    FMOD::Sound* sound;
    int i;

    if (group == 0)
        return false;
    if (FMOD::ChannelGroup::getNumChannels(group, &numChannels) != 0)
        return false;
    for (i = 0; i < numChannels; ++i) {
        if (FMOD::ChannelGroup::getChannel(group, i, &local.channel) == 0 && local.channel != 0) {
            int r = FMOD::Channel::getCurrentSound(local.channel, &sound);
            numSyncPoints = 0;
            if (r != 0)
                return false;
            if (FMOD::Sound::getNumSyncPoints(sound, &numSyncPoints) != 0)
                return false;
            for (i = 0; i < numSyncPoints; ++i) {
                FMOD::Sound::getSyncPoint(sound, i, &local.point);
                FMOD::Sound::getSyncPointInfo(sound, local.point, 0, 0, &local.value, 1);
                unk14C.push_back(*(void**)&local.value);
            }
            return true;
        }
    }
    if (FMOD::ChannelGroup::getNumGroups(group, &local.numGroups) != 0)
        return false;
    for (i = 0; i < local.numGroups; ++i) {
        if (FMOD::ChannelGroup::getGroup(group, i, &local.g) == 0 && local.g != 0)
            return CollectSyncPoints(local.g);
    }
    return false;
}
