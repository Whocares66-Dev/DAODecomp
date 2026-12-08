#pragma once
// The distance order both LOD sorts use: std::sort's helpers compare the entries' second member, the distance
// (_Sort 0x007CC0B0, _Insertion_sort 0x007CBEB0, _Med3 0x006172C0, _Unguarded_partition 0x00617660, the heap helpers
// 0x00617040..0x00617AD0). MeleeRings sorts std::pair<unsigned int, float> keys, LodManager its DistanceEntry lists
// (a different type: its default constructor 0x00616F90 sets the id to ~0); the two sets of instantiations have the
// same bytes and the exe keeps one of each.
struct LodLess
{
    template <class Entry> bool operator()(const Entry &a, const Entry &b) const
    {
        return a.second < b.second;
    }
};
