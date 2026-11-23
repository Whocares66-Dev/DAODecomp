#pragma once
#include "std/_Tree/const_iterator.h"

struct LodEntry {
    unsigned id;
    union { unsigned count; float dist; };
    union { float weight; unsigned weightBits; };
    union { float cost; unsigned costBits; };
    __declspec(noinline) LodEntry();
    __declspec(noinline) bool IsIdSet() const;
};
struct LodKey { unsigned a, b, c, d; };
struct LodMapTraits {};
namespace std {
template<> class _Tree<LodMapTraits> {
public:
    struct iterator { void* tree; void* node; };
    int unk0;
    void** head;
    int unk8, unkC;
    __forceinline _Tree() {}
    _Tree(LodKey key);
    unsigned erase(unsigned* key);
    void FUN_006180F0(void* out, void* key);
    void FUN_006181B0(void* buf, iterator a, iterator b);
};
template<> class map<unsigned, LodEntry> : public _Tree<_Tmap_traits<unsigned, LodEntry, less<unsigned>, allocator<pair<const unsigned, LodEntry> >, false> > {
public:
    LodEntry* at(unsigned* key);
    template<class K> __declspec(noinline) LodEntry* at(const K& key);
};
}
typedef std::map<unsigned, LodEntry> LodMap;
class LodBand {
public:
    void RemoveObject(unsigned id, unsigned char notify);
    void EvictOverBudget();
    LodBand();
    void Add(const void* entry);
    ~LodBand();
    float f0, f4, f8, fC, f10;
    int unk14, unk18;
    std::_Tree<LodMapTraits> tree;
    unsigned unk2C[4];
};
