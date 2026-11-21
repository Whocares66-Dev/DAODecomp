#include "Graphics/IMemoryFootprint.h"
#include "Multithreading/ScopedLock.h"
#include "ResourceHandle.h"

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

namespace ECBase {
class ECString {
public:
    bool EqualsNoCase(ECString* other);
};
}

namespace Multithreading {
template<class T>
class SynchSafePointer : public ResourceHandle {
public:
    T* Get() const;
    SynchSafePointer(const SynchSafePointer& other);
    ~SynchSafePointer() { Release(); }
    void CommitReference();
    void Release();
};
}

extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T>
class vector {
public:
    int unk0;
    T* first;
    T* last;
    T* end;
    static T s_default;

    __forceinline unsigned size() const {
        return first == 0 ? 0 : static_cast<unsigned>(last - first);
    }
    __forceinline T& operator[](unsigned i) { if (i >= size()) _invalid_parameter_noinfo(); return first[i]; }
    __forceinline T& AtOrDefault(unsigned i) {
        if (!first || i >= size()) {
            _ReadWriteBarrier();
            return s_default;
        }
        return (*this)[i];
    }
};
}

namespace Graphics {
class Material : public IMemoryFootprint {
public:
    virtual ECBase::ECString* vf08();
};

typedef Multithreading::SynchSafePointer<Material> MaterialHandle;

class MaterialManager : public IMemoryFootprint {
public:
    std::vector<MaterialHandle> materials;
    Multithreading::Mutex lock;
    static ECBase::ECString s_defaultMaterialName;
    MaterialHandle LoadMaterial(ECBase::ECString* name, void* resourceContext);
    MaterialHandle GetMaterial(ECBase::ECString* name, void* resourceContext);
};

// FUNCTION: 0x004F8370
MaterialHandle MaterialManager::GetMaterial(ECBase::ECString* name, void* resourceContext)
{
    unsigned i = 0;
    Multithreading::ScopedLock guard(&lock, true);
    unsigned count = materials.size();
    _ReadWriteBarrier();
    for (; i < count; ++i) {
        const MaterialHandle& entry = materials.AtOrDefault(i);
        if (entry.target) {
            Material* material = entry.Get();
            if (material->vf08()->EqualsNoCase(name)) {
                MaterialHandle found(entry);
                found.CommitReference();
                return found;
            }
        }
    }

    MaterialHandle loaded = LoadMaterial(name, resourceContext);
    if (!loaded.target && !name->EqualsNoCase(&s_defaultMaterialName))
        loaded.ResourceHandle::operator=(GetMaterial(&s_defaultMaterialName, resourceContext));
    loaded.CommitReference();
    return loaded;
}
}
