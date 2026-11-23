#pragma once
#include <string.h>
#include "dao_vc8_intrin.h"
#include <math.h>
#include <stdlib.h>
#include <dao_x87.h>
#include "Math/Matrix4x4f.h"
#include "Math/VectorUA4f.h"
namespace Graphics { class IWindInstance { public: virtual ~IWindInstance() {} virtual void vf04()=0; virtual void GetSmoothedOscillationValues(float*)=0; virtual void vf0C()=0; virtual void* GetWindMatrix(unsigned)=0; virtual void vf14()=0; virtual void* GetLeafAngleMatrix(unsigned)=0; virtual bool GetRustleAngles(void*)=0; virtual bool GetRockAngles(void*)=0; virtual float GetElapsedTime()=0; virtual void* GetOwnerParameters()=0; }; }
namespace ECBase {
template<class T> struct ECStaticArray { T* data; unsigned count; static T s_default; T& At(unsigned i) { return i>=count?s_default:data[i]; } };
template<class T> struct ECDynArray { T* data; unsigned count; static T s_default; T& At(unsigned i) { return i>=count?s_default:data[i]; } void Resize(unsigned); };
}
namespace Core { class PointerArray { public: void Free() throw(); }; }
template<class T> class FixedArray { public: FixedArray(unsigned); void Free() throw(); ~FixedArray() throw() { Free(); } T* data; unsigned count; };
namespace Math { class Matrix4x4fArray { public: Matrix4x4fArray(unsigned); void Free() throw(); ~Matrix4x4fArray(); void Clear(); void Resize(unsigned); Matrix4x4f* data; unsigned count; Matrix4x4f& At(unsigned i) { return i>=count?ECBase::ECDynArray<Matrix4x4f>::s_default:data[i]; } }; }
struct S1 { float a; S1():a(0.0f) {} };
namespace GraphicsStructures {
struct ClothParameters { int unk[16]; };
class CSpeedTreeWind { public:
 float unk0, maxBendAngle, response, limit, unk10, unk14, gustDurationMin, gustDurationMax, gustFrequency, unk24, unk28;
 char pad2c[8]; float strength; char pad38[0x18];
 char branchOscillationX[0x10], branchOscillationY[0x10], leafRocking[0x10], leafRustling[0x10];
 ClothParameters clothParameters;
 class WindInstance;
};
class CSpeedTreeWind::WindInstance : public Graphics::IWindInstance { public:
 struct Smoother { float target,value,unk8,unkc; void Advance(float,float,float); };
 struct Oscillation { float unk0; ECBase::ECStaticArray<float> values; void Fill(void*,float,float); };
 WindInstance(void* owner); virtual ~WindInstance(); virtual void vf04(); virtual void GetSmoothedOscillationValues(float*); virtual void vf0C(); virtual void* GetWindMatrix(unsigned); virtual void vf14(); virtual void* GetLeafAngleMatrix(unsigned); virtual bool GetRustleAngles(void*); virtual bool GetRockAngles(void*); virtual float GetElapsedTime(); virtual void* GetOwnerParameters();
 void SetMatrixAndLeafAngleCounts(int,int); void Advance(float,float*,bool,bool); static float s_phaseRate;
 CSpeedTreeWind* owner; float unk8,unkC,unk10; S1 s14; FixedArray<unsigned> field_0x18; float unk20; FixedArray<unsigned> field_0x24; float unk2C; FixedArray<unsigned> rockAngles; float unk38; FixedArray<unsigned> rustleAngles; Math::VectorUA4f v44,v54,v64,v74; float unk84; Math::Matrix4x4fArray windMatrices,leafAngleMatrices; float phase;
}; }



