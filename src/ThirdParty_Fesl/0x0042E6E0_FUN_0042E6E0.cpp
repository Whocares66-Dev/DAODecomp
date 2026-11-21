#include <string.h>
#include <stddef.h>
void* __stdcall FUN_00421550(size_t);
void __fastcall FUN_004215A0(void*, void*, void*, int);
typedef void* (__thiscall *Allocate)(char**, size_t);
typedef void (__thiscall *Deallocate)(char**, void*, int);
template<class T> __forceinline const T& maxval(const T& a, const T& b) { return a < b ? b : a; }
__forceinline char* copyRange(const char* first, const char* last, char* out) { memmove(out, first, last-first); return out+(last-first); }
// Appends a range of characters to the buffer.
// FUNCTION: 0x0042E6E0
char** __fastcall FUN_0042E6E0(char** self, void*, const char* first, const char* last) {
 if (first != last) {
  size_t count = last - first;
  size_t length = self[1] - self[0];
  size_t capacity = self[2] - self[0] - 1;
  if (length + count > capacity) {
   size_t needed = length + count;
   size_t grown = capacity > 8 ? capacity * 2 : 8;
   size_t n = maxval(grown, needed) + 1;
   char* dst = (char*)((Allocate)FUN_00421550)(self, n);
   char* end = copyRange(self[0],self[1],dst);
   end = copyRange(first,last,end);
   *end = 0;
   int oldcapacity = self[2] - self[0];
   if (oldcapacity > 1) ((Deallocate)FUN_004215A0)(self, self[0], oldcapacity);
   self[0] = dst;
   self[1] = end;
   self[2] = dst + n;
  } else {
   copyRange(first+1,last,self[1]+1);
   self[1][count] = 0;
   *self[1] = *first;
   self[1] += count;
  }
 }
 return self;
}
