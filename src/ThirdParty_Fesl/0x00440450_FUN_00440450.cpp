#include <intrin.h>
extern int DAT_00AE1A8C, DAT_00AE199C, DAT_00AE57B0, DAT_00AE57A8, DAT_00AE5774, DAT_00AE570C, DAT_00AE5760, DAT_00AE5720, DAT_00AE52EC, DAT_00AE1C00, DAT_00AE55F0;
class FUN_0041E300 { public: void Remove(int); };
class FeslContainer { public: void Remove(int); };
extern FUN_0041E300* DAT_00C1D9E4;
extern FeslContainer* DAT_00C1DA20;
void __stdcall FUN_0041CEC0(void*, int);
struct FeslRecord { char data[100]; };
void __stdcall FUN_0043F250(FeslRecord*, FeslRecord*);
class FeslList { public: void Clear() throw(); __forceinline ~FeslList() throw() { Clear(); } int pad[3]; };
class List { public: void FUN_0043A8C0(); void FUN_0043F110(); };
class FeslDate { public: int pad[3]; ~FeslDate() throw(); };
namespace Fesl { class FeslDate { public: int pad[3]; ~FeslDate() throw(); }; }
struct FeslAllocator { int unk0; int* unk4; void FUN_0041CEC0(void*, int); __forceinline void release(int* p, int* const& end) { if(p != unk4) FUN_0041CEC0(p,(end-p)*4); } };
// Data base of the buffer identified by vtable DAT_00AE52EC.
// The table tag records identity without proposing an unknown source class name.
template<const int& Table> struct StorageForVtable;
template<> struct StorageForVtable<DAT_00AE52EC> {
 int* unk4; int* unk8; int* unkC; FeslAllocator unk10;
 int pad18[10];
 __forceinline ~StorageForVtable() throw() { if(unk4) unk10.release(unk4,unkC); }
};
struct FeslBuffer: StorageForVtable<DAT_00AE52EC> {
 virtual ~FeslBuffer() throw() { _ReadWriteBarrier(); unk8=unk4; }
};
// Each type is identified by its observed vtable; these are not proposed source names.
template<const int& Table> struct ReceiverForVtable;
template<const int& Table> struct ListBase {
 __forceinline virtual ~ListBase() throw() {}
 virtual int vf04()=0;
 virtual void* vf08(const char*)=0;
 virtual void* vf0C(int)=0;
 virtual void vf10(void*)=0;
};
template<> struct ReceiverForVtable<DAT_00AE570C>: ListBase<DAT_00AE570C> {
 virtual ~ReceiverForVtable() throw() { list.FUN_0043A8C0(); }
 virtual int vf04(); virtual void* vf08(const char*); virtual void* vf0C(int); virtual void vf10(void*);
 List list; int pad[2];
};
template<> struct ReceiverForVtable<DAT_00AE5720>: ListBase<DAT_00AE5720> {
 virtual ~ReceiverForVtable() throw() {}
 virtual int vf04(); virtual void* vf08(const char*); virtual void* vf0C(int); virtual void vf10(void*);
 Fesl::FeslDate list;
};
template<> struct ReceiverForVtable<DAT_00AE5760>: ListBase<DAT_00AE5760> {
 virtual ~ReceiverForVtable() throw() { list.FUN_0043F110(); }
 virtual int vf04(); virtual void* vf08(const char*); virtual void* vf0C(int); virtual void vf10(void*);
 List list; int pad[2];
};
struct FeslBase { virtual ~FeslBase() throw(); };
template<> struct ReceiverForVtable<DAT_00AE55F0>: FeslBase {
 __forceinline virtual ~ReceiverForVtable() throw() {}
};
template<> struct ReceiverForVtable<DAT_00AE1A8C> {
 __forceinline virtual ~ReceiverForVtable() throw() {}
};
template<> struct ReceiverForVtable<DAT_00AE199C> {
 __forceinline virtual ~ReceiverForVtable() throw() {}
};
struct FeslVector {
 FeslRecord *begin, *end, *cap; int allocator;
 __forceinline ~FeslVector() throw() {
  typedef void (__thiscall *RangeFn)(void*, FeslRecord*, FeslRecord*);
  ((RangeFn)FUN_0043F250)(this,begin,end);
  FeslRecord** v=&begin;
  if(*v) ((void (__thiscall *)(void*,void*,int))FUN_0041CEC0)(v+3,*v,(*(v+2)-*v)*100);
 }
};
template<> class ReceiverForVtable<DAT_00AE57B0>: public ReceiverForVtable<DAT_00AE55F0>, public ReceiverForVtable<DAT_00AE1A8C>, public ReceiverForVtable<DAT_00AE199C> {
public:
 char padC[0x2c]; int unk38,unk3C,unk40; char pad44[12];
 ReceiverForVtable<DAT_00AE570C> list50;
 ReceiverForVtable<DAT_00AE5760> list60;
 ReceiverForVtable<DAT_00AE5720> list70;
 ReceiverForVtable<DAT_00AE570C> list80;
 ReceiverForVtable<DAT_00AE5720> list90;
 FeslBuffer bufferA0;
 FeslVector vectorE0; int unkF0; FeslDate listF4; FeslList list100;
 virtual ~ReceiverForVtable() throw();
};
// Unregisters the object and destroys its owned lists, buffer, and vector.
// Its three vtables identify the class; no source class name is known.
// FUNCTION: 0x00440450
ReceiverForVtable<DAT_00AE57B0>::~ReceiverForVtable() throw() {
 DAT_00C1D9E4->Remove((int)(ReceiverForVtable<DAT_00AE1A8C>*)this);
 DAT_00C1DA20->Remove((int)(ReceiverForVtable<DAT_00AE199C>*)this);
 unk38=0; unk3C=0; unk40=0;
}
