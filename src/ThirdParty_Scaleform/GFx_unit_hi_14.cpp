// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/Text/GFxStyleSheet.h"

typedef GTL::ghash_node<GFxTextStyleKey, GFxTextStyle *, GFxTextStyleKey::HashFunctor> StyleHashNode;
typedef GTL::ghash_set<StyleHashNode, StyleHashNode::node_hashf, StyleHashNode::node_althashf,
                       GTL::ghashset_entry<StyleHashNode, StyleHashNode::node_hashf> >
    StyleHashSet;

template <> template <> void StyleHashSet::add<StyleHashNode>(const StyleHashNode &, UPInt);

// From src/ThirdParty_Scaleform/0x009AB640_FUN_009AB640.cpp
// FUNCTION: 0x009AB640 std::ghash_set<std::ghash_node<GFxTextStyleKey,GFxTextStyle *,GFxTextStyleKey::HashFunctor>,std::ghash_node<GFxTextStyleKey,GFxTextStyle *,GFxTextStyleKey::HashFunctor>::node_hashf,std::ghash_node<GFxTextStyleKey,GFxTextStyle *,GFxTextStyleKey::HashFunctor>::node_althashf,std::ghashset_entry<std::ghash_node<GFxTextStyleKey,GFxTextStyle *,GFxTextStyleKey::HashFunctor>,std::ghash_node<GFxTextStyleKey,GFxTextStyle *,GFxTextStyleKey::HashFunctor>::node_hashf> >::set_raw_capacity
template void StyleHashSet::set_raw_capacity(UPInt);
