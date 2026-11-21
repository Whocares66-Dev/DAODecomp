extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std { class wstring { public: wstring(const wstring&); ~wstring(); char pad[0x1c]; }; }
namespace ECBase { class ECString { public: bool EqualsNoCase(ECString*); ECString* Assign(const wchar_t*); }; }
namespace Graphics { class MaterialShader { public: ECBase::ECString* GetName(); }; }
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
 std::wstring local(name);
 if (g_forceSimplePixelShader == 1) ((ECBase::ECString*)&local)->Assign(L"SimplePixelShader.psh");
 unsigned count = pixelShaders.size();
 for (unsigned i = 0; i < count; ++i) {
  Multithreading::SynchSafePointer<MaterialShader>* other = &pixelShaders.AtOrDefault(i, s_defaultPixelShader);
  if (other->ptr && other->Get()->GetName()->EqualsNoCase((ECBase::ECString*)&local)) {
   Multithreading::SynchSafePointer<MaterialShader> tmp(*other); tmp.MakeStrong(); return tmp;
  }
 }
 return LoadPixelShader(&local, 0);
}



