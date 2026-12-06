// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxPlayerImpl.h"
#include "gfx/GFxASString.h"
#include "gfx/GRefCount.h"

struct Val8
{
    int unk0;
    GPtr<GRefCountBaseImpl> unk4;
};

typedef GASStringHash<Val8> MyHash;

#pragma inline_depth(0)
GFxLog *EmitMovieRootGetCachedLog(const GFxMovieRoot &root)
{
    return root.GetCachedLog();
}
#pragma inline_depth()

// FUNCTION: 0x00933EA0 GFxMovieRoot::GetCachedLog

// FUNCTION: 0x00933F10 GFxMovieRoot::DragState::DragState
GFxMovieRoot::DragState MakeEmptyDragState()
{
    return GFxMovieRoot::DragState();
}

// FUNCTION: 0x00935230 GFxMovieRoot::SetDragState
void (GFxMovieRoot::*EmitMovieRootSetDragState())(const GFxMovieRoot::DragState &)
{
    return &GFxMovieRoot::SetDragState;
}
