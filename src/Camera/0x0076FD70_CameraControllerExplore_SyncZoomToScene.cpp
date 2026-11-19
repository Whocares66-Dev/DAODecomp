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

namespace CCArea {
bool IsCurrentAreaRoomLevel();
}

class Camera {
public:
    virtual ~Camera();
    void* GetCurrentAreaChunkManager();
};

class CameraControllerBase : public Camera {
public:
    virtual ~CameraControllerBase();
    int unk4;
    unsigned int targetId;
    void SyncZoomToScene();
    void* FindCreature(unsigned int id);
};

struct CameraViewerStub {
    char pad0[0x20];
    bool active;
};

class CameraControllerExplore : public CameraControllerBase {
public:
    float GetRoofCutoffHeight();
    void SyncZoomToScene();
    int pad0[(0x80 - 0x0C) / 4];
    Math::Vector4f targetLastPosition;
    char pad1[0x0D];
    bool roomLevel;
    char pad2[2];
    float roofCutoffHeight;
    char pad3[0x0C];
    CameraViewerStub viewer;
};

// FUNCTION: 0x0076FD70
void CameraControllerExplore::SyncZoomToScene()
{
    CameraControllerBase::SyncZoomToScene();
    roomLevel = CCArea::IsCurrentAreaRoomLevel();
    roofCutoffHeight = GetRoofCutoffHeight();
    void* target = FindCreature(targetId);
    if (target != 0) {
        *(__m128*)&targetLastPosition = *(__m128*)((char*)target + 0x120);
    }
    EC::ChunkManager* cm = (EC::ChunkManager*)GetCurrentAreaChunkManager();
    if (cm != 0) {
        viewer.active = true;
        cm->SetViewer(&viewer);
    }
}
