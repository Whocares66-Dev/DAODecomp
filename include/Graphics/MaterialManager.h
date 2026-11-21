#pragma once
#include "Multithreading/Mutex.h"
namespace Graphics { class IMemoryFootprint { public: virtual ~IMemoryFootprint() {} virtual void GetMemoryFootprint(int*, int*) = 0; }; }
#include "Multithreading/ScopedLock.h"
#include "ResourceHandle.h"
extern "C" void __cdecl _invalid_parameter_noinfo();
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
namespace ECBase { class ECString { public: bool EqualsNoCase(ECString*); }; }
namespace Graphics {
class Material : public IMemoryFootprint {
public:
 virtual ECBase::ECString* vf08();
 void RebindPasses();
 void SelectTechniques();
};
}
namespace Multithreading {
template<class T> class SynchSafePointer : public ResourceHandle {
public:
 SynchSafePointer();
 SynchSafePointer(const SynchSafePointer&);
 ~SynchSafePointer() { Release(); }
 T* Get() const;
 void CommitReference();
 void Release();
};
}
namespace Multithreading { template<> class __declspec(align(8)) SynchSafePointer<void> { public: int unk[2]; void Release(); }; }
namespace std {
template<class T> struct vector {
 int unk0; T* first; T* last; T* end;
 static T s_default;
 vector(int); ~vector();
 void erase_at(unsigned); void Clear(bool); void push_back(void*);
 __forceinline int size() const { if (first == 0) return 0; return (int)(last-first); }
 __forceinline T& operator[](unsigned i) { if (!(i < size())) _invalid_parameter_noinfo(); return first[i]; }
 __forceinline T& AtOrDefault(unsigned i) { if (first == 0 || i >= size()) return s_default; return (*this)[i]; }
};
class wstring { public: wchar_t buf[8]; int unk10; int size; int unk18; wstring(const wchar_t*); ~wstring(); };
}
namespace Graphics {
typedef Multithreading::SynchSafePointer<Material> MaterialHandle;
class MaterialManager : public IMemoryFootprint {
public:
 std::vector<MaterialHandle> IMemoryFootprint_data;
 Multithreading::Mutex lock;
 MaterialManager(); virtual ~MaterialManager();
 virtual void GetMemoryFootprint(int*, int*); virtual void PurgeExpired();
 void ReloadShaders(); void RebindMaterials(); void ReleaseAll(); static MaterialManager* Get();
 void AddMaterial(MaterialHandle);
 static ECBase::ECString s_defaultMaterialName;
 MaterialHandle LoadMaterial(ECBase::ECString*, void*);
 MaterialHandle GetMaterial(ECBase::ECString*, void*);
 void GetMaterial(Multithreading::SynchSafePointer<void>*, std::wstring*, void*);
 void LoadStandardMaterials();
};
}


