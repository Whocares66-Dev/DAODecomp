#pragma once
#include <xmmintrin.h>
#include <math.h>
#include "Graphics/IWindInstanceContainer.h"
#include "Resources.h"
struct __declspec(align(16)) Vector3 { float x,y,z,w; __forceinline Vector3& operator=(const Vector3& src) { *(__m128*)this=*(__m128*)&src; return *this; } static __forceinline float* UnitX(); static Vector3* Normalized(Vector3* __restrict, const Vector3*); };

namespace ECBase { template<class T> class ECDynArray { public: static T s_default; T* data; unsigned count; __forceinline T& At(unsigned i) { if(i>=count) return s_default; return data[i]; } }; }
namespace Core { class PointerArray { public: void* data; unsigned count; void Free() throw(); }; }
template<class T> class FixedArray : public Core::PointerArray { public: FixedArray(unsigned); __forceinline ~FixedArray() throw() { Free(); } void Resize(unsigned); };
namespace GraphicsStructures {
class CSpeedTreeWind : public Graphics::IWindInstanceContainer {
public:
 class WindInstance { public:
 virtual ~WindInstance() {}
 char pad4[0x40]; float unk44,unk48; char pad4C[8]; float unk54,unk58; char pad5C[8]; float unk64,unk68; char pad6C[8]; float unk74,unk78; char pad7C[0x20];
 WindInstance(CSpeedTreeWind*); void SetMatrixAndLeafAngleCounts(int,int); void Advance(float,void*,bool,bool);
 };
 class OscillationParameters { public: float v[4]; OscillationParameters(); __forceinline float& operator[](int i) { return v[i]; } };
 typedef Vector3 ClothDirection;
 struct Vector3;
#define DAO_CSPEEDTREEWIND_CLOTH_PARAMETERS_SCOPE
#include "CSpeedTreeWind/ClothParameters.h"
#undef DAO_CSPEEDTREEWIND_CLOTH_PARAMETERS_SCOPE
 CSpeedTreeWind(int);
 virtual ~CSpeedTreeWind();
 virtual unsigned GetParam();
 virtual CSpeedTreeWind* GetWindInstance(unsigned);
 virtual void Advance(float,void*,bool,bool);
 void SetResponseAndLimit(float,float); void SetMaxBendAngle(float); void SetGustDurationMinMax(float,float);
 void SetBranchOscillationX(float,float,float,float); void SetBranchOscillationY(float,float,float,float); void SetLeafRocking(float,float,float,float); void SetLeafRustling(float,float,float,float);
 void GetGustDurationMinMax(float*,float*); float GetGustFrequency(); void SetStrengthAndDirection(float,void*,bool); void GetStrengthAndDirection(float*,void*);
 void SetNumWindMatricesAndLeafAngles(int,int); static void* Create(void*); bool LoadWnd(void*);
 void SetFloatPair_0x10(float,float); void SetFloat_0x20(float); void SetFloat2_0x24(float,float);
 float maxBendAngle,response,limit,unk10,unk14,gustDurationMin,gustDurationMax,gustFrequency,unk24,unk28;
 int windMatrixCount,leafAngleCount; float strength; char pad38[8];
 struct Direction { float x,y,z,w; Direction():x(0),y(0),z(0){} } direction;
 OscillationParameters branchOscillationX,branchOscillationY,leafRocking,leafRustling;
 ClothParameters clothParameters;
 FixedArray<unsigned> windInstances;
 char padD8[8];
}; }
