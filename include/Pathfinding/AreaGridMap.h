#pragma once
#include <map>

namespace Pathfinding {
struct AreaGridBounds { unsigned int v0, v1, v2, v3; };
struct AreaGridKey {
    unsigned int v[3];
    ~AreaGridKey() {}
};
class AreaGridEntry {
public:
    AreaGridEntry(AreaGridBounds bounds, bool loadAbstraction, void* extra);
    ~AreaGridEntry();
    int unk0;
    int unk4;
    int unk8;
};
}

template<class K, class V>
class Map : public std::map<K, V> {
public:
    void* FindValue(K* key);
    K defaultKey;
    V defaultValue;
};

namespace Pathfinding {
class AreaGridMap : public Map<int, AreaGridEntry*> {
public:
    AreaGridMap();
    ~AreaGridMap();
    void Clear();
    int Find(int key);
    bool RemoveAreaGrid(int key);
    bool AddAreaGrid(int areaId, unsigned int s0, AreaGridBounds bounds, void* extra);
    void FUN_00A486B0(int* key);
    void FUN_00842950(AreaGridKey* out, int* key);
};
}
