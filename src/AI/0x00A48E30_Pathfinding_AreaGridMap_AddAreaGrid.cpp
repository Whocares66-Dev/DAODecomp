namespace Pathfinding {

struct AreaGridBounds {
    unsigned int v0;
    unsigned int v1;
    unsigned int v2;
    unsigned int v3;
};

class AreaGridEntry {
public:
    AreaGridEntry(AreaGridBounds bounds, bool loadAbstraction, void* extra);
    int unk0;
    int unk4;
    int unk8;
};

struct AreaGridKey {
    unsigned int v[3];
    ~AreaGridKey() {}
};

class AreaGridMap {
public:
    bool AddAreaGrid(int areaId, unsigned int s0, AreaGridBounds bounds, void* extra);
    int Find(int key);
    void FUN_00842950(AreaGridKey* out, int* key);
    int pad0;
    void* head;
    int unk8;
    int unkC;
    int unk10;
};

}

// FUNCTION: 0x00A48E30
bool Pathfinding::AreaGridMap::AddAreaGrid(int areaId, unsigned int s0, AreaGridBounds bounds, void* extra)
{
    AreaGridKey out;
    if (Find(areaId) == 0) {
        AreaGridEntry* node = new AreaGridEntry(bounds, true, extra);
        node->unk4 = areaId;
        node->unk8 = s0;
        bounds.v1 = (unsigned int)node;
        bounds.v0 = areaId;
        FUN_00842950(&out, (int*)&bounds.v0);
    }
    return true;
}
