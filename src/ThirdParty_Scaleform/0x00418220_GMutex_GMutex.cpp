#include <new>
class GAcquireInterface;
class GRefCountBaseImpl { public: int unk4; int unk8; int unkC; virtual ~GRefCountBaseImpl() throw(); };
class GWaitable : public GRefCountBaseImpl { public: void* handlers; GWaitable(bool) throw(); virtual ~GWaitable() throw(); virtual bool IsSignaled() const; virtual GAcquireInterface* GetAcquireInterface(); };
class GAcquireInterface { public: virtual void vf00(); virtual bool TryAcquire(); virtual bool CanAcquire(); virtual void TryAcquireCommit(); virtual bool TryAcquireCancel(); };
class GMutex : public GWaitable, public GAcquireInterface { public: GAcquireInterface* impl; GMutex(bool,bool) throw(); virtual ~GMutex() throw(); virtual bool IsSignaled() const; virtual GAcquireInterface* GetAcquireInterface(); virtual void vf00(); virtual bool CanAcquire(); virtual bool TryAcquire(); virtual bool TryAcquireCancel(); };
class GMutex_AreadyLockedAcquireInterface : public GAcquireInterface { public: GMutex_AreadyLockedAcquireInterface(GMutex*, bool) throw(); };
class GMemory { public: static void* __stdcall Alloc(unsigned int); };
// FUNCTION: 0x00418220
GMutex::GMutex(bool first, bool second) throw() : GWaitable(second) {
    void* p = GMemory::Alloc(0x14);
    impl = p ? new (p) GMutex_AreadyLockedAcquireInterface(this, first) : 0;
}



