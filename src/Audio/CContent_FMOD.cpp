#include "../../include/EclipsePrivate/CContent_FMOD.h"
// Word storage preserves the original temporary stack layout and /GS behavior.
// Construct and destroy the VC8 string at the same address.
namespace ECBase {
class ECString {
    unsigned words[7];
public:
    ECString(const char*);
    ECString();
    __forceinline ~ECString() { get().~basic_string(); }
    __forceinline std::wstring& get() { return *reinterpret_cast<std::wstring*>(words); }
    __forceinline operator const std::wstring&() const { return *reinterpret_cast<const std::wstring*>(words); }
    __forceinline const std::wstring& self() const { return *reinterpret_cast<const std::wstring*>(words); }
    bool operator==(const wchar_t*);
    int Find(const wchar_t*, unsigned);
    StrTemp FUN_004C3AE0() const;
};
}
class FmodStringConversion {
public:
    // This conversion returns a narrow string through the hidden result pointer.
    struct Result {
        int hdr;
        char buf[16];
        unsigned size, res;
        ~Result() throw() { if (res >= 16) ::operator delete(*(void**)buf); size=0; res=15; buf[0]=0; }
        const char* c_str() const { return res >= 16 ? *(char* const*)buf : buf; }
    };
    Result FUN_004C3AE0();
};

int __stdcall FMODEventCallback(void* event, int type, void* param1, void* param2, void* userData);





class Vector3 {
public:
    static Vector3* Normalized(Vector3* __restrict out, const Vector3* v);
};

bool GetChannelGroupPositionMs(void* group, unsigned int* posMs);

bool SetChannelGroupPositionMs(FMOD::ChannelGroup* group, unsigned int ms);

void __cdecl operator delete(void*) throw();

extern int* g_fmodEventSystem;
extern unsigned char g_fmodUp;



inline bool FmodReady()
{
    return g_fmodEventSystem != 0 && g_fmodUp != 0;
}

namespace FMOD {
struct System {
    static int __stdcall update(void* sys);
};
}

struct FMODEventInfo {
    int unk0;
    int unk4;
    int lengthMs;
    int pad[10];
};

bool __cdecl GetChannelGroupSoundLengthMs(void* channelGroup, unsigned int* outLengthMs);

void* __cdecl memset(void* dst, int value, unsigned int count);

extern void* g_fmodSystem;

void __cdecl operator_delete(void* p) throw();

namespace EclipsePrivate {
class ParamSource {
public:
    void FUN_004C3AE0(void** out);
};
}

extern "C" void _ReadWriteBarrier();

extern unsigned char g_fmodUp;



template<class V> class WStringMap {
public:
    void* find(void* outResult, void* key);
    void* GetFoundValue(void* findResult);
};

struct FindResult {
    int a;
    int b;
    bool found;
};

struct FindNode {
    char pad[0x20];
    float unk20;
    float unk24;
    float unk28;
};

extern WStringMap<int> g_audioCategoryTable;

#include <stddef.h>
namespace {
typedef EclipsePrivate::CContent_FMOD StdLayoutClass0;
typedef char StdOffset0_wsA[offsetof(StdLayoutClass0, reverbPresetName) == 0x70 ? 1 : -1];
typedef char StdOffset0_unk8C[offsetof(StdLayoutClass0, unk8C) == 0x8C ? 1 : -1];
typedef char StdOffset0_unkA8[offsetof(StdLayoutClass0, unkA8) == 0xA8 ? 1 : -1];
typedef char StdOffset0_soundDefName[offsetof(StdLayoutClass0, soundDefName) == 0xAC ? 1 : -1];
typedef char StdOffset0_soundDefIndex[offsetof(StdLayoutClass0, soundDefIndex) == 0xC8 ? 1 : -1];
typedef char StdOffset0_unkCC[offsetof(StdLayoutClass0, unkCC) == 0xCC ? 1 : -1];
typedef char StdOffset0_unkCD[offsetof(StdLayoutClass0, unkCD) == 0xCD ? 1 : -1];
typedef char StdOffset0_pad_00CE[offsetof(StdLayoutClass0, pad_00CE) == 0xCE ? 1 : -1];
typedef char StdOffset0_unkD0[offsetof(StdLayoutClass0, unkD0) == 0xD0 ? 1 : -1];
typedef char StdOffset0_unkD4[offsetof(StdLayoutClass0, unkD4) == 0xD4 ? 1 : -1];
typedef char StdOffset0_unkD8[offsetof(StdLayoutClass0, unkD8) == 0xD8 ? 1 : -1];
typedef char StdOffset0_unkDC[offsetof(StdLayoutClass0, unkDC) == 0xDC ? 1 : -1];
}

// From src/Audio/0x005BE8E0_EclipsePrivate_CContent_FMOD_GetEventProperties.cpp
// FUNCTION: 0x005BE8E0
bool EclipsePrivate::CContent_FMOD::GetEventProperties(int* out, bool flag)
{
    int i;
    int count = 0;
    int result;
    int lc;
    if (unkA8 != 0) {
        result = FMOD::Event::getNumProperties(unkA8, &count);
        if (result == 0) {
            for (i = 0; i < count; ++i) {
                switch (i) {
                case 0:
                    FMOD::Event::getPropertyByIndex(unkA8, 0, out, flag);
                    break;
                case 1:
                    FMOD::Event::getPropertyByIndex(unkA8, 1, out + 1, flag);
                    break;
                default:
                    break;
                case 3:
                    FMOD::Event::getPropertyByIndex(unkA8, 3, out + 2, flag);
                    break;
                case 0xb:
                    FMOD::Event::getPropertyByIndex(unkA8, 0xb, out + 3, flag);
                    break;
                case 0xc:
                    FMOD::Event::getPropertyByIndex(unkA8, 0xc, out + 4, false);
                    break;
                case 0xe: {
                    int la;
                    out[5] = 0;
                    FMOD::Event::getPropertyByIndex(unkA8, 0xe, &la, flag);
                    if (la & 0x10) {
                        out[5] = 1;
                    }
                    break;
                }
                case 0x10: {
                    unsigned int lb;
                    *(float*)&out[7] = -1.0f;
                    *(float*)&out[8] = -1.0f;
                    FMOD::Event::getPropertyByIndex(unkA8, 0x10, &lb, flag);
                    if ((lb & 0x100000) != 0) {
                        out[6] = 1;
                    } else {
                        out[6] = ~(lb >> 0x14) & 2;
                    }
                    FMOD::Event::getPropertyByIndex(unkA8, 0x11, out + 7, flag);
                    FMOD::Event::getPropertyByIndex(unkA8, 0x12, out + 8, flag);
                    break;
                }
                case 0x13:
                    out[9] = 0;
                    FMOD::Event::getPropertyByIndex(unkA8, 0x13, &lc, flag);
                    if (lc == 0x40000) {
                        out[9] = 1;
                    }
                    break;
                case 0x14:
                    FMOD::Event::getPropertyByIndex(unkA8, 0x14, out + 10, flag);
                    break;
                case 0x15:
                    FMOD::Event::getPropertyByIndex(unkA8, 0x15, out + 11, flag);
                    break;
                case 0x16:
                    FMOD::Event::getPropertyByIndex(unkA8, 0x16, out + 12, flag);
                    break;
                case 0x19:
                    FMOD::Event::getPropertyByIndex(unkA8, 0x19, out + 13, flag);
                    break;
                case 0x24:
                    FMOD::Event::getPropertyByIndex(unkA8, 0x24, out + 17, flag);
                    break;
                case 0x25:
                    FMOD::Event::getPropertyByIndex(unkA8, 0x25, out + 18, flag);
                    break;
                case 0x22:
                    FMOD::Event::getPropertyByIndex(unkA8, 0x22, out + 15, flag);
                    break;
                case 0x26:
                    FMOD::Event::getPropertyByIndex(unkA8, 0x26, out + 16, flag);
                    break;
                case 0x2b:
                    FMOD::Event::getPropertyByIndex(unkA8, 0x2b, out + 19, flag);
                    break;
                case 0x1b:
                    FMOD::Event::getPropertyByIndex(unkA8, 0x1b, out + 14, flag);
                    break;
                }
            }
            return true;
        }
    }
    return false;
}

// From src/Audio/0x005BEC30_EclipsePrivate_CContent_FMOD_SetEventProperties.cpp
// FUNCTION: 0x005BEC30
bool EclipsePrivate::CContent_FMOD::SetEventProperties(const PropArgs* a)
{
    int count = 0;
    if (unkA8 != 0 && FMOD::Event::getNumProperties(unkA8, &count) == 0)
    {
        for (int i = 0; i < count; ++i)
        {
            switch (i)
            {
            case 1:
            {
                float tmp = -1.0f;
                FMOD::Event::getPropertyByIndex(unkA8, i, &tmp, 1);
                if (tmp != a->f4)
                    FMOD::Event::setPropertyByIndex(unkA8, i, (void*)&a->f4, 1);
                break;
            }
            case 0x12:
            {
                int flags;
                FMOD::Event::getPropertyByIndex(unkA8, 0x10, &flags, 1);
                float v = a->f20;
                if (flags & 0x4000000)
                {
                    float one = 1.0f;
                    FMOD::Event::getPropertyByIndex(unkA8, i, &one, 0);
                    v = v / one;
                }
                FMOD::Event::setPropertyByIndex(unkA8, i, &v, 1);
                break;
            }
            case 0x11:
            {
                float zero = 0.0f;
                if (a->f1C >= zero)
                    FMOD::Event::setPropertyByIndex(unkA8, i, (void*)&a->f1C, 1);
                break;
            }
            case 3:
                FMOD::Event::setPropertyByIndex(unkA8, i, (void*)&a->f8, 1);
                unkD0 = a->f8;
                break;
            case 0x24:
            {
                int v = 0;
                FMOD::Event::getPropertyByIndex(unkA8, i, &v, 1);
                if (v != a->f44)
                {
                    FMOD::Event::stop(unkA8, 1);
                    FMOD::Event::setPropertyByIndex(unkA8, i, (void*)&a->f44, 1);
                }
                break;
            }
            case 0x25:
            {
                int v = 0;
                FMOD::Event::getPropertyByIndex(unkA8, i, &v, 1);
                if (v != a->f48)
                {
                    FMOD::Event::stop(unkA8, 1);
                    FMOD::Event::setPropertyByIndex(unkA8, i, (void*)&a->f48, 1);
                }
                break;
            }
            case 0x14:
                FMOD::Event::setPropertyByIndex(unkA8, i, (void*)&a->f28, 1);
                break;
            case 0x15:
                FMOD::Event::setPropertyByIndex(unkA8, i, (void*)&a->f2C, 1);
                break;
            case 0x16:
                FMOD::Event::setPropertyByIndex(unkA8, i, (void*)&a->f30, 1);
                break;
            case 0xb:
                FMOD::Event::setPropertyByIndex(unkA8, i, (void*)&a->fC, 1);
                break;
            case 0x19:
                FMOD::Event::setPropertyByIndex(unkA8, i, (void*)&a->f34, 1);
                break;
            case 0x13:
                { int mode = 0x80000; if (a->f24 == 1) mode = 0x40000; FMOD::Event::setPropertyByIndex(unkA8, i, &mode, 1); }
                break;
            }
        }
        return true;
    }
    return false;
}

// From src/Audio/0x005BEED0_EclipsePrivate_CContent_FMOD_CContent_FMOD.cpp
// FUNCTION: 0x005BEED0
EclipsePrivate::CContent_FMOD::CContent_FMOD()
    : unkA8(0)
{
    unkD0 = 0.0f;
    unkDC = -1;
    unkD4 = 1.0f;
    unkC8 = -1;
    unkCC = 0;
    unkCD = 0;
    unkD8 = 0.0f;
}

// From src/Audio/0x005BEF80_EclipsePrivate_CContent_FMOD_GetVolume.cpp
// FUNCTION: 0x005BEF80
float EclipsePrivate::CContent_FMOD::GetVolume()
{
    return unkD4;
}

// From src/Audio/0x005BEF90_EclipsePrivate_CContent_FMOD_GetPitchOffset.cpp
// FUNCTION: 0x005BEF90
float EclipsePrivate::CContent_FMOD::GetPitchOffset()
{
    return unkD8;
}

// From src/Audio/0x005BEFA0_EclipsePrivate_CContent_FMOD_SetSoundDefIndex.cpp
// FUNCTION: 0x005BEFA0
void EclipsePrivate::CContent_FMOD::SetSoundDefIndex(int index, const std::wstring& name)
{
    soundDefIndex = index;
    soundDefName = name;
}

// From src/Audio/0x005BEFC0_EclipsePrivate_CContent_FMOD_GetSoundDefIndex.cpp
// FUNCTION: 0x005BEFC0
void EclipsePrivate::CContent_FMOD::GetSoundDefIndex(int* index, std::wstring& name)
{
    *index = soundDefIndex;
    name = soundDefName;
}

// From src/Audio/0x005BEFE0_EclipsePrivate_CContent_FMOD_SetReverbPresetName.cpp
// FUNCTION: 0x005BEFE0
void EclipsePrivate::CContent_FMOD::SetReverbPresetName(const std::wstring& name)
{
    reverbPresetName = name;
}

// From src/Audio/0x005BEFF0_EclipsePrivate_CContent_FMOD_GetEvent.cpp
// FUNCTION: 0x005BEFF0
int EclipsePrivate::CContent_FMOD::GetEvent()
{
    return (int)unkA8;
}

// From src/Audio/0x005BF0B0_EclipsePrivate_CContent_FMOD_SetCallback.cpp
// FUNCTION: 0x005BF0B0
bool EclipsePrivate::CContent_FMOD::SetCallback(bool enable)
{
    if (unkA8 != 0) {
        int result;
        if (enable) {
            result = FMOD::Event::setCallback(unkA8, (void*)FMODEventCallback, (void*)this);
        } else {
            result = FMOD::Event::setCallback(unkA8, 0, 0);
        }
        if (result == 0) {
            return true;
        }
    }
    return false;
}

// From src/Audio/0x005BF0F0_EclipsePrivate_CContent_FMOD_GetCategoryName.cpp
// FUNCTION: 0x005BF0F0
void EclipsePrivate::CContent_FMOD::GetCategoryName(std::wstring& outName) const
{
    outName = unk8C;
}

// From src/Audio/0x005BF110_EclipsePrivate_CContent_FMOD_RemoveCallbackAndStop.cpp
// FUNCTION: 0x005BF110
void EclipsePrivate::CContent_FMOD::RemoveCallbackAndStop()
{
    SetCallback(false);
    Stop(false);
}

// From src/Audio/0x005BF130_EclipsePrivate_CContent_FMOD_Play.cpp
#pragma strict_gs_check(push, on)
// FUNCTION: 0x005BF130
bool EclipsePrivate::CContent_FMOD::Play(bool startPaused)
{
    if (!g_fmodEventSystem) return false;
    if (!g_fmodUp) return false;
    {
        if (unkCD) {
            SetCallback(true);
        } else {
            SetCallback(false);
        }
        ApplyVolumeAndPitch();
        Set3DPosition((const float*)&position);
        Set3DOrientation((const float*)&orientation);
        Set3DVelocity((const float*)&velocity);
        if (startPaused) {
            unkA8->setPaused(true);
        }
        unkCC = 0;
        FMOD::EventGroup* group;
        char* name;
        if (unkA8->getParentGroup(&group) == 0 && group->vf00(0, &name) == 0) {
            ECBase::ECString wname(name);
            ECBase::ECString& s = (ECBase::ECString&)wname;
            if (s == L"gui" || s == L"music" || s == L"master") {
                unkCC = 1;
            }
        }
        if (unkA8->start()) { unkA8 = 0; return false; }
        ApplyReverbInstance(); return true;
    }
}

#pragma strict_gs_check(pop)
// From src/Audio/0x005BF530_EclipsePrivate_CContent_FMOD_Stop.cpp
// FUNCTION: 0x005BF530
bool EclipsePrivate::CContent_FMOD::Stop(bool immediate)
{
    if (unkA8 == 0) {
        return false;
    }
    if (immediate) {
        IsPlaying(true);
    }
    if (FMOD::Event::stop(unkA8, immediate) == 0) {
        return true;
    }
    return false;
}

// From src/Audio/0x005BF570_EclipsePrivate_CContent_FMOD_SetVolume.cpp
// FUNCTION: 0x005BF570
void EclipsePrivate::CContent_FMOD::SetVolume(float volume)
{
    unkD4 = volume;
}

// From src/Audio/0x005BF580_EclipsePrivate_CContent_FMOD_SetPitchOffset.cpp
// FUNCTION: 0x005BF580
void EclipsePrivate::CContent_FMOD::SetPitchOffset(float offset)
{
    unkD8 = offset;
}

// From src/Audio/0x005BF590_EclipsePrivate_CContent_FMOD_HasEvent.cpp
// FUNCTION: 0x005BF590
bool EclipsePrivate::CContent_FMOD::HasEvent(bool anyState)
{
    if (unkA8 == 0) {
        return false;
    }
    if (anyState) {
        return true;
    }
    unsigned char state;
    if (FMOD::Event::getState(unkA8, &state) != 0) {
        return false;
    }
    bool r = (bool)(~(state >> 2) & 1);
    return r;
}

// From src/Audio/0x005BF5D0_EclipsePrivate_CContent_FMOD_IsReady.cpp
// FUNCTION: 0x005BF5D0
bool EclipsePrivate::CContent_FMOD::IsReady()
{
    if (unkA8 != 0) {
        unsigned int state;
        if (unkA8->getState(&state) == 0) {
            unsigned char s = (unsigned char)state;
            if (!(s & 6)) {
                if (s & 1)
                    return true;
            }
        }
    }
    return false;
}

// From src/Audio/0x005BF600_EclipsePrivate_CContent_FMOD_FreeEvent.cpp
// FUNCTION: 0x005BF600
bool EclipsePrivate::CContent_FMOD::FreeEvent()
{
    if (unkA8 == 0)
        return true;
    void* group;
    if (FMOD::Event::getParentGroup(unkA8, &group) == 0) {
        FMOD::Event::stop(unkA8, 0);
        typedef int (__stdcall *GroupFn)(void*, FMOD::Event*, int);
        GroupFn* vt = *(GroupFn**)group;
        if (vt[2](group, unkA8, 1) == 0) {
            unkA8 = 0;
            return true;
        }
    }
    return false;
}

// From src/Audio/0x005BF660_EclipsePrivate_CContent_FMOD_Set3DOrientation.cpp
// FUNCTION: 0x005BF660
void EclipsePrivate::CContent_FMOD::Set3DOrientation(const float* forward)
{
    float len = sqrtf((forward[0] * forward[0] + forward[1] * forward[1]) + forward[2] * forward[2]);
    struct { FMOD_VECTOR pos; struct { float x, y, z, w; } orient; } locals;
    __m128 o;
    if (!(len > 1.001 || len < 0.9999)) {
        o = *(__m128*)Vector3::Normalized((Vector3*)&locals.orient, (const Vector3*)forward);
    } else {
        locals.orient.x = 0.0f;
        locals.orient.y = -1.0f;
        locals.orient.z = 0.0f;
        o = *(__m128*)&locals.orient;
    }
    *(__m128*)&locals.orient = o;
    *(__m128*)&orientation = o;
    if (HasEvent(true)) {

        locals.pos.x = locals.orient.x;
        locals.pos.y = locals.orient.y;
        locals.pos.z = locals.orient.z;
        FMOD::Event::set3DAttributes(unkA8, 0, 0, &locals.pos);
    }
}

// From src/Audio/0x005BF740_EclipsePrivate_CContent_FMOD_Set3DVelocity.cpp
// FUNCTION: 0x005BF740
void EclipsePrivate::CContent_FMOD::Set3DVelocity(const float* v)
{
    velocity = _mm_load_ps(v);
    if (HasEvent(true)) {
        float local[3] = { v[0], v[1], v[2] };
        FMOD::Event::set3DAttributes(unkA8, 0, local, 0);
    }
}

// From src/Audio/0x005BF7A0_EclipsePrivate_CContent_FMOD_GetParameterInfoByIndex.cpp
// FUNCTION: 0x005BF7A0
bool EclipsePrivate::CContent_FMOD::GetParameterInfoByIndex(int index, ParamInfo* out)
{
    if (unkA8 != 0) {
        FMOD::EventParameter* param = 0;
        int r = FMOD::Event::getParameterByIndex(unkA8, index, &param);
        if (r == 0) {
            FMOD::EventParameter::getInfo(param, 0, (char**)out);
            FMOD::EventParameter::getRange(param, &out->rangeMin, &out->rangeMax);
            FMOD::EventParameter::getSeekSpeed(param, &out->seekSpeed);
            FMOD::EventParameter::getValue(param, &out->value);
            FMOD::EventParameter::getVelocity(param, &out->velocity);
            return true;
        }
    }
    return false;
}

// From src/Audio/0x005BF820_EclipsePrivate_CContent_FMOD_SetParameterByIndex.cpp
// FUNCTION: 0x005BF820
bool EclipsePrivate::CContent_FMOD::SetParameterByIndex(int index, const void* param)
{
    if (unkA8 != 0) {
        FMOD::EventParameter* p = 0;
        if (FMOD::Event::getParameterByIndex(unkA8, index, &p) == 0) {
            const float* rec = (const float*)param;
            FMOD::EventParameter::setSeekSpeed(p, rec[4]);
            FMOD::EventParameter::setVelocity(p, rec[5]);
            FMOD::EventParameter::setValue(p, rec[1]);
            return true;
        }
    }
    return false;
}

// From src/Audio/0x005BF890_EclipsePrivate_CContent_FMOD_GetGroupName.cpp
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
                ECBase::ECString tmp(name);
                *(std::wstring*)outName = tmp;
                return true;
            }
        }
    }
    return false;
}

// From src/Audio/0x005C0500_EclipsePrivate_CContent_FMOD_CContent_FMOD.cpp
// FUNCTION: 0x005C0500
EclipsePrivate::CContent_FMOD::~CContent_FMOD()
{
    RemoveCallbackAndStop();
}

// From src/Audio/0x005C0590_EclipsePrivate_CContent_FMOD_IsPlaying.cpp
// FUNCTION: 0x005C0590
bool EclipsePrivate::CContent_FMOD::IsPlaying(bool needChannels)
{
    if (HasEvent(false)) {
        unsigned int state;
        if (FMOD::Event::getState(unkA8, &state) == 0 && (state & 4) == 0 && (state & 8) != 0) {
            if (!needChannels) {
                return true;
            }
            if ((state & 0x10) != 0) {
                return true;
            }
        }
    }
    return false;
}

// From src/Audio/0x005C05E0_EclipsePrivate_CContent_FMOD_IsValid.cpp
// FUNCTION: 0x005C05E0
bool EclipsePrivate::CContent_FMOD::IsValid()
{
    return HasEvent(false) ? true : false;
}

// From src/Audio/0x005C05F0_EclipsePrivate_CContent_FMOD_GetPlaybackPositionMs.cpp
// FUNCTION: 0x005C05F0
bool EclipsePrivate::CContent_FMOD::GetPlaybackPositionMs(unsigned long long* outMs)
{
    unsigned int group;
    unsigned int pos;
    if (HasEvent(false)) {
        if (FMOD::Event::getChannelGroup(unkA8, (void**)&group) == 0) {
            if (group != 0) {
                bool ok = GetChannelGroupPositionMs((void*)group, &pos);
                if (ok) {
                    *outMs = pos;
                }
                return ok;
            }
        }
    }
    return false;
}

// From src/Audio/0x005C0660_EclipsePrivate_CContent_FMOD_SetPlaybackPositionMs.cpp
// FUNCTION: 0x005C0660
bool EclipsePrivate::CContent_FMOD::SetPlaybackPositionMs(unsigned long long ms)
{
    if (HasEvent(false)) {
        FMOD::ChannelGroup* group;
        if (FMOD::Event::getChannelGroup(unkA8, &group) == 0 && group != 0) {
            return SetChannelGroupPositionMs(group, (unsigned int)ms);
        }
    }
    return false;
}

// From src/Audio/0x005C06B0_EclipsePrivate_CContent_FMOD_GetPositionMs.cpp
// FUNCTION: 0x005C06B0
bool EclipsePrivate::CContent_FMOD::GetPositionMs(unsigned int* outMs)
{
    if (HasEvent(false)) {
        int buf[13];
        memset(buf, 0, 0x34);
        if (FMOD::Event::getInfo(unkA8, 0, 0, buf) == 0) {
            *outMs = buf[1];
            return true;
        }
    }
    return false;
}

// From src/Audio/0x005C0710_EclipsePrivate_CContent_FMOD_GetInfo.cpp
// FUNCTION: 0x005C0710
bool EclipsePrivate::CContent_FMOD::GetInfo(float* audibility, int* numInstances, int* instancesActive)
{
    if (HasEvent(false))
    {
        FMOD::EVENT_INFO info;
        memset(&info, 0, 0x34);
        if (unkA8->getInfo(0, 0, &info) == 0)
        {
            *audibility = info.audibility;
            if (numInstances != 0)
                *numInstances = info.numInstances;
            if (instancesActive != 0)
                *instancesActive = info.instancesActive;
            return true;
        }
    }
    return false;
}

// From src/Audio/0x005C0790_EclipsePrivate_CContent_FMOD_SetCustomRolloffMaxDistance.cpp
// FUNCTION: 0x005C0790
bool EclipsePrivate::CContent_FMOD::SetCustomRolloffMaxDistance(float maxDistance)
{
    if (HasEvent(false)) {
        unsigned int flags;
        FMOD::Event::getPropertyByIndex(unkA8, 0x10, &flags, 1);
        if ((flags & 0x4000000) != 0) {
            float scale = 1.0f;
            FMOD::Event::getPropertyByIndex(unkA8, 0x12, &scale, 0);
            maxDistance = maxDistance / scale;
            int r = FMOD::Event::setPropertyByIndex(unkA8, 0x12, &maxDistance, 1);
            return r == 0;
        }
    }
    return false;
}

// From src/Audio/0x005C0820_EclipsePrivate_CContent_FMOD_Pause.cpp
// FUNCTION: 0x005C0820
bool EclipsePrivate::CContent_FMOD::Pause()
{
    if (!HasEvent(false)) {
        return false;
    }
    int result = FMOD::Event::setPaused(unkA8, 1);
    return result == 0;
}

// From src/Audio/0x005C0850_EclipsePrivate_CContent_FMOD_Resume.cpp
// FUNCTION: 0x005C0850
bool EclipsePrivate::CContent_FMOD::Resume()
{
    if (!HasEvent(false))
        return false;
    int result = FMOD::Event::setPaused(event, 0);
    return result == 0;
}

// From src/Audio/0x005C0880_EclipsePrivate_CContent_FMOD_Set3DPosition.cpp
// FUNCTION: 0x005C0880
void EclipsePrivate::CContent_FMOD::Set3DPosition(const float* pos)
{
    CContent::Set3DPosition(pos);
    if (HasEvent(true)) {
        float v[3];
        v[0] = pos[0];
        v[1] = pos[1];
        v[2] = pos[2];
        FMOD::Event::set3DAttributes(unkA8, v, 0, 0);
    }
}

// From src/Audio/0x005C08D0_EclipsePrivate_CContent_FMOD_SetOcclusion.cpp
// FUNCTION: 0x005C08D0
void EclipsePrivate::CContent_FMOD::SetOcclusion(float directOcclusion, float reverbOcclusion)
{
    this->directOcclusion = directOcclusion;
    this->reverbOcclusion = reverbOcclusion;
    if (HasEvent(true)) {
        FMOD::Event::set3DOcclusion(unkA8, directOcclusion, reverbOcclusion);
    }
}

// From src/Audio/0x005C0910_EclipsePrivate_CContent_FMOD_Set3DPanLevel.cpp
// FUNCTION: 0x005C0910
void EclipsePrivate::CContent_FMOD::Set3DPanLevel(float level)
{
    panLevel = level;
    if (HasEvent(true)) {
        FMOD::Event::setPropertyByIndex(unkA8, 0x19, &level, true);
    }
}

// From src/Audio/0x005C1C20_EclipsePrivate_CContent_FMOD_GetEventFromSystem.cpp
// FUNCTION: 0x005C1C20
bool EclipsePrivate::CContent_FMOD::GetEventFromSystem(int param_1)
{
    int* piVar = g_fmodEventSystem;
    if (piVar == 0)
        return false;
    if (g_fmodUp == 0)
        return false;
    void* ev = 0;
    FmodStringConversion::Result name = ((FmodStringConversion*)&eventPath)->FUN_004C3AE0();
    int ok = ((int(__stdcall*)(void*, const char*, int, void**))(*(void***)piVar)[18])(
        piVar, name.c_str(), param_1, &ev);
    if (param_1 == 4) {
        bool r = ok == 0;
        unkA8 = (FMOD::Event*)ev;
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
    unkA8 = (FMOD::Event*)ev;
    return true;
}

// From src/Audio/0x005C1D30_EclipsePrivate_CContent_FMOD_EnsureEventLoaded.cpp
// FUNCTION: 0x005C1D30
bool EclipsePrivate::CContent_FMOD::EnsureEventLoaded()
{
    if (!HasEvent(false)) {
        if (!GetEventFromSystem(false))
            return false;
    }
    return true;
}

// From src/Audio/0x005C1D60_EclipsePrivate_CContent_FMOD_GetLengthMs.cpp
// FUNCTION: 0x005C1D60
bool EclipsePrivate::CContent_FMOD::GetLengthMs(unsigned long long* out, bool flag)
{
    if (!HasEvent(false))
        return false;
    void* channelGroup;
    unsigned int lengthMs;
    FMOD::Event::getChannelGroup(unkA8, &channelGroup);
    if (GetChannelGroupSoundLengthMs(channelGroup, &lengthMs)) {
        *out = lengthMs;
        return true;
    }
    if (flag) {
        FMOD::Event::setPaused(unkA8, 1);
        if (FMOD::Event::start(unkA8) == 0) {
            FMOD::System::update(g_fmodSystem);
            bool ok = GetChannelGroupSoundLengthMs(channelGroup, &lengthMs);
            FMOD::Event::stop(unkA8, 1);
            FMOD::Event::setPaused(unkA8, 0);
            GetEventFromSystem(false);
            if (ok) {
                *out = lengthMs;
                return true;
            }
            return false;
        }
    }
    FMODEventInfo info;
    memset(&info, 0, 0x34);
    if (FMOD::Event::getInfo(unkA8, 0, 0, &info) == 0) {
        if (info.lengthMs < 0) {
            *out = 0;
            return true;
        }
        *out = (unsigned long long)(long long)info.lengthMs;
        return true;
    }
    return false;
}

// From src/Audio/0x005C1EB0_EclipsePrivate_CContent_FMOD_GetProperty.cpp
// FUNCTION: 0x005C1EB0
bool EclipsePrivate::CContent_FMOD::GetProperty(std::wstring* name, void* value)
{
    if (unkA8 != 0) {
        StrTemp tmp = ((const ECBase::ECString*)name)->FUN_004C3AE0();
        void* p = tmp.cap >= 0x10 ? (void*)tmp.u.ptr : (void*)tmp.u.inl;
        int r = FMOD::Event::getProperty((void*)unkA8, (const char*)p, value, 1);
        if (r == 0)
            return true;
        return false;
    }
    return false;
}

// From src/Audio/0x005C1F80_EclipsePrivate_CContent_FMOD_GetParameter.cpp
// FUNCTION: 0x005C1F80
void* EclipsePrivate::CContent_FMOD::GetParameter(void* param)
{
    if (unkA8 != 0) {
        void* out = 0;
        void* tmp;
        ((ParamSource*)param)->FUN_004C3AE0(&tmp);
        ParameterString name;
        if (unkA8->getParameter(name.res >= 16 ? *(char**)name.buf : name.buf, (FMOD::EventParameter**)&out) == 0) {
            return out;
        }
    }
    return 0;
}

// From src/Audio/0x005C32D0_EclipsePrivate_CContent_FMOD_IsAmbientVO.cpp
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

// From src/Audio/0x005C3390_EclipsePrivate_CContent_FMOD_LoadEvent.cpp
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
            eventPath = ECBase::ECString().self();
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
                    ECBase::ECString tmp((const char*)flag);
                    unk8C = tmp;
                }
            }
            return r == 0 ? 1 : 0;
        }

    }
    done: return false;
}

// From src/Audio/0x005C3530_EclipsePrivate_CContent_FMOD_SetParameter.cpp
// FUNCTION: 0x005C3530
bool EclipsePrivate::CContent_FMOD::SetParameter(void* name, float value, bool seek)
{
    if (unkA8 != 0) {
        FMOD::EventParameter* p = (FMOD::EventParameter*)GetParameter(name);
        if (p != 0) {
            if (seek) {
                float* sp = (float*)&seek;
                if (FMOD::EventParameter::getSeekSpeed(p, sp) == 0) {
                    FMOD::EventParameter::setSeekSpeed(p, 0.0f);
                    FMOD::EventParameter::setValue(p, value);
                    FMOD::EventParameter::setSeekSpeed(p, *sp);
                }
                return true;
            }
            return FMOD::EventParameter::setValue(p, value) == 0;
        }
    }
    return false;
}

// From src/Audio/0x005C35B0_EclipsePrivate_CContent_FMOD_GetParameterIndex.cpp
// FUNCTION: 0x005C35B0
int EclipsePrivate::CContent_FMOD::GetParameterIndex(void* name)
{
    if (unkA8 != 0) {
        FMOD::EventParameter* p = (FMOD::EventParameter*)GetParameter(name);
        if (p != 0) {
            if (FMOD::EventParameter::getInfo(p, &name, 0) == 0)
                return (int)name;
        }
    }
    return -1;
}

// From src/Audio/0x005C3D10_EclipsePrivate_CContent_FMOD_ApplyVolumeAndPitch.cpp
// FUNCTION: 0x005C3D10
bool EclipsePrivate::CContent_FMOD::ApplyVolumeAndPitch()
{
    if (g_fmodEventSystem == 0)
        return false;
    if (!HasEvent(false))
        return false;
    float d;
    float a;
    float volume;
    float c;
    float pitch;
    FindResult r;
    volume = 1.0f;
    FMOD::Event::getVolume(unkA8, &volume);
    a = 1.0f;
    c = 0.0f;
    d = 1.0f;
    g_audioCategoryTable.find(&r, &unk8C);
    if (r.found) {
        FindNode* n = *(FindNode**)((WStringMap<int>*)&g_audioCategoryTable)->GetFoundValue(&r);
        a = n->unk20;
        d = n->unk24;
        c = n->unk28;
    }
    if (volume != d * a * unkD4) {
        a = d * a * unkD4;
        FMOD::Event::setVolume(unkA8, a);
    }
    pitch = 0.0f;
    int res = FMOD::Event::getPitch(unkA8, &pitch, 0);
    if (pitch != unkD0 + c + unkD8) {
        float newPitch = unkD0 + c + unkD8;
        res = FMOD::Event::setPitch(unkA8, newPitch, 0);
    }
    return res == 0;
}
