#include <windows.h>
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
namespace GMemory { void* __stdcall Alloc(unsigned); void __stdcall Free(void*); }
struct RCPtr { int* p; void FUN_0090F560(const unsigned short*, int); void FUN_0090F610(const char*, int); };
struct GFile;
struct GFileVtbl { void* slots[6]; int (__thiscall *size)(GFile*); void* slots2[3]; void (__thiscall *read)(GFile*, void*, int); };
struct GFile { GFileVtbl* vtable; };
int** __fastcall FUN_0090F280(int**);


void FUN_00930B10(unsigned char*, int, RCPtr*);
// Reads text from a file, detects its encoding, and converts it into the output.
// FUNCTION: 0x0094EFC0
bool FUN_0094EFC0(GFile* file, RCPtr* out, int* size) {
 *size = file->vtable->size(file);
 if (!*size) return false;
 RCPtr str;
 FUN_0090F280(&str.p);
 unsigned short* data = (unsigned short*)GMemory::Alloc(*size);
 file->vtable->read(file, data, *size);
 int length = *size;
 unsigned short bom = *data;
 if (bom == 0xfeff) {
  unsigned short* p = data + 1;
  int n = length / 2 - 1;
  for (int i=0; i<n; ++i) { p[i] = p[i]; }
  str.FUN_0090F560(p, n);
 } else if (bom == 0xfffe) {
  unsigned short* p = data + 1;
  int n = length / 2 - 1;
  for (int i=0; i<n; ++i) p[i] = (p[i] << 8) | (p[i] >> 8);
  str.FUN_0090F560(p, n);
 } else {
  char* p = (char*)data;
  if (length > 2 && (unsigned char)p[0] == 0xef && (unsigned char)p[1] == 0xbb && (unsigned char)p[2] == 0xbf) str.FUN_0090F610(p + 3, length - 3);
  else str.FUN_0090F610(p, length);
 }
 FUN_00930B10((unsigned char*)(str.p+3), *str.p & 0x7fffffff, out);
 GMemory::Free(data);
 int* release = str.p;
 if (InterlockedExchangeAdd((LONG*)(release+2), -1) - 1 == 0) GMemory::Free(release);
 return true;
}






