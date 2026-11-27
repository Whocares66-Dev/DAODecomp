// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxASString.h"
// GASStringManager::StringSet (GASStringNodeHash): inserts a node with its
// hash. The one-argument add is a function of its own.
template <>
template <>
void GASStringNodeHash::base_class::add<GASStringNode *>(
    GASStringNode *const &);

bool operator==(GASStringNode *node, const GASStringKey &key);

// FUNCTION: 0x0097FED0 std::ghash_set<GASStringKey>::find_index_core
template ptrdiff_t GASStringNodeHash::base_class::find_index_core<GASStringKey>(
    const GASStringKey &, size_t) const;

// From src/ThirdParty_Scaleform/0x0097FFD0_FUN_0097FFD0.cpp
// FUNCTION: 0x0097FFD0 std::ghash_set::remove_alt
template void GASStringNodeHash::base_class::remove_alt<GASStringNode *>(
    GASStringNode *const &);

// FUNCTION: 0x00980080 std::ghash_set::add
template void
GASStringNodeHash::base_class::add<GASStringNode *>(GASStringNode *const &,
                                                    size_t);
