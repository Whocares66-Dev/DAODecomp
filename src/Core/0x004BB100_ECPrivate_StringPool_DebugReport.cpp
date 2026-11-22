#include "Multithreading/ScopedLock.h"
#include <stdio.h>
#include <wchar.h>
namespace ECPrivate {
void LogPrintf(const wchar_t*, ...);
struct Block { unsigned int size; unsigned short unk4; unsigned char shift; unsigned char flags; __forceinline unsigned int GetFlags() const { return flags; } __forceinline void SetFlags(unsigned int f) { flags = (unsigned char)f; } };
class Pool {
public:
 virtual ~Pool(); virtual bool FormatArena(); virtual void Reset(); virtual void WalkBlocks();
 virtual void* Allocate(unsigned int,unsigned int,unsigned int,int); virtual void* Reallocate(void*,unsigned int); virtual void Free(void*); virtual void* TakeFreeBlock(int);
 virtual void DebugReport(unsigned int,unsigned int,unsigned int,unsigned int);
 virtual void AddFreeBlock(void*); virtual void RemoveFreeBlock(void*); virtual unsigned int GetLargestFreeBlock(); virtual float GetFragmentation(); virtual unsigned int GetUsedBytes();
 Block* GetNextBlock(void*);
 char pad[0x50]; wchar_t name[64]; int id; void* arena; void* firstBlock; unsigned int arenaSize; char pad2[0x3c];
};
class StringPool : public Pool { public: virtual void DebugReport(unsigned int,unsigned int,unsigned int,unsigned int); unsigned int smallMax, mediumMax; int smallList, mediumList; };
}
static __forceinline wchar_t* contents(ECPrivate::Block* b) { __int64 mask = (1 << b->shift) - 1; return (wchar_t*)(unsigned int)((((__int64)(unsigned int)b + 16 + mask) & ~mask)); }
static __forceinline bool showBlock(ECPrivate::Block* b, unsigned int command, int& freeCount) {
 if (b->flags) {
  if ((command == 8 || command == 10) && (b->flags & 2)) return false;
  return true;
 }
 ++freeCount;
 return false;
}
// FUNCTION: 0x004BB100
void ECPrivate::StringPool::DebugReport(unsigned int command, unsigned int arg1, unsigned int arg2, unsigned int arg3) {
 wchar_t buffer[2048];
 Multithreading::ScopedLock lock((char*)this + 0x100, false); lock.Lock(-1);
 switch(command) {
 case 0: case 2: case 4: case 8: case 10: {
  LogPrintf(L"\nString Pool: %ls\n", name);
  unsigned int limit = mediumMax + 0x18; int count = 0, freeCount = 0;
  Block* b = GetNextBlock(0);
  while (b) {
   if (b->size < limit) {
    if (showBlock(b, command, freeCount)) {
     if (command != 4) { wchar_t* s = contents(b); _snwprintf(buffer,0x7ff,L"%p (S) : %ls, %ls\n",s,s,0); LogPrintf(buffer); }
     ++count;
    }
   }
   b = GetNextBlock(b);
  }
  LogPrintf(L"\n Total %d small strings allocated, %d are free. \n\n",count,freeCount);
  freeCount = count = 0;
  b = GetNextBlock(0);
  while (b) {
   if (b->size >= limit) {
    if (showBlock(b, command, freeCount)) {
     if (command != 4) { wchar_t* s = contents(b); _snwprintf(buffer,0x7ff,L"%p (L) : %ls, %ls\n",s,s,0); LogPrintf(buffer); }
     ++count;
    }
   }
   b = GetNextBlock(b);
  }
  LogPrintf(L"\n Total %d large strings allocated, %d are free. \n\n",count,freeCount);
  unsigned int used = GetUsedBytes();
  LogPrintf(L"Memory Used: %d / %d (%.1f%%)\n\n",used,arenaSize,(double)((float)used / (float)arenaSize * 100.0));
  break;
 }
 case 9: {
  LogPrintf(L"\nString Pool: %ls (sorted by contents)\r\n",name);
  unsigned int total = 0, length = 0;
  Block* b;
  for (b = GetNextBlock(0); b; b = GetNextBlock(b)) if (b->flags & 2) b->SetFlags(b->GetFlags() & ~2);
  for (b = GetNextBlock(0); b; b = GetNextBlock(b)) {
   if (b->flags && !(b->flags & 2)) {
    b->SetFlags(b->GetFlags() | 2); int count = 1; wchar_t* s = contents(b); unsigned int stringLength = wcslen(s); ++total; length += stringLength;
    for (Block* other = GetNextBlock(b); other; other = GetNextBlock(other)) {
     if (other->flags && !(other->flags & 2)) {
      wchar_t* t = contents(other);
      if (t && wcscmp(s,t) == 0) { ++count; other->SetFlags(b->GetFlags() | 2); length += wcslen(s); ++total; }
     }
    }
    _snwprintf(buffer,0x7ff,L"%d, %d, %ls\r\n",count,b->size * count,s); LogPrintf(buffer);
   }
  }
  LogPrintf(L"\n Total %d strings allocated.\r\n\r\n",total);
  unsigned int used = GetUsedBytes();
  LogPrintf(L"Memory Used: %d / %d (%.1f%%)\n",used,arenaSize,(double)((float)used / (float)arenaSize * 100.0));
  LogPrintf(L"Average string length: %d\n\n",length / total);
  break;
 }
 default: Pool::DebugReport(command,arg1,arg2,arg3); break;
 }
}

