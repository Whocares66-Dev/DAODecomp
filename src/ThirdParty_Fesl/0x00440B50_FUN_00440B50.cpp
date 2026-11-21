#include <string.h>
#include <new>
#include <intrin.h>
namespace Fesl { struct FeslDateTime { int data[3]; FeslDateTime(); FeslDateTime(const FeslDateTime&); FeslDateTime& operator=(const FeslDateTime&); }; }
namespace Physics { struct MemoryReadStream { int data[2]; void vfunction8(const char*); }; }
struct Record { char pad0[0x28]; char text1[32]; char pad48[4]; char text2[32]; int unk6C[2]; int value; Fesl::FeslDateTime date; int unk84; };
struct FeslAllocator { int unused; void* FUN_0041CE80(unsigned, int); };
namespace eastl { template<class T, class A> struct vector { T* first; T* last; T* end; A allocator; vector& FUN_0043FD80(const vector&); }; }
typedef eastl::vector<Record,FeslAllocator> RecordVector;
struct RecordMap { RecordVector records; char flag; __forceinline void operator=(const RecordMap& rhs) { records.FUN_0043FD80(rhs.records); flag=rhs.flag; } };
struct Input { char pad[0x3c]; int value; RecordMap map; };
struct Owner { char data[0x3c]; Owner* FUN_0043C190(const Input*); };
struct FeslDerived { Owner owner; int value; RecordMap map; FeslDerived(); void FUN_0043CE70(); };
struct List { List* next; List* prev; FeslAllocator allocator; void FUN_0043A8C0(); };
struct FeslLookup { Input* FUN_00439C00(const char*); };
struct Clock { virtual void f00(); virtual void f04(); virtual __int64 f08(); };
struct Service { virtual void f00(); virtual void f04(); virtual int f08(); virtual void f0c(); virtual void f10(); virtual void f14(); virtual void f18(); virtual void f1c(); virtual void f20(); virtual void f24(); virtual Clock* f28(); };
struct Manager { virtual void f00(); virtual void f04(); virtual void f08(); virtual void f0c(); virtual void f10(); virtual void f14(); virtual void f18(); virtual void f1c(); virtual void f20(); virtual void f24(); virtual void f28(); virtual void f2c(); virtual void f30(); virtual void f34(); virtual void f38(); virtual FeslLookup* f3c(); virtual void f40(); virtual void f44(); virtual Service* f48(); };
extern Manager* DAT_00C1D9E4;
Service* FUN_0041E260();
void* __stdcall FUN_0041CE80(unsigned, int);
struct TimeValue {
 __int64 value; int kind; int unkC;
 TimeValue() : value(0), kind(0) {}
 TimeValue(__int64 v) : value(v), kind(1) {}
};
struct RecordList {
 RecordList* next; RecordList* prev;
 int allocator;
 RecordList() { memset(&next,0,2*sizeof(next)); ((Physics::MemoryReadStream*)&allocator)->vfunction8("EASTL list"); next=this; prev=this; }
};
struct BaseC {
 virtual ~BaseC() throw();
 RecordList list;
};
#pragma pack(push,4)
struct Derived {
 virtual ~Derived() throw();
 int text1[8]; int text2[8]; int value; TimeValue time;
 Fesl::FeslDateTime date; BaseC member;
 Derived() { ((char*)text1)[0]=0; ((char*)text2)[0]=0; value=0; }
 Derived(const Derived&);
};
#pragma pack(pop)
struct Node { Node* next; Node* prev; Derived data; };
struct FeslObject { char pad0[4]; char key[32]; char pad24[4]; List list; void* FUN_00440B50(); };
// Copies records from the named lookup into the object's list.
// FUNCTION: 0x00440B50
void* FeslObject::FUN_00440B50() {
 List* head=&list; head->FUN_0043A8C0(); head->next=head; head->prev=head;
 struct { int local[30]; int storage[21]; } frame; FeslDerived& result = *(FeslDerived*)frame.storage; result.FeslDerived::FeslDerived();
 FeslLookup* lookup=DAT_00C1D9E4->f3c(); Input* input=lookup->FUN_00439C00(key);
 if(input) { result.owner.FUN_0043C190(input); result.value=input->value; result.map=input->map; }
 for(Record* p=result.map.records.first;p!=result.map.records.last;) {
  Derived& d = *(Derived*)frame.local; d.Derived::Derived();
  if(!p->text1) ((char*)d.text1)[0]=0; else strncpy((char*)d.text1,p->text1,32); if(!p->text2) ((char*)d.text2)[0]=0; else strncpy((char*)d.text2,p->text2,32); d.value=p->value;
  if(FUN_0041E260() && (FUN_0041E260()->f08()==5 || FUN_0041E260()->f08()==4)) { d.time=TimeValue(DAT_00C1D9E4->f48()->f28()->f08()); }
  if(&p->date) d.date=p->date;
  Node* n=(Node*)head->allocator.FUN_0041CE80(0x80,0); if(&n->data) n->data.Derived::Derived(d);
  n->next=(Node*)head; n->prev=(Node*)head->prev; head->prev->next=(List*)n; head->prev=(List*)n; ++p; d.Derived::~Derived();
 }
 result.FUN_0043CE70(); return pad24;
}


