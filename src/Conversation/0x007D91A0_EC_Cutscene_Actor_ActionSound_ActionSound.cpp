#include <windows.h>

class SoundEventInstance {
public:
    ~SoundEventInstance();
    void PinProject(bool pin);
    void Stop(unsigned char immediate);
    void Pause();
    void Resume();
};

void operator delete(void* p);

namespace std {
class wstring {
    int pad[7];
public:
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace Core {
struct InstanceList {
    void VectorRemoveValue(void* const& value);
};
}

class SoundPlayer {
public:
    char pad0[0x1b4];
    unsigned char skipped;  // +0x1b4
};

class Emitter {
public:
    char pad0[0x20];
    Core::InstanceList instances;  // +0x20
};

class Actor {
public:
    char pad0[0x150];
    SoundPlayer* player;  // +0x150
    char pad1[0x3f0 - 0x154];
    Emitter soundEmitter;  // +0x3f0
};

namespace EC {
namespace Cutscene {
namespace Actor {
class Action {
public:
    virtual ~Action();
    virtual void Update(float dt, float tLocal);
    virtual void Reset();
    virtual void Stop();
    virtual void SetPaused(bool paused);
    virtual void CollectDependencies(void* actorList);
    virtual void vf18();
    virtual void WantsSubsteps();
    virtual void OnBind();
    float start;                 // +0x4
    float stop;                  // +0x8
    unsigned char type;          // +0xC
    unsigned char category;      // +0xD
    ::Actor* actor;              // +0x10
    bool firstFrame;             // +0x14
    char pad0[3];
    int curves[4];               // +0x18 std::vector
};

class ActionSound : public Action {
public:
    virtual ~ActionSound();
    virtual void Update(float dt, float tLocal);
    virtual void Stop();
    virtual void SetPaused(bool paused);
    virtual void vf18();
    SoundEventInstance* unk28;   // +0x28
    std::wstring unk2C;          // +0x2c
    unsigned char unk48;         // +0x48
};
}
}
}

// FUNCTION: 0x007D91A0
EC::Cutscene::Actor::ActionSound::~ActionSound()
{
    if (unk28 != 0) {
        void* local = unk28;
        Emitter* em = &actor->soundEmitter;
        em->instances.VectorRemoveValue(local);
        if (actor->player->skipped == 0) {
            unk28->PinProject(true);
        } else {
            if (unk28 == 0) goto done;
            delete unk28;
        }
        unk28 = 0;
    }
done:;
}
