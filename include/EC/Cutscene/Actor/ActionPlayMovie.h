#pragma once

#include <windows.h>
#include "Gff4/TemplateView.h"  // verified class header (tools/adopt.py)
namespace Gff4 { struct StructReader { void* GetTemplateView(void* out); void* ReadStringPtr(void* field, void* defaultValue); }; }

struct PlayerBody {
    char pad0[0x94];
    int state;

};

struct ActorBody {
    char pad0[0x150];
    PlayerBody* player;

};

namespace std {
// VC8 <string>: ActionPlayMovie::path is at +0x20, expected +0x28. Keep the matched layout.
struct wstring {
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
wstring();
int find(wchar_t c, unsigned pos);
wstring& operator=(const wstring& s);
wstring operator+(const wchar_t* b);
};
}

namespace EC { namespace Cutscene { namespace Actor {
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
    float start;
    float stop;
    char pad0[0x10 - 0xC];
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
} } }
