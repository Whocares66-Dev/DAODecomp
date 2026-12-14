// The original translation unit of the object 0x005D3F20..0x005D4110 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/WorldPCH.h"
#include "Math/MathEpsilon.h"
#define LOCSTRING_COPY_CTOR
#include "EC/IndoorStreamPolicy.h"
#include "EC/ChunkManager.h"
#include "Graphics/ISceneInstance.h"
#include "CClientExoApp.h"
#include "CClientOptions.h"
#include "CCParty.h"
#include "CreatureAbilities.h"
#include "GameModeController.h"
#include "LocString.h"
#include <new>
#include "Game/ScriptConstants.h"

// From src/World/0x005D3F20_EC_IndoorStreamPolicy_IndoorStreamPolicy.cpp
// FUNCTION: 0x005D3F20
EC::IndoorStreamPolicy::IndoorStreamPolicy(float nearDistance, float farDistance) : ILayoutPolicy(4)
{
    nearSq = nearDistance * nearDistance;
    nearDistance = farDistance - 4.0;
    farInnerSq = nearDistance * nearDistance;
    nearDistance = farDistance + 4.0;
    farOuterSq = nearDistance * nearDistance;
}

// FUNCTION: 0x005D3F70 ILayoutPolicy::~ILayoutPolicy

// From src/World/0x005D3FA0_EC_IndoorStreamPolicy_Decide.cpp
// FUNCTION: 0x005D3FA0
void EC::IndoorStreamPolicy::Decide(ChunkManager *a, ChunkViewer *b, IRoomLayout *c, int *out)
{
    if (a != 0 && a->scene != 0)
    {
        IRoomLayout *f = a->scene->focusObject;
        if (f != 0)
        {
            int arg = c->roomId;
            if (f->CanSeeRoom(arg))
            {
                *out = 4;
                return;
            }
        }
    }
    Math::Vector4f p;
    p.x = 0.0f;
    p.y = 0.0f;
    p.z = 0.0f;
    if (a != 0)
        p.v = a->streamPoint.v;
    float d = c->bounds.DistanceSquared(&p);
    float lo = farInnerSq;
    float hi = farOuterSq;
    if (d < nearSq)
    {
        *out = 5;
        return;
    }
    if (lo > d)
    {
        *out = 4;
        CClientExoApp *app = g_clientExoApp;
        if (app != 0)
        {
            GameModeController *gmc = app->gameModeController;
            if (gmc != 0 && gmc->GetGameMode() == ScriptConst::GM_LOADING)
                *out = 5;
        }
    }
    else
    {
        if (hi < d)
            *out = 3;
        else
            *out = 1;
    }
}

EC::IndoorStreamPolicy::~IndoorStreamPolicy()
{
}

// Still a forced emission (below): other units define this inline copy constructor too, and this object's
// own caller is not identified yet.
// FUNCTION: 0x005D40D0
inline __declspec(noinline) LocString::LocString(const LocString &other)
    : resolved(other.resolved), stringId(other.stringId), text(other.text)
{
    tlkFlag = other.tlkFlag;
    hasText = other.hasText;
    isLiteral = other.isLiteral;
}

LocString *dao_emit_LocString_copy(void *mem, const LocString &other)
{
    return ::new (mem) LocString(other);
}

// FUNCTION: 0x00AD0180 `dynamic initializer for 'DAT_00c327b0''
// FUNCTION: 0x00AD6350 `dynamic atexit destructor for 'DAT_00c327b0''
ECBase::ECString DAT_00c327b0(L"paperdoll");

// FUNCTION: 0x00AD01A0 `dynamic initializer for 'DAT_00c327cc''
// FUNCTION: 0x00AD6360 `dynamic atexit destructor for 'DAT_00c327cc''
ECBase::ECString DAT_00c327cc(L"player");
