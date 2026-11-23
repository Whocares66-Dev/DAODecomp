// Candidate for 0x006AA940 CCCreature::PlayMovementSoundInstance.
// Keep the wide-string constructor out of line at this call site.
#pragma push_macro("__forceinline")
#define __forceinline __declspec(noinline)
#include "ECBase/ECString.h"
#pragma pop_macro("__forceinline")

class SoundEventInstance {
public:
    char pad0[0xBD];
    unsigned char occludable;     // 0xBD
    bool Stop(unsigned char immediate);
    bool GetEventPath(ECBase::ECString* outName);
    bool Resolve(void* name, bool loadProject, bool precache, int mode);
    bool SetParameter(void* name, float value, int arg);
    bool Start(int startArg, bool cutsceneScale);
    void* GetEvent();
};

class CCCreature {
public:
    char pad0[0x954];
    float unk954;               // 0x954
    bool IsControlled();
    bool PlayMovementSoundInstance(SoundEventInstance* inst, void* name, void** out);
};

struct EventPathStorage {
    __declspec(align(4)) char bytes[sizeof(ECBase::ECString)];
};
__forceinline void* operator new(size_t, EventPathStorage& storage) throw() { return &storage; }
struct EventPath {
    EventPathStorage storage;
    ECBase::ECString& value() { return *reinterpret_cast<ECBase::ECString*>(&storage); }
    __forceinline EventPath() { new (storage) ECBase::ECString; }
    __forceinline ~EventPath() { value().~ECString(); }
};

// Keep this stack storage separate from the GS-buffer path storage above:
// VC8 then places the parameter below the path, as in the original function.
struct MovementParameterStorage { int words[sizeof(ECBase::ECString) / sizeof(int)]; };
__forceinline void* operator new(size_t, MovementParameterStorage& storage) throw() { return &storage; }
struct MovementParameter {
    MovementParameterStorage storage;
    ECBase::ECString& value() { return *reinterpret_cast<ECBase::ECString*>(&storage); }
    __forceinline explicit MovementParameter(const wchar_t* s) {
        new (storage) ECBase::ECString(s);
    }
    __forceinline ~MovementParameter() { value().~ECString(); }
};
#pragma strict_gs_check(on)
// FUNCTION: 0x006AA940
bool CCCreature::PlayMovementSoundInstance(SoundEventInstance* inst, void* name, void** out)
{
    if (inst == 0)
        return false;
    inst->occludable = 1;
    if (IsControlled())
        inst->occludable = 0;
    bool stopped = inst->Stop(0);
    EventPath path;
    if (!stopped || !inst->GetEventPath(&path.value()) || (path.value() != (ECBase::ECString*)name))
        stopped = inst->Resolve(name, false, false, 0);
    if (stopped)
    {
        {
            MovementParameter walk(L"walk/run");
            inst->SetParameter((void*)&walk.value(), unk954, 0);
        }
        if (inst->Start(0, true))
        {
            *out = inst->GetEvent();
            return true;
        }
    }
    return false;
}
