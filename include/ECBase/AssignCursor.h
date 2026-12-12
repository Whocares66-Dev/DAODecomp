#pragma once
#include <utility>

namespace ECBase
{
// Only the iterator and validity flag are part of the cursor. SweepClosedSources (0x004C6490)
// and CooldownManager::Tick (0x0071C840) copy the flag as a single byte.
template <class Iterator> inline void AssignCursor(std::pair<Iterator, bool> &dst, const std::pair<Iterator, bool> &src)
{
    dst.first = src.first;
    dst.second = src.second;
}
} // namespace ECBase
