// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxButton.h"
#include "gfx/GFxPlayerImpl.h"

// From src/ThirdParty_Scaleform/0x00951670_GFxMouseState_GFxMouseState.cpp
// FUNCTION: 0x00951670
GFxMouseState::GFxMouseState()
{
    LastPosition.y = 0.0f;
    LastPosition.x = 0.0f;
    unk2C_0 = 0;
    unk2C_1 = 0;
    MouseInsideEntityLast = 0;
    unk2C_3 = 0;
    unk2C_4 = 0;
    unk28 = 0;
    PrevButtonsState = 0;
    CurButtonsState = 0;
}

// From src/ThirdParty_Scaleform/0x00952020_FUN_00952020.cpp
// FUNCTION: 0x00952020 std::ghash_set::find_index_core
template ptrdiff_t GASStringHash<GFxMovieRoot::StickyVarNode*>::container::find_index_core<GTL::ghash_node<GASString,
GFxMovieRoot::StickyVarNode*, GASStringHashFunctor>::node_ref>(const GTL::ghash_node<GASString,
GFxMovieRoot::StickyVarNode*, GASStringHashFunctor>::node_ref&, size_t) const;

// From src/ThirdParty_Scaleform/0x00953720_FUN_00953720.cpp
// FUNCTION: 0x00953720 std::ghash_set::remove_alt
template void GASStringHash<GFxMovieRoot::StickyVarNode*>::container::remove_alt<GASString>(const GASString&);
