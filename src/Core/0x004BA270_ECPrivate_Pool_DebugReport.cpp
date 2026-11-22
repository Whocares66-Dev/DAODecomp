#include <windows.h>
#include <string.h>
#include "Multithreading/ScopedLock.h"
namespace ECPrivate {
void LogPrintf(const wchar_t*, ...);
struct Block { unsigned int size; unsigned char tagA, tagB, unk6, flags; __forceinline unsigned int GetFlags() const {return flags;} __forceinline void SetFlags(unsigned int v) {flags=(unsigned char)v;} };
class Pool {
public:
 virtual ~Pool(); virtual bool FormatArena(); virtual void Reset(); virtual void WalkBlocks();
 virtual void* Allocate(unsigned int,unsigned int,unsigned int,int); virtual void* Reallocate(void*,unsigned int); virtual void Free(void*); virtual void* TakeFreeBlock(int);
 virtual void DebugReport(unsigned int,unsigned int,unsigned int,unsigned int); virtual void AddFreeBlock(void*); virtual void RemoveFreeBlock(void*);
 virtual unsigned int GetLargestFreeBlock(); virtual float GetFragmentation(); virtual unsigned int GetUsedBytes(); virtual unsigned int GetFreeBytes(); virtual bool ContainsAddress(void*); virtual void vf40(); virtual void AccumulateUsedByTag(unsigned int*); virtual bool SetSubPoolGranule(unsigned int); virtual int CreateSubPool(int,int,int,int); virtual void DestroySubPool(unsigned int);
 unsigned int freeLists[20]; wchar_t name[64]; int id; void* arena; void* firstBlock; unsigned int arenaSize, usableSize, alignShift, granule; int pad0[4]; Multithreading::Mutex mutex;
 void* GetNextBlock(void*); void PrintBlock(void*,void*);
};
}
// FUNCTION: 0x004BA270
void ECPrivate::Pool::DebugReport(unsigned int command, unsigned int arg1, unsigned int arg2, unsigned int arg3)
{
 Multithreading::ScopedLock lock(&mutex,false); lock.Lock(-1);
 LogPrintf(L"\nPool: %ls\n",name);
 switch(command) {
 case 0: case 2:
  for (Block* b=(Block*)GetNextBlock(0); b; b=(Block*)GetNextBlock(b))
   if ((command==0 || b->flags) && b->size>=arg1 && (arg2==0x7fffffff || b->tagA==arg2) && (arg3==0x7fffffff || b->tagB==arg3)) { PrintBlock(b,(void*)L"Block"); Sleep(0); }
  break;
 case 1: LogPrintf(L"Largest Free Block: %d bytes\n\n",GetLargestFreeBlock()); break;
 case 11: LogPrintf(L"Fragmentation: %.1f%%\n\n",GetFragmentation()); break;
 case 4: { unsigned int used=GetUsedBytes(); LogPrintf(L"Memory Used: %d / %d (%.1f%%)\n\n",used,arenaSize,(float)used/(float)arenaSize*100.0); break; }
 case 3: LogPrintf(L"Please enable allocation tracking with MEMMAN_TRACK_ALLOCS.\n\n"); break;
 case 5: {
  int n=0; unsigned int sum=0; bool hasUsed=false,hasFree=false; unsigned int step=granule>arg1 ? granule : arg1; wchar_t line[83];
  for(Block* b=(Block*)GetNextBlock(0);b;b=(Block*)GetNextBlock(b)) {
   sum+=b->size; if(!b->flags) hasFree=true; else hasUsed=true;
   if(sum>step) do { int c; if(hasUsed && hasFree) c=L'-'; else if(hasFree) c=L'.'; else c=L'*'; line[n++]=(wchar_t)c; if(n==81) {n=0;line[81]=L'\n';line[82]=0;LogPrintf(line);} sum-=step; hasUsed=false;hasFree=false; if(!b->flags) hasFree=true; else hasUsed=true; } while(sum>step);
  }
  if(n) {line[n]=L'\n';line[n+1]=0;LogPrintf(line);} LogPrintf(L"\n\n"); break;
 }
 case 13: {
  int used[20],freeCount[20]; memset(used,0,sizeof(used)); memset(freeCount,0,sizeof(freeCount));
  for(Block* b=(Block*)GetNextBlock(0);b;b=(Block*)GetNextBlock(b)) { int size=b->size; int i=0; while(size>0){size>>=1;++i;} if(i>=20)i=19; if(b->flags) ++used[i]; else ++freeCount[i]; }
  LogPrintf(L"Free Blocks:\n"); int total=0; for(int i=0;i<20;++i){LogPrintf(L"%d : %d\n",1<<i,freeCount[i]);total+=freeCount[i];} LogPrintf(L"\n\n%d free blocks. \n\nAllocated Blocks:\n",total);
  total=0; for(int j=0;j<20;++j){LogPrintf(L"%d : %d\n",1<<j,used[j]);total+=used[j];} LogPrintf(L"\n\n%d allocated blocks. \n\n",total);
 }
 case 6: for(Block* b=(Block*)GetNextBlock(0);b;b=(Block*)GetNextBlock(b)) if(b->GetFlags()) b->SetFlags(b->GetFlags()|2); break;
 case 7: for(Block* b=(Block*)GetNextBlock(0);b;b=(Block*)GetNextBlock(b)) if(b->GetFlags()&2) b->SetFlags(b->GetFlags()&~2); break;
 case 8: for(Block* b=(Block*)GetNextBlock(0);b;b=(Block*)GetNextBlock(b)) { unsigned int flags=b->GetFlags(); if(flags && !(flags&2)) PrintBlock(b,(void*)L"BLOCK"); } break;
 case 10: for(Block* b=(Block*)GetNextBlock(0);b;b=(Block*)GetNextBlock(b)) { unsigned int flags=b->GetFlags(); if(flags && !(flags&2)) PrintBlock(b,(void*)L"BLOCK"); } break;
 }
}
