struct SoundName {
    char pad0[0x14];
    int length;
};

struct SoundPlayParams {
    int flags;
    float volume;
    float pitch;
    char pad0[0xd - 0xc];
    unsigned char occludable;
    char pad1[2];
    float paramValue;
    int name;
};

class SoundEventInstance {
public:
    char pad0[0xbd];
    unsigned char occludable;
    char pad1[0xc8 - 0xbe];

    SoundEventInstance();
    ~SoundEventInstance();
    bool Resolve(void* name, bool loadProject, bool precache, int mode);
    void PinProject(bool pin);
    void Set3DPosition(void* position);
    void SetVolume(float db);
    void SetPitchOffset(float pitch);
    bool SetParameter(void* name, float value, int arg);
    bool Start(int startArg, bool cutsceneScale);
};

void operator_delete(void* p);

class SoundManager {
public:
    bool PlayOneShot(SoundName* path, void* pos, bool loadProject, SoundPlayParams* params);
};

// FUNCTION: 0x005BC7F0
bool SoundManager::PlayOneShot(SoundName* path, void* pos, bool loadProject, SoundPlayParams* params)
{
    bool result = false;
    SoundEventInstance* inst = 0;
    if (path->length == 0) {
        return false;
    } else {
        inst = new SoundEventInstance();
        if (inst->Resolve(path, loadProject, false, 0)) {
            inst->PinProject(false);
            if (pos != 0) {
                inst->Set3DPosition(pos);
            }
            bool cutscene = false;
            if (params != 0) {
                if (params->flags & 1) {
                    inst->SetVolume(params->volume);
                }
                if (params->flags & 2) {
                    inst->SetPitchOffset(params->pitch);
                }
                cutscene = (params->flags & 4) > 0;
                if (params->flags & 8) {
                    inst->occludable = params->occludable;
                }
                if (params->flags & 0x10) {
                    inst->SetParameter(&params->name, params->paramValue, 0);
                }
            }
            if (inst->Start(0, cutscene)) {
                result = true;
            }
        }
        if (!result && inst != 0) {
            inst->~SoundEventInstance();
            operator_delete(inst);
        }
    }
    return result;
}
