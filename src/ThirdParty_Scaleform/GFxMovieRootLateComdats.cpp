// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxPlayerImpl.h"
#include "gfx/GFxCharacter.h"

typedef GTL::ghash<GFxEventId, GTL::garray<GASValue>, GFxEventIdHashFunctor>::container GFxEventHandlerSet;
typedef GTL::ghash_node<GFxEventId, GTL::garray<GASValue>, GFxEventIdHashFunctor> GFxEventHandlerNode;

// The exe calls check_expand out of line here (0x0097F560, defined in GFxASCharacter.cpp).
template <> void GFxEventHandlerSet::check_expand();

// FUNCTION: 0x0097C0A0 std::ghash_set<std::ghash_node<GASString,GFxMovieRoot::StickyVarNode *,GASStringHashFunctor>,std::ghash_node<GASString,GFxMovieRoot::StickyVarNode *,GASStringHashFunctor>::node_hashf,std::ghash_node<GASString,GFxMovieRoot::StickyVarNode *,GASStringHashFunctor>::node_althashf,std::ghashset_entry<std::ghash_node<GASString,GFxMovieRoot::StickyVarNode *,GASStringHashFunctor>,std::ghash_node<GASString,GFxMovieRoot::StickyVarNode *,GASStringHashFunctor>::node_hashf> >::find_index_core<GASString>
template ptrdiff_t GASStringHash<GFxMovieRoot::StickyVarNode *>::container::find_index_core<GASString>(
    const GASString &, size_t) const;

// From src/ThirdParty_Scaleform/0x0097DB20_FUN_0097DB20.cpp
// FUNCTION: 0x0097DB20 GFxMovieRoot::GetDragState
void (GFxMovieRoot::*EmitMovieRootGetDragState())(GFxMovieRoot::DragState *)
{
    return &GFxMovieRoot::GetDragState;
}

// Adds a copy of an event-handler node to the set behind
// GFxASCharacter::EventHandlers (used when the hash is copied).
// From src/ThirdParty_Scaleform/0x0097F170_FUN_0097F170.cpp
// FUNCTION: 0x0097F170 std::ghash_set::add
template void GFxEventHandlerSet::add<GFxEventHandlerNode>(const GFxEventHandlerNode &, size_t);
