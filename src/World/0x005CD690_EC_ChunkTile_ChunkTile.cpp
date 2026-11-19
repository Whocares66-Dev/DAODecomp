namespace Multithreading {
class Event {
public:
    bool Wait(unsigned int timeoutMs);
    ~Event();
    char pad0[0x10];
};
}

namespace EC {

class Job {
public:
    virtual void Release(int flag);
    int unk4[5];
    Job* child;                      // 0x18
};

class TileFade {
public:
    char pad0[0x2c];
    ~TileFade() throw();
};

class ModelPlacement {
public:
    char pad0[0x140];
    ~ModelPlacement();
};

class ChunkTile {
public:
    ModelPlacement models[2];        // 0x000 .. 0x27F
    int pad1[16];                    // 0x280 .. 0x2BF
    TileFade tileFade;               // 0x2C0 .. 0x2EB
    Job* unk2EC;                     // 0x2EC
    Multithreading::Event evt;       // 0x2F0

    ~ChunkTile();
};

// FUNCTION: 0x005CD690
ChunkTile::~ChunkTile() {
    if (unk2EC != 0) {
        evt.Wait(0xffffffff);
        Job* child = unk2EC->child;
        if (child != 0) {
            child->Release(1);
        }
        if (unk2EC != 0) {
            unk2EC->Release(1);
        }
        unk2EC = 0;
    }
}

}
