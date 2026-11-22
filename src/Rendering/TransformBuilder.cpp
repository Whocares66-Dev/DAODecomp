#include "../../include/GraphicsStructures/TransformBuilder.h"

void __cdecl _invalid_parameter_noinfo();

__forceinline void StoreVector(float* out, const float& x, const float& y, const float& z) {
 __declspec(align(16)) Math::Vector4f v;
 v.x=x; v.y=y; v.z=z;
 *(__m128*)out=*(__m128*)&v;
}

namespace std {
template<class C> struct char_traits;
}

namespace std {
template<class C> class allocator;
}

namespace std {
class ios_base { public: ~ios_base(); void clear(int, bool); };
}

namespace std {
template<class C, class Tr = char_traits<C> > class basic_istream { public: void get(wchar_t&); basic_istream& operator>>(float&); };
}

namespace std {
template<class C, class Tr = char_traits<C> > class basic_ostream {};
}

namespace std {
template<class C, class Tr = char_traits<C>, class A = allocator<C> > class basic_stringstream { public:
 int* vb; int data[0x84/4];
 basic_stringstream();
 ~basic_stringstream() { ((ios_base*)this)->~ios_base(); }
};
}

namespace std {
template<class C, class Tr> basic_ostream<C,Tr>& operator<<(basic_ostream<C,Tr>&, const C*);
}

int __fastcall FUN_004D29C0(std::basic_istream<wchar_t>*);

unsigned char __fastcall FUN_004D29D0(std::basic_istream<wchar_t>*);

int __cdecl isdigit(int);

#include <stddef.h>
namespace {
typedef GraphicsStructures::TransformBuilder StdLayoutClass0;
typedef char StdOffset0_TransformBuilder_data[offsetof(StdLayoutClass0, TransformBuilder_data) == 0x10 ? 1 : -1];
typedef char StdOffset0_flagA[offsetof(StdLayoutClass0, flagA) == 0x20 ? 1 : -1];
typedef char StdOffset0_flagB[offsetof(StdLayoutClass0, flagB) == 0x21 ? 1 : -1];
typedef char StdOffset0_pad_0022[offsetof(StdLayoutClass0, pad_0022) == 0x22 ? 1 : -1];
typedef char StdOffset0_rot[offsetof(StdLayoutClass0, rot) == 0x70 ? 1 : -1];
typedef char StdOffset0_vec[offsetof(StdLayoutClass0, vec) == 0x80 ? 1 : -1];
}

// From src/Rendering/0x00587F90_GraphicsStructures_TransformBuilder_ApplyToMatrix.cpp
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

// From src/Rendering/0x00588960_GraphicsStructures_TransformBuilder_TransformBuilder.cpp
// FUNCTION: 0x00588960
GraphicsStructures::TransformBuilder::TransformBuilder(bool a, bool b) : XMLParser3000::XMLNodeBuilder(), TransformBuilder_data(0), flagA(a), flagB(b) {
}

// From src/Rendering/0x005889F0_GraphicsStructures_TransformBuilder_TransformBuilder.cpp
// FUNCTION: 0x005889F0
GraphicsStructures::TransformBuilder::~TransformBuilder() {
    ((ECBase::ECDynArray<void*>*)&TransformBuilder_data)->Clear(false);
}

// From src/Rendering/0x00589440_GraphicsStructures_TransformBuilder_ParseFloatList.cpp
// FUNCTION: 0x00589440
void GraphicsStructures::TransformBuilder::ParseFloatList() {
 std::basic_stringstream<wchar_t> ss;
 wchar_t ch; float v;
 const wchar_t* savedText = (const wchar_t*)XMLNodeBuilder_data.unk8;
 int state;
 std::ios_base* ios = (std::ios_base*)((char*)&ss + ss.vb[1]);
 state = *(void**)((char*)ios + 0x28) ? 0 : 4;
 ios->clear(state, false);
 std::operator<<(*(std::basic_ostream<wchar_t>*)((char*)&ss+8), savedText);
 std::basic_istream<wchar_t>& in = *(std::basic_istream<wchar_t>*)&ss;
 for (;;) {
  int d = isdigit(FUN_004D29C0(&in));
  while (!d && (wchar_t)FUN_004D29C0(&in) != L'.' && (wchar_t)FUN_004D29C0(&in) != L'-' && !FUN_004D29D0(&in)) {
   in.get(ch); d = isdigit(FUN_004D29C0(&in));
  }
  if (FUN_004D29D0(&in) == 1) break;
  in >> v;
  TransformBuilder_data.push_back(v);
 }
}

// From src/Rendering/0x00589AD0_GraphicsStructures_TransformBuilder_EndElement.cpp
// FUNCTION: 0x00589AD0
void GraphicsStructures::TransformBuilder::EndElement(const wchar_t* name)
{
    if (_wcsicmp(name, L"Translation") != 0) {
        if (_wcsicmp(name, L"Rotation") != 0) {
            if (_wcsicmp(name, L"Scale") != 0) {
                return;
            }
        }
    }
    ParseFloatList();
}

