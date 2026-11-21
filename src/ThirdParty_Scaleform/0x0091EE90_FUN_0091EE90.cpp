#include <intrin.h>
struct Ref;
struct RefVtable { void (__fastcall *addRef)(Ref*); void (__fastcall *release)(Ref*, int); };
struct Ref { int pad[2]; RefVtable* vt; };
struct Input { int pad[7]; Ref* ref; };
struct OwnerData { char pad[0x14]; int value; };
struct Owner { char pad[0x18]; OwnerData* data; };
class GFxLoaderTask { public: GFxLoaderTask(Owner*, int) throw(); virtual ~GFxLoaderTask() throw() {} int pad[6]; };
template<class T> class GFxLogBase { public: GFxLogBase() { _ReadWriteBarrier(); } virtual ~GFxLogBase() throw() {} };
class GFxStreamExt { public: char pad[0x284]; GFxStreamExt() throw(); };
__forceinline int zero_init() { _ReadWriteBarrier(); return 0; }
class GFxLoadProcess : public GFxLoaderTask, public GFxLogBase<GFxLoadProcess> {
public:
 int unk20, unk24; Ref* unk28; Input* unk2C; GFxStreamExt stream;
 int unk2B4, unk2B8, unk2BC, unk2C0, unk2C4, unk2C8, unk2CC, unk2D0, unk2D4, unk2D8, unk2DC, unk2E0, unk2E4, unk2E8;
 volatile unsigned unk2EC, unk2F0, unk2F4, unk2F8, unk2FC, unk300, unk304, unk308, unk30C; int unk310;
 GFxLoadProcess(Input*, Owner*, int) throw(); virtual ~GFxLoadProcess() throw();
};
// Initializes the load process, its stream, and its state.
// FUNCTION: 0x0091EE90
GFxLoadProcess::GFxLoadProcess(Input* a, Owner* b, int c) throw() : GFxLoaderTask(b, 0x20001), unk24(zero_init()), unk28((Ref*)zero_init()) {
 unk2EC=0; unk2F0=0; unk2F4=0; unk2F8=0; unk2FC=0; unk300=0; unk304=0; unk308=0; unk30C=0;
 unk20 = b->data ? b->data->value : 0;
 Ref* ref = a->ref; if (ref) ref->vt->addRef(ref);
 if (unk28) unk28->vt->release(unk28, 0);
 unk28=a->ref; unk2B8=c; unk2C=a; unk2E8=0; unk2B4=0; unk2E4=0; _ReadWriteBarrier();
 unk2F4 = (unk2F4 & 0x3fffffff) | 0x40000000;
 unk300 = (unk300 & 0x3fffffff) | 0x40000000;
 unk30C = (unk30C & 0x3fffffff) | 0x40000000; _ReadWriteBarrier();
 unk2BC=0; unk2C0=0; unk2C4=0; unk2C8=0; unk2CC=0; unk2D0=0; unk2D8=0; unk2D4=0; unk2E0=0; unk2DC=0; unk310=0;
}



