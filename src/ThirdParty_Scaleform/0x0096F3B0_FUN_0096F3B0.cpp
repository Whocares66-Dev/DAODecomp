#include <string.h>
#include "GRenderer.h"  // verified class header (tools/adopt.py)
namespace GMemory { void __stdcall Free(void*); void* __stdcall Alloc(unsigned); void* __stdcall Realloc(void*, unsigned); }
class GMatrix2D { public: char data[24]; void SetIdentity(); };
class Cxform { public: char data[32]; Cxform(); };
struct Element { GMatrix2D matrix; Cxform color; unsigned n; char pad[8]; char unk44; char pad45[3]; };
class FUN_0096EE80_Context { public: Element* data; unsigned size; unsigned capacity; void FUN_0096EE80(unsigned); void FUN_0096F3B0(unsigned);
 __forceinline void Reserve(unsigned n, unsigned value, unsigned cap) {
 unsigned flags=value>>30;
 if(flags) { if((unsigned char)(flags>>1)&1) { if(n < cap) return; } if((flags&1) && !n) return; }
 *(volatile unsigned*)&capacity=(value&0xc0000000)|n;
 if(!n) { Element* p = *(Element* volatile*)&data; if(p) GMemory::Free(p); data=0; }
 else if(data) data=(Element*)GMemory::Realloc(data,n*72);
 else { unsigned bytes=n*72; data=(Element*)GMemory::Alloc(bytes); memset(data,0,bytes); }
 } };
// Resizes the array and initializes newly added elements.
// FUNCTION: 0x0096F3B0
void FUN_0096EE80_Context::FUN_0096F3B0(unsigned n) {
 unsigned newSize = *(volatile unsigned*)&n; unsigned oldCapacity = capacity; unsigned oldSize = size; unsigned cap = oldCapacity & 0x3fffffff;
 size = newSize;
 if (!n) {
  Reserve(0, oldCapacity, cap);
 } else if (newSize > (oldCapacity & 0x3fffffff) || newSize <= (cap >> 1)) FUN_0096EE80((newSize >> 2) + newSize);
 if (oldSize < newSize) {
  unsigned offset = oldSize * 72; unsigned count = newSize - oldSize;
  do {
   Element* e = (Element*)((char*)data + offset);
   if (e) { e->matrix.SetIdentity(); e->color.Cxform::Cxform(); e->n = 0x40000; e->unk44 = 0; }
   offset += 72;
  } while (--count);
 }
}



