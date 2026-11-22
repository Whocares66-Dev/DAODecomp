#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
#include "Math/Matrix4x4f.h"
#include "Math/VectorUA4f.h"
#include "XMLParser3000/XMLNodeBuilder.h"
void __cdecl _invalid_parameter_noinfo();
namespace ECBase { template<class T> struct ECDynArray { static T s_default; }; }
namespace std {
template<class T> struct vector {
 int unk0; T *first, *last, *capacity;
 __forceinline unsigned size() const { if(!first) return 0; return last-first; }
 __forceinline T& At(unsigned i) {
 if(i < size()) { if(i >= size()) _invalid_parameter_noinfo(); return first[i]; }
 return ECBase::ECDynArray<T>::s_default;
 }

};
}
namespace GraphicsStructures {
class TransformBuilder : public XMLParser3000::XMLNodeBuilder { public:
 std::vector<float> TransformBuilder_data;
 bool flagA, flagB;
 void ApplyToMatrix(float*,float*,float*,float*);
 __forceinline unsigned size() { return TransformBuilder_data.size(); }

};
}
__forceinline void StoreVector(float* out, const float& x, const float& y, const float& z) {
 __declspec(align(16)) Math::Vector4f v;
 v.x=x; v.y=y; v.z=z;
 *(__m128*)out=*(__m128*)&v;
}
// FUNCTION: 0x00587F90
void GraphicsStructures::TransformBuilder::ApplyToMatrix(float* matrix,float* quatOut,float* vec4Out,float* vec) {
 if(flagA) {
  __declspec(align(16)) volatile Math::Vector4f values;
  unsigned n=size();
  for(unsigned i=0; i<n; ++i) (&values.x)[i]=TransformBuilder_data.At(i);
  Math::VectorUA4f q((const void*)&values.x);
  quatOut[0]=q.x; quatOut[1]=q.y; quatOut[2]=q.z; quatOut[3]=q.w;
  __declspec(align(16)) Math::Vector4f m[4];
  Math::Matrix4x4f::FromQuaternion(&m[0].x,&q.x);
  for(unsigned i=0;i<4;++i) for(unsigned j=0;j<3;++j) { if(i==j) matrix[i*4+j]*=(&m[0].x)[i*4+j]; else matrix[i*4+j]=(&m[0].x)[i*4+j]; }
 } else if(flagB) {
  matrix[0]*=TransformBuilder_data.At(0); (volatile float&)matrix[5]*=TransformBuilder_data.At(0); (volatile float&)matrix[10]*=TransformBuilder_data.At(0);
  StoreVector(vec,TransformBuilder_data.At(0),TransformBuilder_data.At(0),TransformBuilder_data.At(0));
 } else {
  matrix[3]=TransformBuilder_data.At(0); matrix[7]=TransformBuilder_data.At(1); matrix[11]=TransformBuilder_data.At(2);
  StoreVector(vec4Out,TransformBuilder_data.At(0),TransformBuilder_data.At(1),TransformBuilder_data.At(2));
 }
}


