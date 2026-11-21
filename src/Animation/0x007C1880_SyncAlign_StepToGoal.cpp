// best attempt, score 266 (0 = match), GPT-6.1 Terra (Codex): Best score 266, first difference +0x26: speed stack slot differs; later stack slots and x87 clamp code differ. Replaced arrays with structs to remove security cookie, used aligned SSE vector multiplication to match frame and arithmetic, and tried six distance clamp and six interpolation clamp source shapes; reversed interpolation comparison improved score from 304 to 266. Suspect local lifetime and temporary ordering determine stack slot allocation and x87 scheduling.
#include <xmmintrin.h>
class CCCreature;
struct SyncRecord { int pad0[3]; float rate; };
namespace Math {
struct Vector4f {
 float x,y,z,w;
 static void* __cdecl SubHomogeneous(void*,void*,void*);
 static void* __cdecl AddHomogeneous(void*,void*,void*);
 static float* __cdecl NormalizedXYZ(float*,float*);
};
float __cdecl HomogeneousLength(float*);
}
struct Quaternion { float x,y,z,w; static void* __cdecl Slerp(void*,void*,void*,float); };
struct Four { float x,y,z,w; };
struct Aligned { __m128 v; };
class SyncAlign { public:
 unsigned char StepToGoal(float,Math::Vector4f*,Quaternion*,Math::Vector4f*,Quaternion*,float,Math::Vector4f*,Quaternion*);
 int partnerId,followerId; CCCreature* owner; SyncRecord* record;
};
// FUNCTION: 0x007C1880
unsigned char SyncAlign::StepToGoal(float dt, Math::Vector4f* pos, Quaternion* rot, Math::Vector4f* goalPos, Quaternion* goalRot, float rateScale, Math::Vector4f* outPos, Quaternion* outRot)
{
 float speed = record->rate * rateScale;
 Four diff, normalized;
 Four r;
 Math::Vector4f::SubHomogeneous(&diff,goalPos,pos);
 r.x=((Four*)goalRot)->x; r.y=((Four*)goalRot)->y; r.z=((Four*)goalRot)->z; r.w=((Four*)goalRot)->w;
 float length=Math::HomogeneousLength(&diff.x);
 unsigned char done=1;
 float step=0;
 if (0.10000000149011612 < length) {
   step = speed * dt < length ? speed * dt : length;
   float t = 1.0f < step / length ? 1.0f : step / length;
   Four tmp;
   Four* q=(Four*)Quaternion::Slerp(&tmp,rot,goalRot,t);
   r.x=q->x; r.y=q->y; done=0; r.z=q->z; r.w=q->w;
 }
 float* n=Math::Vector4f::NormalizedXYZ(&normalized.x,&diff.x);
 __declspec(align(16)) Four norm;
 norm.x=n[0]; norm.y=n[1]; norm.z=n[2]; norm.w=n[3];
 __declspec(align(16)) Four scale;
 scale.x=step; scale.y=step; scale.z=step; scale.w=1.0f;
 *(__m128*)&norm = _mm_mul_ps(*(__m128*)&norm,*(__m128*)&scale);
 Four tmp;
 Four* p=(Four*)Math::Vector4f::AddHomogeneous(&tmp,pos,&norm);
 if ((void*)outPos != p) *(Four*)outPos=*p;
 ((Four*)outRot)->x=r.x; ((Four*)outRot)->y=r.y; ((Four*)outRot)->z=r.z; ((Four*)outRot)->w=r.w;
 return done;
}

