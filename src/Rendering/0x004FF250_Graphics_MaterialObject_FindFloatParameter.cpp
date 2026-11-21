void _invalid_parameter_noinfo();
namespace Graphics { struct MaterialParameterNames { static MaterialParameterNames* Get(); unsigned int FindId(void*); }; }
namespace Core {
struct Iter {
 int* node; int idx; bool ok;
 __forceinline void* value() { int* p = (int* volatile&)node; if (!p) _invalid_parameter_noinfo(); int i = (volatile int&)idx; if (i != p[1]) return (void*)(i + 0x10); _invalid_parameter_noinfo(); return (void*)(i + 0x10); }
};
template<class K, class V> struct Map { void* TryFind(Iter*, unsigned int*); };
}
namespace Graphics { struct MaterialObject { char pad0[0xd0]; Core::Map<unsigned int,float> floatDefaults; float* FindFloatParameter(void*); }; }
// FUNCTION: 0x004FF250
float* Graphics::MaterialObject::FindFloatParameter(void* name) {
 MaterialParameterNames* names = MaterialParameterNames::Get();
 name = (void*)names->FindId(name);
 Core::Iter it;
 floatDefaults.TryFind(&it, (unsigned int*)&name);
 if (it.ok) return (float*)it.value();
 return 0;
}
