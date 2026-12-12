#pragma once

#include <stddef.h>
#include "ECBase/ECDynArray.h"
#include "Multithreading/Mutex.h"
namespace Multithreading
{
template <class T> class SynchSafePointer;
}

namespace Multithreading
{

// The holder list behind every SynchSafePointer target (0x38 bytes; constructor
// 0x004FA3D0): the vftable at +0, the holders at +4 (an
// ECDynArray<SynchSafePointer<?>*>: the list nulls the last holder through
// SynchSafePointer::operator=(T*) 0x00458420; its default 0x00C309B0 is read
// only by Back 0x004FA180; built with its count constructor 0x0040D610), the
// strong count at +0x14 and the Mutex at +0x18 (0x20 bytes).
class SynchSafePointerListBase
{
  public:
    virtual ~SynchSafePointerListBase();
    virtual bool IsUnreferenced() const;
    void RemoveHolder(const void *holder, bool weak); // 0x004D7220
    // the holder's address goes into the list as its id (0x004D7360; 0x004F45B0
    // is the const copy): the exe converts it into a temporary in the argument's
    // slot before the push
    void AddHolder(const void *holder, bool weak);
    void AddHolder(const void *holder, bool weak) const;
    unsigned int ReleaseStrong();
    unsigned int AcquireStrong();
    SynchSafePointerListBase();
    void Remove(const void *holder, bool weak); // 0x00538C90
    // the holder list's size in bytes (Material::GetMemoryFootprint 0x00503410
    // calls it on its list base). The body 0x004D7C20 is folded with other
    // byte-size getters (the address library's Stub::GetVectorByteSize_0x8).
    int GetListByteSize();
    mutable ECBase::ECDynArray<SynchSafePointer<void> *> holders; // +0x04
    mutable unsigned int strongCount;                             // +0x14
    mutable Mutex mutex;                                          // +0x18
};

} // namespace Multithreading
