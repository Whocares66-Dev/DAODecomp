namespace EC {
class CExteriorChunk {
public:
    CExteriorChunk(int id, int cellIndex, void* name);
    virtual ~CExteriorChunk();
    virtual void vf04();
    virtual void vf08();
    int pad0[3];
    void* owner;
    int pad1[(0x370 - 0x14) / 4];
};

class ChunkManager {
public:
    CExteriorChunk* NewExteriorChunk(int id, int cellIndex, void* name);
};
}

// FUNCTION: 0x005C8210
EC::CExteriorChunk* EC::ChunkManager::NewExteriorChunk(int id, int cellIndex, void* name)
{
    EC::CExteriorChunk* p = new EC::CExteriorChunk(id, cellIndex, name);
    if (p != 0) {
        p->owner = this;
        p->vf08();
        return p;
    }
    return 0;
}
