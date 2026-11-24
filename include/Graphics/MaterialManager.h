#pragma once
// Graphics::MaterialManager, from the exe (dev/2026-11-24-cluster-CO6.md):
// - 0x34 bytes deriving from IMemoryFootprint (GetMemoryFootprint 0x004F7CA0 adds 0x34; Get's singleton 0x00C30934).
// - +0x04: ECBase::ECDynArray<SynchSafePointer<Material>> (0x10): the constructor 0x004F7FF0 calls the count
//   constructor (0x004FC640, folded with MaterialState's), AddMaterial 0x004F80F0 push_back on this+4, PurgeExpired
//   0x004F7E40 RemoveAt (0x0057AB20), ReleaseAll 0x004F8060 Clear(false) (0x004F7F00).
// - +0x14: Multithreading::Mutex (0x20), Mutex(true, 0) in the constructor.
#include "Graphics/IMemoryFootprint.h"
#include "Multithreading/Mutex.h"
#include "Multithreading/ScopedLock.h"
#include "Multithreading/SynchSafePointer.h"
#include "ECBase/ECDynArray.h"

namespace ECBase { class ECString; }
namespace Graphics {
// No header of its own yet: what the manager calls.
class Material : public IMemoryFootprint {
public:
    virtual ECBase::ECString* vf08();  // slot 2: the material's name
    void RebindPasses();               // 0x005032D0
    void SelectTechniques();           // 0x005033B0
};

typedef Multithreading::SynchSafePointer<Material> MaterialHandle;

class MaterialManager : public IMemoryFootprint {
public:
    MaterialManager();                                              // 0x004F7FF0
    virtual ~MaterialManager();                                     // 0x004F7DB0
    virtual void GetMemoryFootprint(int*, int*);                    // 0x004F7CA0
    virtual void PurgeExpired();                                    // 0x004F7E40
    void ReloadShaders();                                           // 0x004F7B20
    void RebindMaterials();                                         // 0x004F7BF0
    void ReleaseAll();                                              // 0x004F8060
    static MaterialManager* Get();                                  // 0x004F8080
    void AddMaterial(MaterialHandle handle);                        // 0x004F80F0
    MaterialHandle LoadMaterial(ECBase::ECString* name, void* resourceContext);  // 0x004F8150
    MaterialHandle GetMaterial(ECBase::ECString* name, void* resourceContext);   // 0x004F8370
    void LoadStandardMaterials();                                   // 0x004F8500
    static ECBase::ECString s_defaultMaterialName;

    ECBase::ECDynArray<MaterialHandle> materials;                   // +0x04
    Multithreading::Mutex lock;                                     // +0x14
};
}
