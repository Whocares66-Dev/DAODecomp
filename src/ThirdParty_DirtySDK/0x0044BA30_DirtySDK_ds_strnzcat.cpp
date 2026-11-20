#include <intrin.h>
namespace DirtySDK {
// FUNCTION: 0x0044BA30
void ds_strnzcat(char* dest, const char* src, int size) {
 int index = 0; --size;
 if (size >= 0) {
  if (size > 0) do { if (!dest[index]) break; ++index; } while (index < size);
  _ReadWriteBarrier(); if (index < size) do {
   if (!*src) break;
   dest[index++] = *src++;
  } while (index < size);
  dest[index] = 0;
 }
}
}

