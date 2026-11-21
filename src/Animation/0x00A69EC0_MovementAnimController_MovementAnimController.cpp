#include "InclineController.h"  // verified class header (tools/adopt.py)
namespace std {
class wstring {
public:
    int pad[7];
    wstring();
    wstring(const wchar_t* s);
    ~wstring();
};
}

class AnimBase {
public:
    virtual void unk00();
};

class LeanController {
public:
    virtual ~LeanController();
};



namespace Math {
struct Vector4f {
    volatile float x, y; float z, w;
};
}

class MovementAnimController {
public:
    virtual ~MovementAnimController();

    struct Data {
        AnimBase* volatile animBase;
        LeanController* volatile lean;
        InclineController* incline;
        volatile unsigned short appearanceRow;
        volatile float animSpeeds[4];
        volatile float gameSpeeds[3];
        int pad3C;
        volatile unsigned int moveFlags;
        volatile unsigned int previousMoveFlags;
        volatile float playRateMultiplier;
        volatile float straightShare;
        volatile float blend;
        volatile int mode;
        volatile int motionClass;
        volatile int transitionClip;
        volatile int nextStopClip;
        volatile float leafStartOffset;
        volatile float appliedPlayRate;
        volatile bool combat;
        volatile bool leafClipsRunning;
        volatile bool locked;
        volatile bool strafing;
        volatile bool active;
        char pad1[0x80 - 0x71];
        Math::Vector4f previousInput[5];
        float previousRemainingDistance;
        float previousSpeed;
        float previousTargetSpeed;
        volatile int previousState;
        Math::Vector4f input[5];
        float remainingDistance;
        float speed;
        float targetSpeed;
        volatile int state;

        __forceinline Data(AnimBase* p) : animBase(p), lean(0), incline(0), appearanceRow(0) {
            animSpeeds[0] = 1.0f;
            animSpeeds[1] = 1.0f;
            animSpeeds[2] = 1.0f;
            animSpeeds[3] = 1.0f;
            gameSpeeds[0] = 1.0f;
            gameSpeeds[1] = 1.0f;
            gameSpeeds[2] = 1.0f;
            moveFlags = 0;
            playRateMultiplier = 1.0f;
            previousMoveFlags = 0;
            mode = 1;
            straightShare = 0.0f;
            motionClass = 0;
            transitionClip = 0;
            blend = -1.0f;
            nextStopClip = 0;
            combat = false;
            leafClipsRunning = false;
            leafStartOffset = 0.0f;
            locked = false;
            appliedPlayRate = 0.0f;
            strafing = false;
            active = false;
            previousInput[0].x = 0.0f;
            previousInput[0].y = 0.0f;
            previousInput[0].z = 0.0f;
            previousInput[1].x = 0.0f;
            previousInput[1].y = 0.0f;
            previousInput[1].z = 0.0f;
            previousInput[2].x = 0.0f;
            previousInput[2].y = 0.0f;
            previousInput[2].z = 0.0f;
            previousInput[3].x = 0.0f;
            previousInput[3].y = 0.0f;
            previousInput[3].z = 0.0f;
            previousInput[4].x = 0.0f;
            previousInput[4].y = 0.0f;
            previousInput[4].z = 1.0f;
            previousState = 0;
            previousRemainingDistance = 0.0f;
            previousSpeed = 0.0f;
            previousTargetSpeed = 0.0f;
            input[0].x = 0.0f;
            input[0].y = 0.0f;
            input[0].z = 0.0f;
            input[1].x = 0.0f;
            input[1].y = 0.0f;
            input[1].z = 0.0f;
            input[2].x = 0.0f;
            input[2].y = 0.0f;
            input[2].z = 0.0f;
            input[3].x = 0.0f;
            input[3].y = 0.0f;
            input[3].z = 0.0f;
            input[4].x = 0.0f;
            input[4].y = 0.0f;
            input[4].z = 1.0f;
            state = 0;
            remainingDistance = 0.0f;
            speed = 0.0f;
            targetSpeed = 0.0f;
        }
    };

    char pad0[0x10 - 4];
    Data data;
    std::wstring movementTreeName;
    std::wstring combatTreeName;
    std::wstring* currentTreeName;

    MovementAnimController(AnimBase* param_1);
    void ZeroTreeWeights();
};

// FUNCTION: 0x00A69EC0
MovementAnimController::MovementAnimController(AnimBase* param_1)
    : data(param_1)
{
    currentTreeName = &movementTreeName;
    ZeroTreeWeights();
}


