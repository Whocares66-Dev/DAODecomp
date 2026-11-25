#pragma once
#include <set>

namespace ECBase {
// The engine's set: a thin wrapper over std::set<T> (12 bytes in VC8) plus a word. The name is INFERRED (the library names
// 0x008704D0 Contains and 0x00870780 Insert so). Contains and Insert are functions of their own, thiscall:
// Insert passes its object to the tree's insert 0x00870710 and drops the returned pair (ret 4).
template<class T>
class ECSet : public std::set<T> {
public:
    bool Contains(const T* key);   // 0x008704D0 (<unsigned int>)
    void Insert(const T* value);   // 0x00870780 (<unsigned int>)
    int unkC;                      // the wrapper is 0x10 bytes (MemoryFootprintTally: seen +0x14, flags +0x24); the VC8 set is 12
};
}
