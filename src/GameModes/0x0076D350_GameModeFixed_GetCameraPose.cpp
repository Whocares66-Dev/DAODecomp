// Candidate for 0x0076D350 GameModeFixed::GetCameraPose.
#include <xmmintrin.h>
#include "Quaternion.h"  // verified class header (tools/adopt.py)
// These headers carry incompatible definitions of MessageReceiver. Keep the
// standalone declaration separate from MessageObserver's bundled base classes.
namespace StandaloneReceiverHeader {
#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)
}
#include "Messages/MessageObserver.h"  // verified class header (tools/adopt.py)

namespace SmartData {
class AttributeBase2 {
public:
    virtual void vfB0();
};
class AttributeBase1 {
public:
    virtual void vfA0();
};
class Attribute : public AttributeBase1, public AttributeBase2 {
public:
    virtual void* GetOwner();
};

class SmartObject : public Messages::MessageObserver, public Attribute {
public:
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
    virtual void* GetOwner();
};
}

class GameMode : public SmartData::SmartObject {
public:
    GameMode(int a, void* b);
    virtual bool AcceptData(void* data);
    virtual void Enter();
    virtual void Leave(int arg);
    virtual void Update();
    virtual void vf24();
    virtual void vf28();
    virtual unsigned char IsFinished();
    virtual unsigned char IsInterruptible();
    virtual void GetLoadKind();
    virtual bool SetLoadKind(unsigned short kind);
    virtual void OnPausedChanged(bool paused);
    virtual bool ShouldShowSelectionRings();
    virtual bool ShouldUpdateLod();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void UpdateCamera(float dt);
    virtual void GetCameraPose(void* outPosition, void* outOrientation);
    virtual void RetargetCamera();
    virtual void* IsInTargetingMode();
    virtual void SetLodBandEdges();
    virtual void vf6C();
    virtual void UpdateCursorShape(float dt);
    virtual void UpdateInputContext();
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GameMode();
    int pad0[(0x5c - 0x24) / 4];
    int modeNumber;
    int pad1[(0x84 - 0x60) / 4];
};

class GameModeFixed : public GameMode {
public:
    GameModeFixed(int a, int b);
    virtual ~GameModeFixed();
    virtual void Enter();
    virtual void Leave(int arg);
    virtual void vf28();
    virtual void vf48();
    virtual void GetCameraPose(void* outPosition, void* outOrientation);
};

// FUNCTION: 0x0076D350
void GameModeFixed::GetCameraPose(void* outPosition, void* outOrientation)
{
    __declspec(align(16)) float p[4];
    p[0] = 0.0f;
    p[1] = 0.0f;
    p[2] = 6.0f;
    *(__m128*)outPosition = *(__m128*)p;
    float* r = (float*)Quaternion::FromYawPitchRoll((Quaternion*)p, 0.0f, 30.0f, 0.0f);
    float* o = (float*)outOrientation;
    o[0] = r[0];
    o[1] = r[1];
    o[2] = r[2];
    o[3] = r[3];
}
