#include "EC/Cutscene/Actor/ActionPlayMovie.h"

#include "SoundManager.h"
#include "Eclipse/IGraphicsInternal.h"
#include "Graphics/IMoviePlayer.h"

// The sound calls take a pointer to a string the caller built.
static __forceinline ECBase::ECString *StringArgument(const ECBase::ECString &value)
{
    return const_cast<ECBase::ECString *>(&value);
}

extern Eclipse::IGraphicsInternal *g_graphics;

namespace ECResMan
{
ResMan *Manager();
}

struct WStrBuf
{
    int pad[7];
};

#include <stddef.h>
namespace
{
typedef EC::Cutscene::Actor::ActionPlayMovie StdLayoutClass0;
typedef char StdOffset0_path[offsetof(StdLayoutClass0, path) == 0x28 ? 1 : -1];
typedef char StdOffset0_unk44[offsetof(StdLayoutClass0, unk44) == 0x44 ? 1 : -1];
} // namespace

// From src/Conversation/0x007CE740_EC_Cutscene_Actor_ActionPlayMovie_Update.cpp
// FUNCTION: 0x007CE740
void EC::Cutscene::Actor::ActionPlayMovie::Update(float dt, float tLocal)
{
    if (actor->player->state != 5)
    {
        if (unk44 == 0)
        {
            if (tLocal < 0.001 && tLocal - dt <= 0.0)
            {
                Graphics::IMoviePlayer *m = static_cast<Graphics::IMoviePlayer *>(g_graphics->GetMoviePlayer());
                m->Play(path, false);
                SoundManager::Get()->PlayOneShot(StringArgument(L"audio_categories/ducking/OnMovie"), 0, false, 0);
                unk44 = 1;
            }
            Graphics::IMoviePlayer *m2 = static_cast<Graphics::IMoviePlayer *>(g_graphics->GetMoviePlayer());
            m2->SetElapsedTime(tLocal);
        }
        else
        {
            dt = stop - start;
            if (tLocal >= dt)
            {
                Stop();
                return;
            }
            Graphics::IMoviePlayer *m3 = static_cast<Graphics::IMoviePlayer *>(g_graphics->GetMoviePlayer());
            m3->SetElapsedTime(tLocal);
        }
    }
}

// From src/Conversation/0x007CE880_EC_Cutscene_Actor_ActionPlayMovie_Stop.cpp
// FUNCTION: 0x007CE880
void EC::Cutscene::Actor::ActionPlayMovie::Stop()
{
    if (actor->player->state != 5)
    {
        Graphics::IMoviePlayer *m = static_cast<Graphics::IMoviePlayer *>(g_graphics->GetMoviePlayer());
        m->Stop();
        SoundManager::Get()->StopByPath(StringArgument(L"audio_categories/ducking/OnMovie"));
        unk44 = 0;
    }
}

// From src/Conversation/0x007CE920_EC_Cutscene_Actor_ActionPlayMovie_Reset.cpp
// FUNCTION: 0x007CE920
void EC::Cutscene::Actor::ActionPlayMovie::Reset()
{
    if (actor->player->state != 5)
    {
        Stop();
        Graphics::IMoviePlayer *m = static_cast<Graphics::IMoviePlayer *>(g_graphics->GetMoviePlayer());
        m->ClearPreloaded();
    }
}

// From
// src/Conversation/0x007DCF20_EC_Cutscene_Actor_ActionPlayMovie_ActionPlayMovie.cpp
// FUNCTION: 0x007DCF20
EC::Cutscene::Actor::ActionPlayMovie::ActionPlayMovie(void *reader, void *actorArg)
    : Action(static_cast<Gff4::StructReader *>(reader), static_cast<Actor *>(actorArg))
{
    actorArg = (void *)L"";
    {
        WStrBuf local;
        void *field =
            ((Gff4::TemplateView *)((Gff4::StructReader *)reader)->GetTemplateView(&local))->FindFieldById(0x166c);
        void *str = ((Gff4::StructReader *)reader)->ReadStringPtr(field, &actorArg);
        path.Assign((const wchar_t *)str);
    }
    if (static_cast<int>(path.find((wchar_t)0x2e, 0)) < 0)
    {
        path = path + L".bik";
    }
    if (static_cast<int>(path.find((wchar_t)0x3a, 0)) < 0)
    {
        ECResMan::Manager()->ResolveFilePath(&path);
    }
    if (actor->player->state != 5)
    {
        Graphics::IMoviePlayer *m = static_cast<Graphics::IMoviePlayer *>(g_graphics->GetMoviePlayer());
        m->Preload(&path);
    }
    unk44 = 0;
}

// the exe folds this trivial body with Stub::ReturnTrue (0x004137C0)
bool EC::Cutscene::Actor::ActionPlayMovie::vf18()
{
    return 1;
}
