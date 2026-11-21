#include <windows.h>
#include "Gff4/TemplateView.h"  // verified class header (tools/adopt.py)

namespace std {
struct wstring {
    int pad[7];
    wstring();
    wstring(const wchar_t* s);
    ~wstring();
    int find(wchar_t c, unsigned pos);
    wstring& operator=(const wstring& s);
    wstring operator+(const wchar_t* b);
};
}

namespace ECBase {
struct ECString {
    void Assign(const wchar_t* s);
};
}

namespace ECResMan {
struct ResMan {
    bool ResolveFilePath(void* inOutName);
};
ResMan* Manager();
}

namespace Gff4 {

struct StructReader {
    void* GetTemplateView(void* out);
    void* ReadStringPtr(void* field, void* defaultValue);
};
}

struct PlayerBody {
    char pad0[0x94];
    int state;
};

struct ActorBody {
    char pad0[0x150];
    PlayerBody* player;
};

struct WStrBuf {
    int pad[7];
};

class MovieSubsystem {
public:
    virtual void vf0(void* path);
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
extern int DAT_00adef14;

namespace EC {
namespace Cutscene {
namespace Actor {
class Action {
public:
    Action(void* reader, void* actor);
    virtual ~Action();
    virtual void Update(float dt, float tLocal);
    virtual void Reset();
    virtual void Stop();
    virtual void SetPaused(bool paused);
    virtual void CollectDependencies(void* actorList);
    virtual void vf18();
    virtual bool WantsSubsteps();
    virtual void OnBind();
    char pad0[0x10 - 0x4];
    ActorBody* actor;
    char pad1[0x28 - 0x14];
};

class ActionPlayMovie : public Action {
public:
    ActionPlayMovie(void* reader, void* actor);
    virtual ~ActionPlayMovie();
    virtual void Update(float dt, float tLocal);
    virtual void Reset();
    virtual void Stop();
    virtual void vf18();
    std::wstring path;
    unsigned char unk44;
};
}
}
}

// FUNCTION: 0x007DCF20
EC::Cutscene::Actor::ActionPlayMovie::ActionPlayMovie(void* reader, void* actorArg)
    : Action(reader, actorArg)
{
    actorArg = (void*)&DAT_00adef14;
    { WStrBuf local;
    void* field = ((Gff4::TemplateView*)((Gff4::StructReader*)reader)->GetTemplateView(&local))->FindFieldById(0x166c);
    void* str = ((Gff4::StructReader*)reader)->ReadStringPtr(field, &actorArg);
    ((ECBase::ECString*)&path)->Assign((const wchar_t*)str);
    }
    if (path.find(0x2e, 0) < 0) {
        path = path + L".bik";
    }
    if (path.find(0x3a, 0) < 0) {
        ECResMan::Manager()->ResolveFilePath(&path);
    }
    if (actor->player->state != 5) {
        MovieSubsystem* m = g_graphics->GetMovieSubsystem();
        m->vf0(&path);
    }
    unk44 = 0;
}


