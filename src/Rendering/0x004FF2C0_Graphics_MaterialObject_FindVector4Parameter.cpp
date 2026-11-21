#include "Math/VectorUA4f.h"  // verified class header (tools/adopt.py)
namespace Math {  }
void _invalid_parameter_noinfo();
namespace Graphics { struct MaterialParameterNames { static MaterialParameterNames* Get(); unsigned int FindId(void*); }; }
namespace Core {
struct Iter {
 int* node; int idx; bool ok;
 __forceinline void* value() { int* p = (int* volatile&)node; if (!p) _invalid_parameter_noinfo(); int i = (volatile int&)idx; if (i != p[1]) return (void*)(i + 0x10); _invalid_parameter_noinfo(); return (void*)(i + 0x10); }
};
template<class K, class V> struct Map { void* Find(Iter*, unsigned int*); };
}
namespace Graphics { struct MaterialObject { char pad0[0xb0]; Core::Map<unsigned int,Math::VectorUA4f> vector4Defaults; void* FindVector4Parameter(void*); }; }
// FUNCTION: 0x004FF2C0
void* Graphics::MaterialObject::FindVector4Parameter(void* name) {
 MaterialParameterNames* names = MaterialParameterNames::Get();
 name = (void*)names->FindId(name);
 Core::Iter it;
 vector4Defaults.Find(&it, (unsigned int*)&name);
 if (it.ok) return it.value();
 return 0;
}


