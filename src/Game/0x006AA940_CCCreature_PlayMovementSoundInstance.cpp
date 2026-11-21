// Candidate for 0x006AA940 CCCreature::PlayMovementSoundInstance.

namespace std {
class wstring {
public:
    int unk0;
    wchar_t buf[8];
    int size;
    int res;
    wstring();
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace ECBase {
class ECString {
public:
    int storage[7];
    ~ECString() { ((std::wstring*)this)->~wstring(); }
    ECString() { ((std::wstring*)this)->std::wstring::wstring(); }
    ECString(const wchar_t* s) { ((std::wstring*)this)->std::wstring::wstring(s); }
    bool operator!=(ECString* other);
};
}

class SoundEventInstance {
public:
    char pad0[0xBD];
    unsigned char occludable;     // 0xBD
    bool Stop(unsigned char immediate);
    bool GetEventPath(std::wstring* outName);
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

// FUNCTION: 0x006AA940
bool CCCreature::PlayMovementSoundInstance(SoundEventInstance* inst, void* name, void** out)
{
    if (inst == 0)
        return false;
    inst->occludable = 1;
    if (IsControlled())
        inst->occludable = 0;
    bool stopped = inst->Stop(0);
    std::wstring path;
    if (!stopped || !inst->GetEventPath(&path) || (*(ECBase::ECString*)&path != (ECBase::ECString*)name))
        stopped = inst->Resolve(name, false, false, 0);
    if (stopped)
    {
        {
            const ECBase::ECString& walk = ECBase::ECString(L"walk/run");
            inst->SetParameter((void*)&walk, unk954, 0);
        }
        if (inst->Start(0, true))
        {
            *out = inst->GetEvent();
            return true;
        }
    }
    return false;
}
