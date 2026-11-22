#pragma once
#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
#include "Math/Matrix4x4f.h"
#include "Math/VectorUA4f.h"
#include "XMLParser3000/XMLNodeBuilder.h"
#include <wchar.h>
void __cdecl _invalid_parameter_noinfo();
namespace ECBase {
template<class T> struct ECDynArray { static T s_default; void Clear(bool freeStorage); };
}
namespace std {
template<class T> struct vector {
 int unk0; T *first, *last, *end;
 vector(unsigned int count);
 void _Tidy() throw();
 ~vector() { _Tidy(); }
 void insert(void*, void*, T*, T*);
 __forceinline unsigned size() const { if(!first) return 0; return last-first; }
 __forceinline unsigned size() { if(!first) return 0; return last-first; }
 __forceinline unsigned capacity() { return first ? end-first : 0; }
 __forceinline T& At(unsigned i) {
  if(i < size()) { if(i >= size()) _invalid_parameter_noinfo(); return first[i]; }
  return ECBase::ECDynArray<T>::s_default;
 }
 __forceinline void push_back(T& v) { if (size() < capacity()) { T* p = last; *p = v; last = ++p; } else { T* p = last; if (first > p) _invalid_parameter_noinfo(); struct { int a,b; } result; insert(&result, this, p, &v); } }
};
}
namespace GraphicsStructures {
struct Vec4f { float x, y, z, w; Vec4f() : x(0.0f), y(0.0f), z(0.0f), w(1.0f) {} };
struct Vec3f { float x, y, z; Vec3f() : x(0.0f), y(0.0f), z(0.0f) {} };
class TransformBuilder : public XMLParser3000::XMLNodeBuilder {
public:
 TransformBuilder(bool a, bool b);
 virtual ~TransformBuilder();
 virtual void EndElement(const wchar_t* name);
 void ApplyToMatrix(float*,float*,float*,float*);
 __forceinline unsigned size() { return TransformBuilder_data.size(); }
 void ParseFloatList();
 std::vector<float> TransformBuilder_data;
 bool flagA, flagB;
 char pad_0022[0x4e];
 Vec4f rot;
 Vec3f vec;
 char pad_008c[0x14];
};
}

