namespace Math {
struct Vector3f {
    float x;
    float y;
    float z;
    __forceinline Vector3f() : x(0.0f), y(0.0f), z(0.0f) {}
};
}

namespace EC {
class ChunkViewer {
public:
    ChunkViewer(unsigned int id);
    void* decider;
    int pad4[3];
    Math::Vector3f position;
    int pad1C;
    bool active;
};
}

// FUNCTION: 0x005D3F00
EC::ChunkViewer::ChunkViewer(unsigned int id) : decider((void*)id)
{
    active = false;
}
