#include <windows.h>
#include <new>



class Core {
public:
    template<class T> void VectorRemoveValue(const T& value);
};

class SoundEventInstance {
public:
    char pad0[200];
    SoundEventInstance();
    ~SoundEventInstance();
    bool Resolve(void* name, bool loadProject, bool precache, int mode);
    void PinProject(bool pin);
    void SetVolume(float db);
    void SetPitchOffset(float pitch);
    bool SetParameter(void* name, float value, int arg);
    bool Start(int startArg, bool cutsceneScale);
};

class SoundEmitter {
public:
    char pad0[0x20];
    Core list;
    void AttachInstance(void* instance);
};

struct SoundName {
    char pad0[0x14];
    int count;
};

struct SoundPlayParams {
    unsigned int flags;
    float volume;
    float pitch;
    char pad0[0xd - 0xc];
    unsigned char occludable;
    char pad1[2];
    float param;
};

class SoundManager {
public:
    bool PlayOnEmitter(void* path, void* emitter, void* params);
};

// FUNCTION: 0x005BC940
bool SoundManager::PlayOnEmitter(void* path, void* emitter, void* params)
{
    if (((SoundName*)path)->count == 0) {
        return false;
    }
    bool result = false;
    SoundEventInstance* inst = new SoundEventInstance();
    if (inst->Resolve(path, false, false, 0)) {
        inst->PinProject(false);
        SoundEmitter* owner = (SoundEmitter*)emitter;
        owner->AttachInstance(inst);
        SoundPlayParams* p = (SoundPlayParams*)params;
        bool cutsceneScale = false;
        if (p != 0) {
            if (p->flags & 1) {
                inst->SetVolume(p->volume);
            }
            if (p->flags & 2) {
                inst->SetPitchOffset(p->pitch);
            }
            cutsceneScale = (int)(p->flags & 4) > 0;
            if (p->flags & 8) {
                ((unsigned char*)inst)[0xbd] = p->occludable;
            }
            if (p->flags & 0x10) {
                inst->SetParameter((char*)p + 0x14, p->param, 0);
            }
        }
        if (inst->Start(0, cutsceneScale)) {
            result = true;
            goto done;
        }
        owner->list.VectorRemoveValue<void*>(inst);
    }
    if (inst != 0) {
        delete inst;
    }
done:
    return result;
}





