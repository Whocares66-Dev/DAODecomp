#define _interlockedbittestandset _intrin_bittestandset
#define _interlockedbittestandreset _intrin_bittestandreset
#include "../../include/EclipsePrivate/CContentBank_FMOD.h"
#undef _interlockedbittestandset
#undef _interlockedbittestandreset
#define std NativeStd
#include "ECBase/ECString.h"
#undef std
struct FmodEvent; struct Event; struct Handle;
namespace FMOD { struct EventGroup; }
struct HandleVtbl {
 void (__stdcall *Release)(Handle*);
 void* slot1;
 union { int (__stdcall* slot2)(Handle*, void*, int, Event**); int (__stdcall *getGroup)(Handle*, const char*, bool, FMOD::EventGroup**); };
 int (__stdcall *GetEventAt)(Handle*, int, int, FmodEvent**);
 int (__stdcall *GetEventCount)(Handle*, int*);
 void* slots5to11[7];
 int (__stdcall *GetMemoryInfo)(Handle*, int, int, unsigned*, int);
};
struct Handle { HandleVtbl* vtbl; };
struct FmodEventVtbl { void* slot0; int (__stdcall *SetMode)(FmodEvent*, unsigned, int); };
struct FmodEvent { FmodEventVtbl* vtbl; };

struct FmodEventSystem;
struct FmodEventSystemVtbl { void* slots[9]; int (__stdcall *GetEvent)(FmodEventSystem*, const char*, int, void*); };
struct FmodEventSystem { FmodEventSystemVtbl* vtbl; };
extern FmodEventSystem* g_fmodEventSystem;
struct EventVtbl { void* slot0; int (__stdcall* slot1)(Event*, void*, int); };
struct Event { EventVtbl* vtbl; };
void __cdecl operator_delete(void*) throw();
struct PrecacheStr { int unk0; union { void* p; int sso[4]; } d; int size; unsigned int res; __forceinline ~PrecacheStr() { if (res >= 0x10) operator_delete(d.p); } };
struct SoundKey { PrecacheStr FUN_004C3AE0(); };
namespace FMOD { struct EventGroupVtbl { void* slots[11]; int (__stdcall *getProperty)(EventGroup*, const char*, void*); }; struct EventGroup { EventGroupVtbl* vtbl; }; }

// From src/Audio/0x005BF950_EclipsePrivate_CContentBank_FMOD_Unload.cpp
// FUNCTION: 0x005BF950
void EclipsePrivate::CContentBank_FMOD::Unload()
{
    if (handle) {
        handle->vtbl->Release(handle);
        handle = 0;
    }
}

// From src/Audio/0x005BF970_EclipsePrivate_CContentBank_FMOD_GetMemoryUsedKB.cpp
// FUNCTION: 0x005BF970
unsigned int EclipsePrivate::CContentBank_FMOD::GetMemoryUsedKB()
{
    if (handle) {
        unsigned int bytes = 0;
        if (handle->vtbl->GetMemoryInfo(handle, -1, -1, &bytes, 0) == 0) {
            return bytes >> 10;
        }
    }
    return 0xffffffff;
}

// From src/Audio/0x005C0940_EclipsePrivate_CContentBank_FMOD_CContentBank_FMOD.cpp
// FUNCTION: 0x005C0940
EclipsePrivate::CContentBank_FMOD::~CContentBank_FMOD()
{
    Unload();
}

// From src/Audio/0x005C1240_EclipsePrivate_CContentBank_FMOD_Precache.cpp
// FUNCTION: 0x005C1240
bool EclipsePrivate::CContentBank_FMOD::Precache(bool param_1)
{
    if (handle == 0) {
        return false;
    }
    int count;
    if (handle->vtbl->GetEventCount(handle, &count) != 0) {
        return false;
    }
    int i = 0;
    while (i < count) {
        FmodEvent* ev;
        if (handle->vtbl->GetEventAt(handle, i, 0, &ev) == 0) {
            if ((param_1 ? ev->vtbl->SetMode(ev, 2, 0) : ev->vtbl->SetMode(ev, 0, 0)) == 0) {
                ++i;
                continue;
            }
            std::wstring msg;
            ECBase::ECString::Format(&msg, (unsigned short*)L" Failed to precache fmod project %s", nameRes >= 8 ? *(unsigned short**)nameData : (unsigned short*)nameData);
            return false;
        }
        {
            std::wstring msg;
            ECBase::ECString::Format(&msg, (unsigned short*)L" Failed to precache fmod project %s", nameRes >= 8 ? *(unsigned short**)nameData : (unsigned short*)nameData);
            return false;
        }
    }
    return true;
}

// From src/Audio/0x005C2050_EclipsePrivate_CContentBank_FMOD_Load.cpp
// FUNCTION: 0x005C2050
bool EclipsePrivate::CContentBank_FMOD::Load()
{
    FmodEventSystem* fm = g_fmodEventSystem;
    if (fm == 0) {
        _ReadWriteBarrier();
        return false;
    }
    int hr;
    {
    std::wstring path;
    path = CContentBank_data.operator+(L".fev");
    hr = fm->vtbl->GetEvent(fm, path.FUN_004C3AE0().c_str(), 0, &handle);
    }
    if (hr != 0) { _ReadWriteBarrier(); return false; }
    return true;
}

// From src/Audio/0x005C2160_EclipsePrivate_CContentBank_FMOD_PrecacheGroup.cpp
// FUNCTION: 0x005C2160
bool EclipsePrivate::CContentBank_FMOD::PrecacheGroup(void* param_1, bool param_2)
{
    if (handle == 0) {
        return false;
    }
    PrecacheStr buf = ((SoundKey*)param_1)->FUN_004C3AE0();
    void* name = buf.d.p;
    if (buf.res < 0x10) {
        name = (void*)&buf.d;
    }
    Event* ev;
    int r = handle->vtbl->slot2(handle, name, 0, &ev);
    if (r == 0) {
        int rr;
        if (param_2) rr = ev->vtbl->slot1(ev, (void*)2, 0);
        else rr = ev->vtbl->slot1(ev, (void*)0, 0);
        if (rr == 0) {
            return true;
        }
        std::wstring tmp;
        void* namePtr = nameRes >= 8 ? *(void**)nameData : (void*)nameData;
        ECBase::ECString::Format((void*)&tmp, (unsigned short*)L" Failed to precache event group from fmod project %s", namePtr);
    }
    return false;
}

// From src/Audio/0x005C2290_EclipsePrivate_CContentBank_FMOD_GetGroupProperty.cpp
// FUNCTION: 0x005C2290
bool EclipsePrivate::CContentBank_FMOD::GetGroupProperty(std::wstring* groupName, std::wstring* propertyName, int* outValue)
{
    if (handle) {
        std::string narrowGroup = groupName->FUN_004C3AE0();
        FMOD::EventGroup* group;
        int result = handle->vtbl->getGroup(handle, narrowGroup.c_str(), false, &group);
        if (result == 0) {
            std::string narrowProperty = propertyName->FUN_004C3AE0();
            int value;
            result = group->vtbl->getProperty(group, narrowProperty.c_str(), &value);
            if (result == 0) {
                *outValue = value;
                return true;
            }
        }
    }
    return false;
}
