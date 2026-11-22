// Isolate the legacy string layout supplied by the shader header from the STL string.
#define wstring MaterialShaderNameLayout
#include "Graphics/MaterialShader.h"
#undef wstring
#include "ECBase/ECString.h" 
extern "C" void __cdecl _invalid_parameter_noinfo();
class Stub { public: ECBase::ECString* GetAddress_0x4(); Stub* GetDword_0x0(); void FUN_004C0DB0(); void FUN_004C2510(const std::wstring&); };
// Keep the original out-of-line string lifetime calls and stack buffer protection.
class LocalShaderName {
public:
 char storage[sizeof(std::wstring)];
 __forceinline LocalShaderName(const std::wstring& value) { ((Stub*)storage)->FUN_004C2510(value); }
 __forceinline ~LocalShaderName() { ((Stub*)storage)->FUN_004C0DB0(); }
 __forceinline std::wstring* text() { return (std::wstring*)storage; }
};
namespace Multithreading { template<class T> class SynchSafePointer { public: T* ptr; int flag; T* Get(); SynchSafePointer(const SynchSafePointer&); ~SynchSafePointer() { Release(); } void MakeStrong(); void Release(); }; }
namespace ECBase { template<class T> struct ECDynArray {
 int unk0; T* first; T* last; T* cap;
 __forceinline unsigned size() const { return first == 0 ? 0 : last-first; }
 __forceinline T& operator[](unsigned i) { if (!(i < size())) _invalid_parameter_noinfo(); return first[i]; }
 __forceinline T& AtOrDefault(unsigned i, T& def) { if (i < size()) return (*this)[i]; return def; }
}; }
namespace Graphics {
class MaterialShaderManager { public:
 Multithreading::SynchSafePointer<MaterialShader> GetPixelShader(const std::wstring& name);
 Multithreading::SynchSafePointer<MaterialShader> LoadPixelShader(const std::wstring* name, const Multithreading::SynchSafePointer<MaterialShader>* existing);
 int pad0[5]; ECBase::ECDynArray<Multithreading::SynchSafePointer<MaterialShader> > pixelShaders;
 static Multithreading::SynchSafePointer<MaterialShader> s_defaultPixelShader;
}; }
extern unsigned char g_forceSimplePixelShader;
// FUNCTION: 0x004FE680
Multithreading::SynchSafePointer<Graphics::MaterialShader> Graphics::MaterialShaderManager::GetPixelShader(const std::wstring& name) {
 LocalShaderName local(name);
 if (g_forceSimplePixelShader == 1) ((ECBase::ECString*)local.text())->Assign(L"SimplePixelShader.psh");
 unsigned count = pixelShaders.size();
 for (unsigned i = 0; i < count; ++i) {
  Multithreading::SynchSafePointer<MaterialShader>* other = &pixelShaders.AtOrDefault(i, s_defaultPixelShader);
  if (other->ptr && ((Stub*)other)->GetDword_0x0()->GetAddress_0x4()->EqualsNoCase((ECBase::ECString*)local.text())) {
   Multithreading::SynchSafePointer<MaterialShader> tmp(*other); tmp.MakeStrong(); return tmp;
  }
 }
 return LoadPixelShader(local.text(), 0);
}



