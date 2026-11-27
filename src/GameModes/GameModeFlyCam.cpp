#include "GameModeFlyCam.h"
#include "GameMode.h"
#include "Messages/MessageObserver.h"
#include "SmartData/IAttribute.h"
#include "Messages/MessageReceiver.h"
#include "Messages/Observer.h"
#include "Messages/Observable.h"
#include "ECBase/ECHashMap.h"
#include "ECBase/ECHashParams.h"
#include "SmartData/Attribute.h"
#include "SmartData/InternalStorage.h"
#include "SmartData/NamedMemberLookup.h"
#include "SmartData/ObserverNotification.h"
#include "SmartData/SmartObject.h"
#include "CameraRig.h"
#include "Input.h"
#include "Quaternion.h"
#include "GameModeData.h"

#define HasMember(args) HasMember(args); static const int HasMemberPureMarker

#define GetMemberId(args) GetMemberId(args); static const int GetMemberIdPureMarker

#undef GetMemberId

#undef HasMember

namespace SmartData {
typedef Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> ObjectAttribute;
}


__forceinline void* operator new(unsigned int, Quaternion* p) { return p; }

__forceinline float GetAxis(int key) { return Input::Get()->FloatValue(&key); }

// From src/GameModes/0x0076D3C0_GameModeFlyCam_GameModeFlyCam.cpp
// FUNCTION: 0x0076D3C0
GameModeFlyCam::GameModeFlyCam(int a, void* b)
    : GameMode(a, b)
{
    modeNumber = 6;
}

// From src/GameModes/0x0076D400_GameModeFlyCam_GameModeFlyCam.cpp
// FUNCTION: 0x0076D400
GameModeFlyCam::~GameModeFlyCam() {}

// FUNCTION: 0x0076D950
bool GameModeFlyCam::UpdateAnalogInput(float dt)
{
    static unsigned s_guard;
    static float s_yawAxis[3];
    static float s_pitchAxis[3];
    static float s_moveSpeed = 6.0f;
    static float s_turnRate = 1.5f;

    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        s_yawAxis[0] = 0;
        s_yawAxis[1] = 0;
        s_yawAxis[2] = 1;
    }
    if ((s_guard & 2) == 0) {
        s_pitchAxis[0] = 1;
        s_guard = s_guard | 2;
        s_pitchAxis[1] = 0;
        s_pitchAxis[2] = 0;
    }

    struct MotionState {
        float yaw, pitch;
        Quaternion orientation;
        Math::Float4 position;
        Math::Float4 direction;
        Quaternion orientationCopy;
        Quaternion axis;
    } motion;
    AxisVector3 rotated;
    *(int*)&motion.yaw = 0x27;
    motion.yaw = Input::Get()->FloatValue((int*)&motion.yaw);
    *(int*)&motion.pitch = 0x28;
    motion.pitch = Input::Get()->FloatValue((int*)&motion.pitch);

    Quaternion* source = &cameraRig->orientation;
    motion.orientationCopy.x = source->x; motion.orientationCopy.y = source->y; motion.orientationCopy.z = source->z; motion.orientationCopy.w = source->w;
    motion.orientation.x = motion.orientationCopy.x;
    motion.orientation.y = motion.orientationCopy.y;
    motion.orientation.z = motion.orientationCopy.z;
    motion.orientation.w = motion.orientationCopy.w;
    if (motion.yaw != 0.0f) {
        float angle = -motion.yaw * s_turnRate * dt;
        motion.axis.FromAxisAngle(s_yawAxis, angle);
        motion.orientation = *Quaternion::Multiply((Quaternion*)&motion.position, motion.axis, motion.orientation);
    }
    if (motion.pitch != 0.0f) {
        float angle = motion.pitch * s_turnRate * dt;
        motion.axis.FromAxisAngle(s_pitchAxis, angle);
        motion.orientation = *Quaternion::Multiply((Quaternion*)&motion.position, motion.orientation, motion.axis);
    }
    if (motion.yaw != 0.0f || motion.pitch != 0.0f) {
        motion.orientationCopy.x = motion.orientation.x; motion.orientationCopy.y = motion.orientation.y; motion.orientationCopy.z = motion.orientation.z; motion.orientationCopy.w = motion.orientation.w;
        cameraRig->SetOrientation(&motion.orientationCopy, 0.0f, 0);
    }

    motion.yaw = GetAxis(0x29);
    float fwd = GetAxis(0x2a);

    motion.direction.x = 0.0f;
    motion.direction.y = 0.0f;
    motion.direction.z = 0.0f;

    __m128 accumulated;
    if (motion.yaw != 0.0f) {
        motion.position.x = motion.yaw; motion.position.y = 0; motion.position.z = 0;
        accumulated = _mm_add_ps(*(__m128*)&motion.direction, *(__m128*)&motion.position);
        *(__m128*)&motion.direction = accumulated;
    } else {
        accumulated = *(__m128*)&motion.direction;
    }
    if (fwd != 0.0f) {
        motion.position.x = 0; motion.position.y = fwd; motion.position.z = 0;
        *(__m128*)&motion.direction = _mm_add_ps(*(__m128*)&motion.position, accumulated);
    }
    float len = sqrtf(motion.direction.x * motion.direction.x + motion.direction.y * motion.direction.y + motion.direction.z * motion.direction.z);
    if (len > 0.0f) {
    AxisVector3* originalPos = (AxisVector3 *)(&cameraRig->finalPosition);
    motion.position.x = originalPos->x; motion.position.y = originalPos->y; motion.position.z = originalPos->z;
    if (len > 1.0f) {
        *(__m128*)&motion.direction = *(__m128*)Vector3::Normalized((Vector3*)&motion.axis, (Vector3*)&motion.direction);
    }
    accumulated = *(__m128*)Quaternion::RotateVector((Vector3*)&rotated, &motion.orientation, (Vector3*)&motion.direction);
    float speed = s_moveSpeed * dt;

    motion.axis.x = speed; motion.axis.y = speed; motion.axis.z = speed;
    accumulated = _mm_mul_ps(*(__m128*)&motion.axis, accumulated);
    *(__m128*)&motion.direction = accumulated;
    *(__m128*)&motion.position = _mm_add_ps(*(__m128*)&motion.position, accumulated);
    cameraRig->SetPosition((Math::Vector4f*)&motion.position, 0.0f, 0);
    }
    return true;
}

// From src/GameModes/0x0076DD20_GameModeFlyCam_Clone.cpp
// FUNCTION: 0x0076DD20
SmartData::SmartObject* GameModeFlyCam::Clone()
{
    return new GameModeFlyCam(*this);
}
