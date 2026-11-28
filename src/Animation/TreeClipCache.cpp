#include "AnimBase/TreeClipCache.h"

namespace std
{
template <>
void _Tree<_Tmap_traits<int, AnimClip *, less<int>, allocator<pair<const int, AnimClip *> >, false> >::clear();
template <>
void _Tree<_Tmap_traits<int, AnimBase::ClipEventsEntry *, less<int>,
                        allocator<pair<const int, AnimBase::ClipEventsEntry *> >, false> >::clear();
} // namespace std

// From src/Animation/0x00A61610_AnimBase_TreeClipCache_TreeClipCache.cpp
// FUNCTION: 0x00A61610
AnimBase::TreeClipCache::TreeClipCache()
{
    refCount = 0;
}

// From src/Animation/0x00A616B0_AnimBase_TreeClipCache_TreeClipCache.cpp
// FUNCTION: 0x00A616B0
AnimBase::TreeClipCache::~TreeClipCache()
{
    gadByRow.entries.clear();
    eventsByRow.entries.clear();
}
