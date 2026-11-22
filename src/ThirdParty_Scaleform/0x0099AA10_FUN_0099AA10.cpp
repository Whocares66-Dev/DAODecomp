#include "GRefCountBaseImpl.h"
#include "GFxResource.h"
namespace GMemory { void __stdcall Free(void*); }
struct Callback;
struct Callbacks { void (__fastcall *add)(Callback*); void (__fastcall *release)(Callback*, int); };
struct Callback { int a,b; Callbacks* ops; };
struct FormatPtr { Callback* ptr; FormatPtr() : ptr(0) {} __forceinline FormatPtr& operator=(Callback* p) { if(ptr) ptr->ops->release(ptr,0); ptr=p; return *this; } operator Callback*() const { return ptr; } };
class GFxTextFormat;
struct GFxTextAllocator { GFxTextFormat* FUN_0098B7D0(GFxTextFormat* volatile); };
struct AllocatorPtr { GFxTextAllocator* ptr; __forceinline AllocatorPtr(GFxTextAllocator* p) { if(p) ((Callback*)p)->ops->add((Callback*)p); ptr=p; } operator GFxTextAllocator*() const { return ptr; } };
GFxTextAllocator* __fastcall FUN_00989E90(void*);
int** __fastcall FUN_0090F280(int**);
struct Aee0Item { int fields[8]; int id; short w; Aee0Item(GFxTextAllocator*); void FUN_0098BD20(GFxTextAllocator*, Callback*); };
struct Unnamed0091FE90 { int fields[20]; unsigned char flags; Unnamed0091FE90() { int n=4; unsigned char* tag=(unsigned char*)this+12; do { *tag=0; tag+=16; } while(--n>=0); flags=0; } Unnamed0091FE90(const Unnamed0091FE90&); Unnamed0091FE90* FUN_0091FE90(const Unnamed0091FE90&); };
struct Entry { int a,b,c,d,e,key; int rest[3]; unsigned char type; Entry() { d=0; e=0; key=0; type=0; a=0; c=0; b=0; } };
struct FUN_009DBEF0_t { Entry* FUN_009DC580(Entry* volatile); };
typedef Unnamed0091FE90 Data;
Data FUN_00998F20();
struct Inner;
void* __fastcall FUN_009940B0(Inner*);
struct ScaleformWrapper { void FUN_0099ED30(int); };
struct SharedString { int a,b; volatile LONG refs; };
struct Detail { int refs; ScaleformWrapper* owner; int pad; SharedString* str; int pad10; GFxResource* res14; GFxResource* res18; };
class GFxTextFormat : public GRefCountBaseImpl {
public:
 int* str10; int* str14; Callback* cb; Detail* detail; unsigned color; short a24,a26; char a28,pad29; short a2a;
 GFxTextFormat(); ~GFxTextFormat() throw();
};
__forceinline GFxTextFormat::GFxTextFormat() { FUN_0090F280(&str10); FUN_0090F280(&str14); cb=0; detail=0; color=0xff000000; a24=0; a26=0; a28=0; a2a=0; SetRefCountMode(1); }
__forceinline GFxTextFormat::~GFxTextFormat() throw() { Detail* d=detail; if(d && --d->refs==0) { if(d->owner) d->owner->FUN_0099ED30((int)d); if(d->res18) d->res18->Release(); if(d->res14) d->res14->Release(); SharedString* s=d->str; if(InterlockedExchangeAdd(&s->refs,-1)-1==0) GMemory::Free(s); GMemory::Free(d); } if(cb) cb->ops->release(cb,0); SharedString* s=(SharedString*)str14; if(InterlockedExchangeAdd(&s->refs,-1)-1==0) GMemory::Free(s); s=(SharedString*)str10; if(InterlockedExchangeAdd(&s->refs,-1)-1==0) GMemory::Free(s); }

struct Inner { int pad[4]; char* object; };
struct Param { int pad[4]; Inner* inner; };
class GFxTextCompositionString : public GRefCountBaseImpl {
public:
 FormatPtr format; Param* param; AllocatorPtr allocator; Aee0Item item; int unk44; char unk48; char pad49a,pad49b,pad49c; Unnamed0091FE90 data; int keys[10]; char unkC8;
 GFxTextCompositionString(Param*) throw();
};
// Initializes the composition string, format, and default style entries.
// FUNCTION: 0x0099AA10
GFxTextCompositionString::GFxTextCompositionString(Param* p) throw() : param(p), allocator(FUN_00989E90(p->inner->object)), item(FUN_00989E90(p->inner->object)), unk44(0), unk48(0) {


 unkC8=0;
 FUN_009DBEF0_t* table;
 GFxTextFormat fallback;
 GFxTextFormat* fmt=*(GFxTextFormat**)(p->inner->object+0x24);
 if(!fmt) fmt=&fallback;
 Callback* result=(Callback*)allocator.ptr->FUN_0098B7D0(fmt);
 format=result;
 item.FUN_0098BD20(allocator,format);
 table=(FUN_009DBEF0_t*)FUN_009940B0(param->inner);
 for(int j=0;j<10;j++) { Entry entry; keys[j]=table->FUN_009DC580(&entry)->key; }
 data.FUN_0091FE90(FUN_00998F20());
}



















