#include <xmmintrin.h>

namespace Math {
struct __declspec(align(16)) Vector4f {
    float x;
    float y;
    float z;
    float w;
};
}

namespace EC {
class ChunkManager {
public:
    void SetViewer(void* viewer);
};
}

class CameraControllerBase {
public:
    static void* __stdcall FindCreature(unsigned int id);
};

namespace Camera {
    void* __cdecl GetCurrentAreaChunkManager();
}

class CameraControllerExplore {
public:
    void ClearPan();
    void SnapToTarget();
    int pad0[2];
    unsigned int targetId;
    int pad1[(0x70 - 0x0C) / 4];
    Math::Vector4f focus;
    int pad2[(0xB0 - 0x80) / 4];
    struct Viewer {
        int unk0[4];
        Math::Vector4f position;
    } viewer;
    int pad3[(0x120 - 0xD0) / 4];
    Math::Vector4f flatRight;
};

// FUNCTION: 0x0076FCE0
void CameraControllerExplore::SnapToTarget()
{
    void* creature = CameraControllerBase::FindCreature(targetId);
    if (creature != 0) {
        *(__m128*)&focus = *(__m128*)((char*)creature + 0x120);
    }
    ClearPan();
    EC::ChunkManager* cm = (EC::ChunkManager*)Camera::GetCurrentAreaChunkManager();
    if (cm != 0) {
        *(__m128*)&viewer.position = *(__m128*)&focus;
        cm->SetViewer(&viewer);
    }
}
