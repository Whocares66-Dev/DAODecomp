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

// From src/ThirdParty_Scaleform/0x009272E0_FUN_009272E0.cpp
// FUNCTION: 0x009272E0 std::ghash_set<std::ghash_node<GASString,Val8,GASStringHashFunctor>,std::ghash_node<GASString,Val8,GASStringHashFunctor>::node_hashf,std::ghash_node<GASString,Val8,GASStringHashFunctor>::node_althashf,std::ghashset_entry<std::ghash_node<GASString,Val8,GASStringHashFunctor>,std::ghash_node<GASString,Val8,GASStringHashFunctor>::node_hashf> >::add<std::ghash_node<GASString,Val8,GASStringHashFunctor> >
void Emit_009272E0(MyHash *h, const GASString &k, const Val8 &v)
{
    h->add(k, v);
    h->set_capacity(16);
}

// FUNCTION: 0x0092A9B0 GFxMovieRoot::GetMouseState
const GFxMouseState *(GFxMovieRoot::*EmitMovieRootGetMouseState())(UInt) const
{
    return &GFxMovieRoot::GetMouseState;
}

// FUNCTION: 0x0092B830 GFxMovieRoot::IsFocused
bool (GFxMovieRoot::*EmitMovieRootIsFocused())(const GFxASCharacter *) const
{
    return &GFxMovieRoot::IsFocused;
}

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
