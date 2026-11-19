#include <windows.h>

struct PlayerBody {
    char pad0[0x94];
    int state;
};

struct ActorBody {
    char pad0[0x150];
    PlayerBody* player;
};

namespace std {
struct wstring {
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

class SoundManager {
public:
    static SoundManager* Get();
    void StopByPath(std::wstring& path);
    void PlayOneShot(std::wstring& name, void* p, bool b, unsigned int* q);
};

class MovieSubsystem {
public:
    virtual void vf0();
    virtual void vf4(void* p, bool b);
    virtual void vf8();
    virtual void vfC();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24(float t);
    virtual void vf28();
};

class GraphicsDevice {
public:
    virtual void vf0();
    virtual void vf4();
    virtual void vf8();
    virtual void vfC();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C();
    virtual void vfA0();
    virtual void vfA4();
    virtual void vfA8();
    virtual void vfAC();
    virtual void vfB0();
    virtual void vfB4();
    virtual void vfB8();
    virtual void vfBC();
    virtual MovieSubsystem* GetMovieSubsystem();
};

extern GraphicsDevice* g_graphics;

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
    virtual bool WantsSubsteps();
    virtual void OnBind();
    float start;
    float stop;
    char pad0[0x10 - 0xC];
    ActorBody* actor;
    char pad1[0x28 - 0x14];
};

class ActionPlayMovie : public Action {
public:
    virtual ~ActionPlayMovie();
    virtual void Update(float dt, float tLocal);
    virtual void Reset();
    virtual void Stop();
    virtual void vf18();
    int pad2[(0x44 - 0x28) / 4];
    unsigned char unk44;
};
}
}
}

// FUNCTION: 0x007CE740
void EC::Cutscene::Actor::ActionPlayMovie::Update(float dt, float tLocal)
{
    if (actor->player->state != 5) {
        if (unk44 == 0) {
            if (tLocal < 0.001 && tLocal - dt <= 0.0) {
                MovieSubsystem* m = g_graphics->GetMovieSubsystem();
                m->vf4(pad2, false);
                {
                    std::wstring s(L"audio_categories/ducking/OnMovie");
                    SoundManager::Get()->PlayOneShot(s, 0, false, 0);
                }
                unk44 = 1;
            }
            MovieSubsystem* m2 = g_graphics->GetMovieSubsystem();
            m2->vf24(tLocal);
        } else {
            dt = stop - start;
            if (tLocal >= dt) {
                Stop();
                return;
            }
            MovieSubsystem* m3 = g_graphics->GetMovieSubsystem();
            m3->vf24(tLocal);
        }
    }
}
