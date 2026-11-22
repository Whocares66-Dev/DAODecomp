#include <math.h>
#include <stdlib.h>
#include "Math/Matrix4x4f.h"
__forceinline Math::Matrix4x4f& Math::Matrix4x4f::operator=(const Math::Matrix4x4f& src) { memcpy(this, &src, sizeof(*this)); return *this; }
namespace ECBase { template<class T> struct ECStaticArray { T* data; unsigned count; static T s_default; T& At(unsigned i) { if (i >= count) return s_default; return data[i]; } }; template<class T> struct ECDynArray { T* data; unsigned count; static T s_default; T& At(unsigned i) { if (i >= count) return s_default; return data[i]; } }; }
namespace GraphicsStructures {
class CSpeedTreeWind {
public:
 float unk0, maxBendAngle, response, limit, unk10, unk14, gustDurationMin, gustDurationMax, gustFrequency, unk24, unk28;
 char pad2c[8]; float strength; char pad38[0x18];
 char branchOscillationX[0x10], branchOscillationY[0x10], leafRocking[0x10], leafRustling[0x10];
 class WindInstance {
 public:
  struct Smoother { float target, value, unk8, unkc; void Advance(float,float,float); };
  struct Oscillation { float unk0; ECBase::ECStaticArray<float> values; void Fill(void*,float,float); };
  void* vtable; CSpeedTreeWind* owner; float unk8, unkC, unk10;
  Oscillation osc1, osc2, osc3, osc4;
  Smoother smooth1, smooth2, smooth3, smooth4;
  float unk84; ECBase::ECDynArray<Math::Matrix4x4f> windMatrices, leafAngleMatrices; float phase;
  static float s_phaseRate;
  void Advance(float time, float* cameraDirection, bool a, bool b);
 };
};
}
using namespace GraphicsStructures;
// FUNCTION: 0x00A56BC0
void CSpeedTreeWind::WindInstance::Advance(float time, float* cameraDirection, bool a, bool b)
{
 float dt = time - unk8; unk8 = time;
 if (unk10 < time) {
  unkC = 0.0f;
  double chance = owner->gustFrequency * dt;
  if ((double)rand() / 32767.0 < chance) {
   float r = (float)((double)rand() / 32767.0);
   unkC = ((owner->unk14-owner->unk10)*r+owner->unk10)*owner->strength;
   r = (float)((double)rand() / 32767.0);
   float duration = (owner->gustDurationMax-owner->gustDurationMin)*r+owner->gustDurationMin;
   unk10 = duration + time;
  }
 }
 smooth1.target = owner->strength + unkC;
 if (smooth1.target > 1.0f) smooth1.target=1.0f;
 if (smooth1.target < 0.0f) smooth1.target=0.0f;
 smooth1.Advance(dt, owner->response, owner->limit);
 if (smooth1.value > 1.0f) smooth1.value=1.0f;
 if (smooth1.value < 0.0f) smooth1.value=0.0f;
 smooth2.Advance(dt,owner->response,owner->limit);
 smooth3.Advance(dt,owner->response,owner->limit);
 smooth4.Advance(dt,owner->response,owner->limit);
 float p1=(float)pow(smooth1.value,owner->unk24);
 float p2=(float)pow(smooth1.value,owner->unk28);
 float len=smooth3.value*smooth3.value+smooth2.value*smooth2.value+smooth4.value*smooth4.value;
 if (len != 0.0f) len=(float)sqrt(len);
 unk84=p1*owner->maxBendAngle*len;
 osc1.Fill(owner->branchOscillationX,dt,p1);
 osc2.Fill(owner->branchOscillationY,dt,p1);
 osc3.Fill(owner->leafRocking,dt,p2);
 osc4.Fill(owner->leafRustling,dt,p2);
 if (a) {
  float angle=-(float)atan2(smooth2.value,smooth3.value), s,c;
  DAO_SinCos(angle,&s,&c);
  float x=-c, y=-s;
  Math::Matrix4x4f temp;
  unsigned count=windMatrices.count;
  for (unsigned i=0;i<count;++i) {
   float& bend = osc2.values.At(i);
   windMatrices.At(i).RotateAxis(bend+unk84,x,y,0.0f);
   temp.RotateAxis(osc1.values.At(i),-y,x,0.0f);
   windMatrices.At(i) = windMatrices.At(i).Multiply3x3(temp);
  }
 }
 if (b) {
  float z=(float)atan2(cameraDirection[1],cameraDirection[0])*57.295780181884766;
  float y=-(float)asin(cameraDirection[2])*57.295780181884766;
  unsigned count=leafAngleMatrices.count;
  for (unsigned i=0;i<count;++i) {
   Math::Matrix4x4f& m=leafAngleMatrices.At(i);
   m.v[0]=1; m.v[1]=0; m.v[2]=0; m.v[3]=0; m.v[4]=0; m.v[6]=0; m.v[7]=0; m.v[8]=0; m.v[9]=0; m.v[5]=1; m.v[10]=1.1f; m.v[11]=0; m.v[12]=0; m.v[13]=0; m.v[14]=0; m.v[15]=1;
   m.RotateZ(z); m.RotateY(y); m.RotateZ(osc4.values.At(i)); m.RotateX(osc3.values.At(i));
  }
 }
 phase += (float)pow(smooth1.value,1.0f)*s_phaseRate*dt;
}





