#include <intrin.h>
class GRefCountBaseImpl {
public:
 int unk4, unk8, unkC;
 GRefCountBaseImpl() throw();
 bool SetRefCountMode(unsigned int);
 virtual ~GRefCountBaseImpl() throw();
};
class GFxResourceLib : public GRefCountBaseImpl {
public:
 GFxResourceLib() throw();
 int unk10, unk14;
};
class GFxResourceWeakLib {
public:
 int unk0, unk4, unk8;
 GFxResourceWeakLib(int) throw();
 void* operator new(unsigned int, void* p) throw() { GFxResourceWeakLib* w = (GFxResourceWeakLib*)p; w->unk4 = 0x56471e89; w->unk8 = 0x9fe1234a; return p; }
};
namespace GMemory { void* __stdcall Alloc(unsigned int); }
// Constructs the resource library and its weak library.
// FUNCTION: 0x0090C1D0
GFxResourceLib::GFxResourceLib() throw() {
 _ReadWriteBarrier();
 unk14 = 0;
 SetRefCountMode(1);
 GFxResourceWeakLib* weak = (GFxResourceWeakLib*)GMemory::Alloc(0x2c);
 unk10 = (int)(weak ? new (weak) GFxResourceWeakLib((int)this) : 0);
}



