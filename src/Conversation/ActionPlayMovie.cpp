#define DAO_WSTRING_CONCAT_OPERATIONS
#define DAO_GFF_WSTRING_OPERATIONS
#include "ECBase/ECString.h"
#undef DAO_GFF_WSTRING_OPERATIONS
#undef DAO_WSTRING_CONCAT_OPERATIONS
#include "EC/Cutscene/Actor/ActionPlayMovie.h"

class SoundManager {
public:
    static SoundManager* Get();
    void StopByPath(std::wstring& path);
    void PlayOneShot(std::wstring& name, void* p, bool b, unsigned int* q);

};

class MovieSubsystem {
public:
    virtual void vf0(void* path);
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

namespace ECResMan {
struct ResMan {
    bool ResolveFilePath(void* inOutName);
};
}

namespace ECResMan {
ResMan* Manager();
}

struct WStrBuf {
    int pad[7];
};

extern int DAT_00adef14;

#include <stddef.h>
namespace {
typedef EC::Cutscene::Actor::ActionPlayMovie StdLayoutClass0;
typedef char StdOffset0_path[offsetof(StdLayoutClass0, path) == 0x28 ? 1 : -1];
typedef char StdOffset0_unk44[offsetof(StdLayoutClass0, unk44) == 0x44 ? 1 : -1];
}

// From src/Conversation/0x007CE740_EC_Cutscene_Actor_ActionPlayMovie_Update.cpp
// FUNCTION: 0x007CE740
void EC::Cutscene::Actor::ActionPlayMovie::Update(float dt, float tLocal)
{
    if (actor->player->state != 5) {
        if (unk44 == 0) {
            if (tLocal < 0.001 && tLocal - dt <= 0.0) {
                MovieSubsystem* m = g_graphics->GetMovieSubsystem();
                m->vf4(&path, false);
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

// From src/Conversation/0x007CE880_EC_Cutscene_Actor_ActionPlayMovie_Stop.cpp
// FUNCTION: 0x007CE880
void EC::Cutscene::Actor::ActionPlayMovie::Stop()
{
    if (actor->player->state != 5) {
        MovieSubsystem* m = g_graphics->GetMovieSubsystem();
        m->vf18();
        {
            std::wstring s(L"audio_categories/ducking/OnMovie");
            SoundManager::Get()->StopByPath(s);
        }
        unk44 = 0;
    }
}

// From src/Conversation/0x007CE920_EC_Cutscene_Actor_ActionPlayMovie_Reset.cpp
// FUNCTION: 0x007CE920
void EC::Cutscene::Actor::ActionPlayMovie::Reset()
{
    if (actor->player->state != 5) {
        Stop();
        MovieSubsystem* m = g_graphics->GetMovieSubsystem();
        m->vf28();
    }
}

// From src/Conversation/0x007DCF20_EC_Cutscene_Actor_ActionPlayMovie_ActionPlayMovie.cpp
// FUNCTION: 0x007DCF20
EC::Cutscene::Actor::ActionPlayMovie::ActionPlayMovie(void* reader, void* actorArg)
    : Action(static_cast<Gff4::StructReader*>(reader), static_cast<Actor*>(actorArg))
{
    actorArg = (void*)&DAT_00adef14;
    { WStrBuf local;
    void* field = ((Gff4::TemplateView*)((Gff4::StructReader*)reader)->GetTemplateView(&local))->FindFieldById(0x166c);
    void* str = ((Gff4::StructReader*)reader)->ReadStringPtr(field, &actorArg);
    ((ECBase::ECString*)&path)->Assign((const wchar_t*)str);
    }
    if (static_cast<int>(path.find(0x2e, 0)) < 0) {
        path = path + L".bik";
    }
    if (static_cast<int>(path.find(0x3a, 0)) < 0) {
        ECResMan::Manager()->ResolveFilePath(&path);
    }
    if (actor->player->state != 5) {
        MovieSubsystem* m = g_graphics->GetMovieSubsystem();
        m->vf0(&path);
    }
    unk44 = 0;
}
