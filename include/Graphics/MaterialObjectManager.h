#pragma once
// Graphics::MaterialObjectManager, from the exe (dev/2026-11-24-cluster-CM.md):
// - 0x54 bytes deriving from IMemoryFootprint (Get's singleton;
// GetMemoryFootprint 0x004F7020 adds 0x54).
// - +0x04: WStringMap<SynchSafePointer<MaterialObject>> (0x30 bytes): the
// constructor 0x004F76B0 passes
//   SynchSafePointer(0) (0x00534A70) by value to 0x008100C0, the map's
//   constructor; the destructor 0x004F7730 calls 0x00458A20, the map's
//   destructor. The library's "RefHandle" in those names is this value type.
// - +0x34: Multithreading::Mutex (0x20 bytes), Mutex(1, 0).
#include "Graphics/IMemoryFootprint.h"
#include "Multithreading/Mutex.h"
#include "Multithreading/ScopedLock.h"
#include "Multithreading/SynchSafePointer.h"
#include "ECBase/ECString.h"
#include "WStringMap.h"
#undef GetObject // windows.h (through Mutex.h) maps it to GetObjectA/W; the
                 // member is GetObject

namespace Graphics
{
class MaterialObject;
class MaterialObjectInstance;
class MaterialObjectManager : public IMemoryFootprint
{
  public:
    typedef Multithreading::SynchSafePointer<MaterialObject> Handle;
    virtual ~MaterialObjectManager();                  // 0x004F7730
    virtual void GetMemoryFootprint(int *, int *);     // 0x004F7020
    static ECBase::ECString *GetDefaultMaterialName(); // 0x004F6F30
    void ReloadAll();                                  // 0x004F6F60
    Handle Find(const ECBase::ECString *name);                           // 0x004F7230
    Handle Load(const ECBase::ECString *name);         // 0x004F72D0 (`this` unused;
                                                       // GetObject passes it in ecx)
    void Clear();                                      // 0x004F7680
    MaterialObjectManager();                           // 0x004F76B0
    static MaterialObjectManager *Get();               // 0x004F77C0
    void Register(Handle *handle); // 0x004F7830
    Handle GetObject(const ECBase::ECString *name);                      // 0x004F78E0
    MaterialObjectInstance *CreateInstance(const ECBase::ECString *name); // 0x004F79E0

    WStringMap<Handle> materials; // +0x04
    Multithreading::Mutex mutex;  // +0x34
};
} // namespace Graphics

// A material instance created by name.
__forceinline Graphics::MaterialObjectInstance *CreateNamedMaterialInstance(Graphics::MaterialObjectManager *manager,
                                                                            const ECBase::ECString &name)
{
    return manager->CreateInstance(&name);
}
