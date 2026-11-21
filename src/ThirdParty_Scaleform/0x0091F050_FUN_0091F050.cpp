#include <windows.h>
class GMemory { public: static void __stdcall Free(void*); };
class GRefCountBaseImpl { public: virtual ~GRefCountBaseImpl() throw(); };
class GFxTask : public GRefCountBaseImpl { public: int unk8[5]; virtual ~GFxTask() throw() {} };
class GFxLoaderTask : public GFxTask { public: void* unk18; virtual ~GFxLoaderTask() throw(); };
template<class T> class GFxLogBase { public: virtual ~GFxLogBase() throw() {} };
class GFxStream { public: char data[0x1c]; ~GFxStream() throw(); };
template<class T> struct GArrayDataBase { T* data; unsigned size, capacity; void Clear(); ~GArrayDataBase() throw() { Clear(); } };
struct ArrayPair { int raw[6]; __forceinline ~ArrayPair() throw() { int count=2; int* p=raw+count*3; int i=count-1; for(;i>=0;--i) { unsigned c=p[-1]; p-=3; unsigned f=c>>30; p[1]=0; if (!(f ? (((unsigned char)(f>>1)&1) && (c&0x3fffffff)>0 || (f&1)) : false)) { p[2]=c&0xc0000000; if(p[0]) GMemory::Free((void*)p[0]); p[0]=0; } else if(p[0]) GMemory::Free((void*)p[0]); } } };
struct UnkOwner;
struct UnkVTable { void* unk0; void (__fastcall *release)(UnkOwner*, int); };
struct UnkOwner { int unk0[2]; UnkVTable* unk8; };
struct OwnerPtr { UnkOwner* p; ~OwnerPtr() throw() { if(p) p->unk8->release(p,0); } };
struct RefPtr { LONG* p; ~RefPtr() throw() { LONG* q=p; if(InterlockedExchangeAdd(q+2,-1)-1==0) GMemory::Free(q); } };

struct StreamData { GFxStream stream; char pad4c[0x260]; RefPtr unk2ac; RefPtr unk2b0; __forceinline ~StreamData() throw() {} };
class GFxLoadProcess : public GFxLoaderTask, public GFxLogBase<GFxLoadProcess> {
public:
 int unk20; OwnerPtr unk24; OwnerPtr unk28; int unk2c; StreamData streamData; GRefCountBaseImpl* unk2b4; char pad2b8[0x34];
 ArrayPair arrays; GArrayDataBase<int> unk304;
 virtual ~GFxLoadProcess() throw();
};

// Releases the load process and its owned resources.
// FUNCTION: 0x0091F050
GFxLoadProcess::~GFxLoadProcess() throw() { if (unk2b4) delete unk2b4; }


