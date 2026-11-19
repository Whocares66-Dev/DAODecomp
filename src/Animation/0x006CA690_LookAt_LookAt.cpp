// Candidate for 0x006CA690 LookAt::LookAt. Check: python tools/daocheck.py <this file>

class PartLookAtController {
public:
    virtual ~PartLookAtController();
    char pad0[0x44 - 4];
    PartLookAtController(void* settings, void* owner);
};

class ActorPart {
public:
    virtual void v0();
    virtual void v4();
    virtual void v8();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3C();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v4C();
    virtual void v50();
    virtual void v54();
    virtual void v58();
    virtual void v5C();
    virtual void* Get60();
};

struct Vec4 {
    float x, y, z, w;
};

struct LookAtBase {
    void* owner;
    int unk4;
    LookAtBase(void* c) { owner = c; unk4 = 0; }
};

struct LookAt : LookAtBase {
    unsigned char followEyes;
    unsigned char followHead;
    unsigned char followBody;
    unsigned char shotFollowEyes;
    unsigned char shotFollowHead;
    unsigned char shotFollowBody;
    unsigned char shotLoaded;
    char pad1[0x10 - 0x0f];
    PartLookAtController eyesController;
    PartLookAtController headController;
    PartLookAtController bodyController;
    int state;
    Vec4 eyePosition;
    Vec4 eyeOrientation;
    Vec4 eyeRotation;
    Vec4 eyeOffsetRotation;
    Vec4 targetPosition;
    unsigned char hasTarget;
    Vec4 neutralOffset;
    unsigned char dirty;
    int glanceCountdownMs;
    int targetSlots[4];
    Vec4 targetRotation;
    unsigned char enabled;
    unsigned char keepEyeOffsetRotation;

    LookAt(void* creature);
    static void* __cdecl GetPartConfig(int row);
    void InitState() throw();
};

// FUNCTION: 0x006CA690
LookAt::LookAt(void* creature)
    : LookAtBase(creature),
      eyesController(GetPartConfig(0), ((ActorPart*)((char*)creature + 0x70))->Get60()),
      headController(GetPartConfig(1), ((ActorPart*)((char*)creature + 0x70))->Get60()),
      bodyController(GetPartConfig(2), ((ActorPart*)((char*)creature + 0x70))->Get60())
{
    eyePosition.x = 0.0; eyePosition.y = 0.0; eyePosition.z = 0.0;
    eyeOrientation.x = 0.0; eyeOrientation.y = 0.0; eyeOrientation.z = 0.0; ((volatile float&)eyeOrientation.w) = 1.0;
    ((volatile float&)eyeRotation.w) = 1.0; eyeRotation.x = 0.0; eyeRotation.y = 0.0; eyeRotation.z = 0.0;
    eyeOffsetRotation.x = 0.0; eyeOffsetRotation.y = 0.0; eyeOffsetRotation.z = 0.0; ((volatile float&)eyeOffsetRotation.w) = 1.0;
    targetPosition.x = 0.0; targetPosition.y = 0.0; targetPosition.z = 0.0;
    neutralOffset.x = 0.0; neutralOffset.y = 0.0; neutralOffset.z = 0.0; ((volatile float&)neutralOffset.w) = 1.0;
    ((volatile float&)targetRotation.w) = 1.0; targetRotation.x = 0.0; targetRotation.y = 0.0; targetRotation.z = 0.0;
    InitState();
}
