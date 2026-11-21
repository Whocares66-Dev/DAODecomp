#include <windows.h>
#include "Gff4/TemplateView.h"  // verified class header (tools/adopt.py)

namespace std {
template<class T> class vector { int data[4]; public: vector(unsigned count = 0); ~vector(); };
class wstring {
public:
    char pad0[20];
    unsigned length;
    unsigned capacity;
    wstring();
    ~wstring();
    wstring& operator=(const wstring& other);
    unsigned find(wchar_t c, unsigned pos = 0) const;
    wstring substr(unsigned pos, unsigned count) const;
};
}

class SoundEventInstance {
public:
    char pad[0xc8];
    SoundEventInstance();
    ~SoundEventInstance();
    bool Resolve(const std::wstring& name, bool loadProject, bool precache, int mode);
};

void operator delete(void* p);

class CutscenePlayer {
public:
    bool LoadSoundProject(const std::wstring& project);
};

class SoundEmitter {
public:
    void AttachInstance(SoundEventInstance* instance);
};

namespace Gff4 {

class StructReader {
public:
    TemplateView* GetTemplateView(void* out);
    unsigned char ReadByte(void* field, unsigned char* def);
    float ReadFloat(void* field, float* def);
    std::wstring ReadWStringById(unsigned int fieldId, const std::wstring& defaultText);
};
}

namespace EC {
namespace Cutscene {
class Curve;
class Actor {
public:
    char pad0[0x150];
    CutscenePlayer* player;      // +0x150
    char pad1[0x3f0 - 0x154];
    SoundEmitter soundEmitter;   // +0x3f0


    class Action {
    public:
        Action(Gff4::StructReader* reader, Actor* actor);
        void LoadCurves(Gff4::StructReader* reader);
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
        Actor* actor;              // +0x10
        bool firstFrame;             // +0x14
        char pad0[3];
        std::vector<Curve*> curves;               // +0x18 std::vector
    };

    class ActionSound : public Action {
    public:
        ActionSound(Gff4::StructReader* reader, EC::Cutscene::Actor* actor);
        virtual ~ActionSound();
        virtual void Update(float dt, float tLocal);
        virtual void Stop();
        virtual void SetPaused(bool paused);
        virtual void vf18();
        SoundEventInstance* unk28;   // +0x28
        std::wstring unk2C;          // +0x2c
        unsigned char unk48;         // +0x48
    };
};
}
}

namespace Gff4 { class TemplateView; }

EC::Cutscene::Actor::Action::Action(Gff4::StructReader* reader, Actor* actor)
    : start(0.0f), stop(0.0f), type(0xff)
{
    Gff4::StructReader* const sr = *(Gff4::StructReader* volatile*)&reader;
    unsigned char b1 = 0;
    int buf[4];
    void* f = sr->GetTemplateView(buf)->FindFieldById(0x14b4);
    type = sr->ReadByte(f, &b1);
    *(float*)&reader = 0.0f;
    f = sr->GetTemplateView(buf)->FindFieldById(0x14b5);
    start = sr->ReadFloat(f, (float*)&reader);
    *(float*)&reader = 0.0f;
    f = sr->GetTemplateView(buf)->FindFieldById(0x14b6);
    stop = sr->ReadFloat(f, (float*)&reader);
    *(unsigned char*)&reader = 0xff;
    f = sr->GetTemplateView(buf)->FindFieldById(0x14b8);
    category = sr->ReadByte(f, (unsigned char*)&reader);
    firstFrame = true;
    LoadCurves(sr);
    this->actor = actor;
}

// FUNCTION: 0x007DA670
EC::Cutscene::Actor::ActionSound::ActionSound(Gff4::StructReader* reader, EC::Cutscene::Actor* actor) : Action(reader, actor)
{
    unk28 = 0;
    unk48 = 0;
    unk2C = reader->ReadWStringById(0x1626, std::wstring());
    if (unk2C.length != 0) {
        std::wstring sub = unk2C.substr(0, unk2C.find(L'/'));
        this->actor->player->LoadSoundProject(sub);
        unk28 = new SoundEventInstance();
        if (!unk28->Resolve(unk2C, false, false, 0) && unk28 != 0) {
            delete unk28;
            unk28 = 0;
        }
        if (unk28 != 0) {
            this->actor->soundEmitter.AttachInstance(unk28);
        }
    }
}
