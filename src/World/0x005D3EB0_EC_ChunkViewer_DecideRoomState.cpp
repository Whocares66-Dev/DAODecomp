#include "EC/ChunkViewer.h"
namespace Math {
struct Vector3f {
    float x;
    float y;
    float z;
    __forceinline Vector3f() : x(0.0f), y(0.0f), z(0.0f) {}
};
}

namespace EC {
class RoomDecider {
public:
    virtual void unk0();
    virtual void Decide(void* layout, void* chunkViewer, void* room, void* outState);
};

}

// FUNCTION: 0x005D3EB0
void EC::ChunkViewer::DecideRoomState(void* layout, void* room, void* outState)
{
    RoomDecider* d = (EC::RoomDecider *)(decider);
    if (d == 0) {
        d = *(RoomDecider**)((char*)layout + 0x4e4);
    }
    if (room != 0 && d != 0 && active) {
        d->Decide(layout, this, room, outState);
        return;
    }
    *(int*)outState = 0;
}
