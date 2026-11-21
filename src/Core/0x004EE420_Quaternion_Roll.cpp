#include <math.h>
struct __declspec(align(16)) Vector3 {
 float x,y,z;
 Vector3(float a,float b,float c):x(a),y(b),z(c){}
 static __forceinline Vector3* UnitX(){static Vector3 s_vector(1,0,0);return &s_vector;}
 static __forceinline Vector3* UnitZ(){static Vector3 s_vector(0,0,1);return &s_vector;}
};
class Quaternion {
public:
 float x,y,z,w;
 Quaternion& operator=(const Quaternion& o){x=o.x;y=o.y;z=o.z;w=o.w;return *this;}
 Quaternion* FromAxisAngle(const float*,float);
 Vector3 GetXAxis();
 static Quaternion Multiply(const Quaternion&,const Quaternion&);
 static float Yaw(Quaternion*); static float Pitch(Quaternion*); static float Roll(Quaternion q);
};
// FUNCTION: 0x004EE420
float Quaternion::Roll(Quaternion q) {
 q = Multiply(*Quaternion().FromAxisAngle((float*)Vector3::UnitZ(), (float)(-Yaw(&q)*0.017453279346227646)),q);
 q = Multiply(*Quaternion().FromAxisAngle((float*)Vector3::UnitX(), (float)(-Pitch(&q)*0.017453279346227646)),q);
 float r=(float)atan2((double)-q.GetXAxis().z,(double)q.GetXAxis().x);
 return (float)(r*57.29582595825195);
}


