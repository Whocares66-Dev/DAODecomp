// Candidate for 0x006CA800 LookAt::LookAt_FromModel. Check: python tools/daocheck.py <this file>

struct Quaternion {
    float x;
    float y;
    float z;
    float w;
};

struct Vector4f {
    float x;
    float y;
    float z;
    float w;
};

struct PartLookAtController {
    char pad0[0x44];
    PartLookAtController(void* settings, void* owner);
    ~PartLookAtController();
};

struct LookAt {
    void* owner;
    void* model;
    char pad0[0x10 - 0x8];
    PartLookAtController eyesController;
    PartLookAtController headController;
    PartLookAtController bodyController;
    int state;
    Vector4f eyePosition;
    Quaternion eyeOrientation;
    Quaternion eyeRotation;
    Quaternion eyeOffsetRotation;
    Vector4f targetPosition;
    char pad2[0x134 - 0x130];
    Quaternion neutralOffset;
    char pad3[0x15c - 0x144];
    Quaternion targetRotation;
    char pad4[0x170 - 0x16c];

    static void* GetPartConfig(int row);
    void InitState() throw();
    LookAt(void* model);
};

// FUNCTION: 0x006CA800
LookAt::LookAt(void* model)
    : owner(0), model(model),
      eyesController(GetPartConfig(0), model),
      headController(GetPartConfig(1), model),
      bodyController(GetPartConfig(2), model)
{
    float zero = 0.0f;
    float one = 1.0f;
    eyePosition.x = zero;
    eyePosition.y = zero;
    eyePosition.z = zero;
    eyeOrientation.x = zero;
    eyeOrientation.y = zero;
    eyeOrientation.z = zero;
    ((volatile float&)eyeOrientation.w) = one;
    ((volatile float&)eyeRotation.w) = one;
    eyeRotation.x = zero;
    eyeRotation.y = zero;
    eyeRotation.z = zero;
    eyeOffsetRotation.x = zero;
    eyeOffsetRotation.y = zero;
    eyeOffsetRotation.z = zero;
    ((volatile float&)eyeOffsetRotation.w) = one;
    targetPosition.x = zero;
    targetPosition.y = zero;
    targetPosition.z = zero;
    neutralOffset.x = zero;
    neutralOffset.y = zero;
    neutralOffset.z = zero;
    ((volatile float&)neutralOffset.w) = one;
    ((volatile float&)targetRotation.w) = one;
    targetRotation.x = zero;
    targetRotation.y = zero;
    targetRotation.z = zero;
    InitState();
}

