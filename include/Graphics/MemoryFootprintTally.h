#pragma once

namespace std {
template<class T> struct set {
    bool Contains(const T* key);
    void Insert(const T* value);
    int pad[4];
};
}

namespace Graphics {
class MemoryFootprintTally {
public:
    void Add(unsigned int key, int bytes);
    int counts[5];
    std::set<unsigned int> seen;  // +0x14 own, 1 files [width from tsv]
    unsigned int flags;  // +0x24 own, 1 files
};
}

