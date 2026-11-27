#include "EC/Cutscene/Actor/ActionMoveSpline.h"

__forceinline double TimeValue(const volatile float &x) {
  double t = x;
  return t;
}

void __cdecl _invalid_parameter_noinfo();

// From
// src/Conversation/0x007D32F0_EC_Cutscene_Actor_ActionMoveSpline_Update.cpp
// FUNCTION: 0x007D32F0
void EC::Cutscene::Actor::ActionMoveSpline::Update(float dt, float tLocal) {
  struct {
    Math::Float4 in;
    Math::Float4 rot;
  } buffers;
  Math::Float4 &in = buffers.in;
  Math::Float4 &rot = buffers.rot;
  struct {
    float x, y;
  } values;
  float z;
  values.x = EvalCurve(0, tLocal);
  values.y = EvalCurve(1, tLocal);
  z = EvalCurve(2, tLocal);
  in.x = values.x;
  in.y = values.y;
  in.z = z;
  Actor *a = this->actor;
  Math::Float4 *r = (Math::Float4 *)Quaternion::RotateVector(
      (Vector3 *)&rot, &a->originOri, (Vector3 *)&in);
  __m128 s = _mm_load_ps(&r->x);
  s = _mm_add_ps(s, *(__m128 *)&a->originPos);
  *(__m128 *)&in = s;
  this->actor->SetStagePlace((const Math::Vector4f *)&in, 1);

  Curve *const &p2 = CurveAt(2);
  Curve *const &p1 = CurveAt(1);
  Curve *const &p0 = CurveAt(0);

  float t0 = (float)(TimeValue(tLocal) + start);
  rot.x = p0->SlopeAt(t0);
  float t1 = (float)(TimeValue(tLocal) + start);
  rot.y = p1->SlopeAt(t1);
  float t2 = (float)(TimeValue(tLocal) + start);
  rot.z = p2->SlopeAt(t2);
  *(__m128 *)&this->actor->travelSlope = *(__m128 *)&rot;
}

// From
// src/Conversation/0x007DA950_EC_Cutscene_Actor_ActionMoveSpline_ActionMoveSpline.cpp
// FUNCTION: 0x007DA950
EC::Cutscene::Actor::ActionMoveSpline::ActionMoveSpline(void *gffStruct,
                                                        void *actor)
    : EC::Cutscene::Actor::Action(static_cast<Gff4::StructReader *>(gffStruct),
                                  static_cast<Actor *>(actor)) {}
