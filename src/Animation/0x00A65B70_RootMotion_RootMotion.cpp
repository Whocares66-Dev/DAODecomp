namespace Math {
struct Vector4f {
    float x;
    float y;
    float z;
    float w;
};
struct Vec3Init {
    float x;
    float y;
    float z;
    float w;
    Vec3Init() : x(0.0f), y(0.0f), z(0.0f) {}
};
struct QuatInit {
    float x;
    float y;
    float z;
    float w;
    QuatInit() : x(0.0f), y(0.0f), z(0.0f), w(1.0f) {}
};
}

class RootMotion {
public:
    RootMotion();
private:
    Math::Vec3Init position;
    Math::QuatInit baseOrientation;
    Math::Vector4f currentOrientation;
    float playRate;
    volatile float translationScale;
    volatile float yawScale;
    volatile int clipTimeMs;
    void* volatile clip;
    char pad1[0xc];
    Math::Vector4f targetPosition;
    float targetYaw;
    volatile int endTimeMs;
    volatile unsigned char hasTargetPosition;
    volatile unsigned char hasTargetYaw;
    volatile unsigned char runWithoutClip;
    float pauseFactor;
};

// FUNCTION: 0x00A65B70
RootMotion::RootMotion()
{
    currentOrientation.w = 1.0f;
    currentOrientation.x = 0.0f;
    currentOrientation.y = 0.0f;
    currentOrientation.z = 0.0f;
    playRate = 0.0f;
    clipTimeMs = 0;
    translationScale = 1.0f;
    clip = 0;
    yawScale = 1.0f;
    targetPosition.x = 0.0f;
    targetPosition.y = 0.0f;
    targetPosition.z = 0.0f;
    targetYaw = 0.0f;
    endTimeMs = 0;
    hasTargetPosition = 0;
    hasTargetYaw = 0;
    runWithoutClip = 0;
    pauseFactor = 1.0f;
}
