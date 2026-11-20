namespace Multithreading {
class Event {
public:
    Event(unsigned char manualReset, unsigned char initialState);
    ~Event();
};
}

namespace EC {

class ModelPlacement {
public:
    ModelPlacement();
    ~ModelPlacement();
    int pad0[80];                  // 0x140 bytes
};

class CExteriorChunk;

class Sub2C0 {
public:
    Sub2C0();
    ~Sub2C0();
    int pad[1];
};

struct SineFade {
    int pad0[2];
    float duration;                // +8
    int pad1;
    float saved;                   // +0x10
    float elapsed;                 // +0x14
    float fraction;                // +0x18
    bool active;                   // +0x1C
    char pad2[3];
    SineFade() {
        fraction = 0.0f;
        elapsed = 0.0f;
        duration = 0.0f;
        active = false;
        saved = 0.0f;
    }
};

struct BoundsSphere {
    float x;
    float y;
    float z;
    float w;
    BoundsSphere() : x(0.0f), y(0.0f), z(0.0f) {}
};

class ChunkTile {
public:
    ModelPlacement placements[2];  // 0x000 .. 0x27F
    void* unk280;                  // 0x280
    void* unk284;                  // 0x284
    CExteriorChunk* unk288;        // 0x288
    int pad1;                      // 0x28C
    BoundsSphere boundsSphere;     // 0x290 .. 0x29F
    float unk2A0;                  // 0x2A0
    float unk2A4;                  // 0x2A4
    float unk2A8;                  // 0x2A8
    float unk2AC;                  // 0x2AC
    float unk2B0;                  // 0x2B0
    float unk2B4;                  // 0x2B4
    int unk2B8;                    // 0x2B8
    int unk2BC;                    // 0x2BC
    Sub2C0 sub2C0;                 // 0x2C0
    SineFade sine;                 // 0x2C4
    char pad2E4[4];
    bool unk2E8;                   // 0x2E8
    char pad2E9[3];
    int unk2EC;                    // 0x2EC
    Multithreading::Event evt2F0;  // 0x2F0

    ChunkTile(void* owner);
};

}

static volatile int dummyCounter;
__declspec(noinline) EC::Sub2C0::Sub2C0() { dummyCounter = dummyCounter + 1; }

// FUNCTION: 0x005CE950
EC::ChunkTile::ChunkTile(void* owner) : unk288((EC::CExteriorChunk*)owner), unk2A0(1.0f), unk2A4(1.0f), unk2A8(0.0f), unk2AC(0.0f), unk2B0(0.0f), unk2B4(0.0f), unk2B8(-1), unk2BC(-1), unk2E8(false), unk2EC(0), evt2F0(0, 0) {
    unk280 = 0;
    unk284 = 0;
}
