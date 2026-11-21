class CameraRig;
#include <xmmintrin.h>

namespace Math {
struct Vector4f {
    float x;
    float y;
    float z;
    float w;
};
struct __declspec(align(16)) AlignedVector4f {
    float x;
    float y;
    float z;
    float w;
};
struct Vec4Z {
    float x;
    float y;
    float z;
    float w;
    Vec4Z() : x(0), y(0), z(0) {}
};
}

struct Vec3Z {
    float x;
    float y;
    float z;
    Vec3Z() : x(0), y(0), z(0) {}
};
struct __declspec(align(16)) AlignedVec4Z {
    float x;
    float y;
    float z;
    float w;
    AlignedVec4Z() : x(0), y(0), z(0) {}
};

namespace EC {
class ChunkViewer {
public:
    ChunkViewer(unsigned int id);
    ~ChunkViewer();
    char pad0[0x30];
};
}

class CameraControllerBase {
public:
    CameraControllerBase(CameraRig* sceneCamera);
    virtual void OnTargetChanged(void*, void*);
    virtual void OnZoomChanged(float);
    virtual bool IsTacticalCamera();
    virtual bool IsTacticalView();
    virtual ~CameraControllerBase();
    char pad0[0x44];
    float zoomSetting;
    char pad1[0x70 - 0x4C];
};

class CameraControllerExplore : public CameraControllerBase {
public:
    struct Point2i { int x; int y; };
    struct IntPair { int a; int b; IntPair() : a(0), b(0) {} };

    CameraControllerExplore(CameraRig* sceneCamera);
    virtual void OnTargetChanged(void* target, void* p2);
    virtual void OnZoomChanged(float);
    virtual bool IsTacticalCamera();
    virtual bool IsTacticalView();
    virtual ~CameraControllerExplore();
    virtual void SyncZoomToScene();
    virtual void vf18();
    virtual void Update(float dt);
    virtual void SnapToTarget();
    virtual void ResetBehind();
    virtual void vf28();
    virtual void GetModeName();
    virtual void GetFocus();
    virtual void GetPivotOffset(float* out);
    virtual bool IsCameraAboveRoofCutoff();
    virtual bool vf3C();
    virtual void vf40();
    virtual bool vf44();
    virtual bool IsPanDragging();
    virtual void SendCameraTelemetry();

    static float s_closeViewPitchDegrees;
    static Point2i s_noPanDragPoint;

    Math::Vec4Z focus;               // 0x70
    Math::Vec4Z targetLastPosition;  // 0x80
    volatile int tacticalViewFlag;            // 0x90
    float closePitchDegrees;         // 0x94
    float keptPitchDegrees;          // 0x98
    unsigned char roofFadeOn;        // 0x9C
    unsigned char roomLevel;         // 0x9D
    unsigned char tacticalBlocked;   // 0x9E
    float roofCutoffHeight;          // 0xA0
    char pad_a4[0xB0 - 0xA4];
    EC::ChunkViewer viewer;          // 0xB0
    IntPair panDragAnchor;           // 0xE0
    float partyHeight;               // 0xE8
    float pullSpeed;                 // 0xEC
    Math::Vec4Z dragPanOffset;       // 0xF0
    Math::Vec4Z panOffset;           // 0x100
    Math::Vec4Z flatForward;         // 0x110
    Math::Vec4Z flatRight;           // 0x120
    Math::Vec4Z focusFrom;           // 0x130
    Math::Vec4Z focusTo;             // 0x140
    Math::Vector4f focusCur;         // 0x150
    Vec3Z unk160;                    // 0x160
    int pad16C;
    AlignedVec4Z unk170;             // 0x170
    float unk180;                    // 0x180
    float unk184;                    // 0x184
    unsigned char tacticalFlag188;   // 0x188
    char pad_189[0x198 - 0x189];
    volatile float unk198;                    // 0x198
    char pad_19c[4];
    volatile float unk1A0;                    // 0x1A0
    volatile float unk1A4;                    // 0x1A4
    volatile float unk1A8;                    // 0x1A8
    volatile unsigned char unk1AC;            // 0x1AC
    float unk1B0;                    // 0x1B0
    float unk1B4;                    // 0x1B4
    int unk1B8;                      // 0x1B8
    int unk1BC;                      // 0x1BC
    int pad1C0;
    int unk1C4;                      // 0x1C4
};

// FUNCTION: 0x0076F890
CameraControllerExplore::CameraControllerExplore(CameraRig* sceneCamera)
    : CameraControllerBase(sceneCamera), viewer(0)
{
    unk184 = 0.0f;
    tacticalFlag188 = 0;
    unk180 = 0.0f;
    focusCur.x = 0.0f;
    Math::AlignedVector4f tmp;
    tmp.x = 0.0f;
    tmp.y = 0.0f;
    tmp.z = 0.0f;
    *(__m128*)&unk170 = *(__m128*)&tmp;
    unk1A8 = 0.0f;
    unk1A4 = 0.0f;
    unk1AC = 0;
    unk198 = 0.0f;
    unk1A0 = 0.0f;
    tacticalViewFlag = 0;
    zoomSetting = 1.0f;
    closePitchDegrees = s_closeViewPitchDegrees;
    roofFadeOn = 0;
    keptPitchDegrees = 65505.0f;
    roomLevel = 0;
    tacticalBlocked = 0;
    roofCutoffHeight = 0.0f;
    panDragAnchor.a = s_noPanDragPoint.x;
    panDragAnchor.b = s_noPanDragPoint.y;
    partyHeight = 0.0f;
    pullSpeed = 0.0f;
    unk1B0 = 0.0f;
    unk1B8 = 0;
    unk1B4 = 0.0f;
    unk1BC = 0;
    unk1C4 = 0;
}
