namespace Math {
class SineFade {
public:
    int pad[6];
    void Advance(float dt);
};
}

namespace Multithreading {
class Event {
public:
    int unk[4];
    bool Wait(unsigned int timeoutMs);
};
}

class ConstructLightmapForExistingModelTask {
public:
    virtual ~ConstructLightmapForExistingModelTask();
    int pad[5];
    void* model;  // 0x18
};

namespace EC {

class TileFade {
public:
    unsigned char active;
    unsigned char b1, b2, b3;
    void End();
};

class ChunkTile {
public:
    int pad0[160];                 // 0x000 .. 0x27F
    void* detail[2];               // 0x280
    int pad1[12];                  // 0x288 .. 0x2B7
    int unk2B8;                    // 0x2B8
    int unk2BC;                    // 0x2BC
    TileFade fade;                 // 0x2C0
    Math::SineFade sine;           // 0x2C4
    float unk2DC;                  // 0x2DC
    int pad2[3];                   // 0x2E0 .. 0x2EB
    ConstructLightmapForExistingModelTask* task;  // 0x2EC
    Multithreading::Event waitEvent;              // 0x2F0

    void SetModelOpacity(void* model, float opacity, bool depthBias);
    void RemoveOtherDetailModels(void* layout);
    void PlaceModel(void* model, void* layout, int flag);
    void ChooseDetail(void* pos, void* layout);
    void Update(float dt, void* pos, void* layout);
};

// FUNCTION: 0x005CD180
void ChunkTile::Update(float dt, void* pos, void* layout) {
    if (fade.active) {
        sine.Advance(dt);
        float f = unk2DC;
        if (f >= 1.0f) {
            SetModelOpacity(detail[unk2BC], 1.0f, false);
            RemoveOtherDetailModels(layout);
            fade.End();
            return;
        }
        float t;
        float opacity;
        if (f < 0.5f) {
            t = f + f;
            opacity = 1.0f;
        } else {
            t = 1.0f;
            opacity = (1.0f - f) + (1.0f - f);
        }
        SetModelOpacity(detail[unk2BC], t, true);
        SetModelOpacity(detail[unk2B8], opacity, false);
        return;
    }
    if (task != 0) {
        if (waitEvent.Wait(0)) {
            PlaceModel(task->model, layout, 0);
            delete task;
            task = 0;
        }
    } else {
        ChooseDetail(pos, layout);
    }
}

}
