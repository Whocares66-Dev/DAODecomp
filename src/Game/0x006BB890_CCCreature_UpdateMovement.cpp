#include "RootMotion.h"

#include "SEffectsHolder.h"
// RootMotion and MovementPath each declare a legacy Vector3 helper.
#define Vector3 MovementPathVector3
#include "MovementPath.h"
#undef Vector3
struct CameraMovementState { bool flag; float value; bool IsFloatAt0x4_NotNegative(); };

class AnimBase { public: int pad0[0x80/4]; RootMotion rootMotion;  };

struct __declspec(align(16)) MovementUpdate {

 Math::Vec3Init position; Math::Vec3Init direction; Math::Vec3Init ground;

 int milliseconds; int area; int target;

 MovementUpdate() : area(0), target(0) {}

};

class MovementController { public: int pad0[4]; MovementPath* path; int pad1[(0xd0-0x14)/4]; unsigned int moveTargetId; int pad2[(0xf0-0xd4)/4]; int state; bool driven; bool IsMoving(); int GetPathPointCount(); bool Update(MovementUpdate*); };

class CClientExoApp { public: void* GetCamera(); int GetObjectById(unsigned int); };

extern CClientExoApp* g_clientExoApp;

class CCObject { public:

 virtual void vf0();

 virtual void vf1();

 virtual void vf2();

 virtual void vf3();

 virtual void vf4();

 virtual void vf5();

 virtual void vf6();

 virtual void vf7();

 virtual void vf8();

 virtual void vf9();

 virtual void vf10();

 virtual void vf11();

 virtual void vf12();

 virtual void vf13();

 virtual void vf14();

 virtual void vf15();

 virtual void vf16();

 virtual void vf17();

 virtual void vf18();

 virtual void vf19();

 virtual void vf20();

 virtual void vf21();

 virtual void vf22();

 virtual void vf23();

 virtual void vf24();

 virtual void vf25();

 virtual void vf26();

 virtual void vf27();

 virtual void vf28();

 virtual void vf29();

 virtual void vf30();

 virtual void vf31();

 virtual void vf32();

 virtual void vf33();

 virtual void vf34();

 virtual void vf35();

 virtual void vf36();

 virtual void vf37();

 virtual void vf38();

 virtual void vf39();

 virtual int GetArea();

 virtual void vf41();

 virtual void vf42();

 virtual void vf43();

 virtual void vf44();

 virtual void vf45();

 virtual void vf46();

 virtual void vf47();

 virtual void vf48();

 virtual void vf49();

 virtual void vf50();

 virtual void vf51();

 virtual void vf52();

 virtual void vf53();

 virtual void vf54();

 virtual void vf55();

 virtual void vf56();

 virtual void vf57();

 virtual void vf58();

 virtual void vf59();

 virtual void vf60();

 virtual void vf61();

 virtual void vf62();

 virtual void vf63();

 virtual void vf64();

 virtual void vf65();

 virtual void vf66();

 virtual void vf67();

 virtual void vf68();

 virtual void vf69();

 virtual void vf70();

 virtual void vf71();

 virtual void vf72();

 virtual void vf73();

 virtual void vf74();

 virtual void vf75();

 virtual void vf76();

 virtual void vf77();

 virtual void vf78();

 virtual void vf79();

 virtual void vf80();

 virtual void vf81();

 virtual void vf82();

 virtual void vf83();

 virtual void vf84();

 virtual void vf85();

 virtual void vf86();

 virtual void vf87();

 virtual void vf88();

 virtual void vf89();

 virtual void vf90();

 virtual void vf91();

 virtual void vf92();

 virtual void vf93();

 virtual void vf94();

 virtual void vf95();

 virtual void vf96();

 virtual void vf97();

 virtual void vf98();

 virtual void vf99();

 virtual void vf100();

 virtual void vf101();

 virtual void vf102();

 virtual void vf103();

 virtual void vf104();

 virtual void vf105();

 virtual void vf106();

 virtual void vf107();

 virtual void vf108();

 virtual void vf109();

 virtual void vf110();

 virtual void vf111();

 virtual void vf112();

 virtual void vf113();

 virtual void vf114();

 virtual void vf115();

 virtual int IsDead();

 int pad0[(0x70-4)/4]; int effects; int pad1[(0x120-0x74)/4]; Math::Vector4f position; Math::Vector4f orientation; int pad2[(0x1b0-0x140)/4]; Math::Vector4f ground; int pad3[(0xa30-0x1c0)/4];

 void RefreshGroundCache(); unsigned char IsRootMotionClipHeld(); void SetOrientation(const __m128*); void UpdateMovement(float);

};

class CCCreature : public CCObject { public: MovementController movementController; void DropWalk(); bool IsControlled(); void UpdateController(float, MovementUpdate*); void UpdateMovement(float); };

// FUNCTION: 0x006BB890

void CCCreature::UpdateMovement(float dt) {

 if (!IsDead()) {

  int ms = (int)(dt * 1000.0);

  MovementController* mc = &movementController;

  MovementPath* path = mc->path;

  if (path->inTheWayState == 4) {

   if (path->inTheWayTimerMs > 0) { path->inTheWayTimerMs -= ms; if (mc->state) DropWalk(); }

   else path->inTheWayState = 2;

  } else if (path->inTheWayState == 3) {

   if (path->inTheWayTimerMs > 0) path->inTheWayTimerMs -= ms;

   else path->inTheWayState = 0;

  }

  if (mc->IsMoving()) {

   MovementUpdate u; u.milliseconds=ms;

   u.area=GetArea(); *(__m128*)&u.position=*(__m128*)&position; *(__m128*)&u.direction=*(__m128*)&orientation; u.direction.z=0.0;

   { __declspec(align(16)) Math::Vector4f tmp; *(__m128*)&u.direction=*(__m128*)Vector3::Normalized((Vector3*)&tmp,(Vector3*)&u.direction); }

   RefreshGroundCache(); unsigned targetId=mc->moveTargetId; *(__m128*)&u.ground=*(__m128*)&ground; u.target=g_clientExoApp->GetObjectById(targetId);

   if (mc->Update(&u)) {

    if (IsControlled() && mc->GetPathPointCount()>0 && !mc->driven) {

     CameraMovementState* camera=(CameraMovementState*)g_clientExoApp->GetCamera();

     if (camera && !camera->flag && !camera->IsFloatAt0x4_NotNegative()) camera->value=0.5f;

    }

    if (!IsRootMotionClipHeld()) { UpdateController(dt,&u); SetOrientation((const __m128*)&u.direction); }

    else if (((SEffectsHolder*)&effects)->GetAnimation()) {

     AnimBase* anim=(AnimBase*)((SEffectsHolder*)&effects)->GetAnimation();

     RootMotion* root = &anim->rootMotion;

     if (root->clip && !root->clip->HasGobYaw()) {

      __declspec(align(16)) Vector3 v; v.x=orientation.x; v.y=orientation.y; v.z=orientation.z;

      float a=Vector3::ToAngle(&v); float b=Vector3::Elevation(&v);

      float c=Vector3::ToAngle((Vector3*)&u.direction); float d=Vector3::Elevation((Vector3*)&u.direction);

      __declspec(align(16)) Math::Vector4f q; Quaternion::FromYawPitchRoll(&q,c-a,d-b,0.0f); root->AddRotation(&q);

     }

    }

   } else if (IsControlled()) { CameraMovementState* camera=(CameraMovementState*)g_clientExoApp->GetCamera(); if (camera) { camera->flag=false; camera->value=-1.0f; } }

  }

 }

 CCObject::UpdateMovement(dt);

}


