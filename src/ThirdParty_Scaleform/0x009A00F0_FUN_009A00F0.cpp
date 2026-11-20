#include <string.h> 
#include <intrin.h>
typedef struct {
 int FUN_0099FE80(const char*, int, int*);
 int FUN_009A00F0(const char*, int, char, int*);
} Unknown;
// Searches comma-separated entries until one succeeds.
// FUNCTION: 0x009A00F0
int Unknown::FUN_009A00F0(const char* __restrict text, int arg, char split, int* __restrict out) {
 char buffer[128];
 if (!split) return FUN_0099FE80(text, arg, out);

 int result = 0;
 const char* comma;
 do {
  comma = strchr(text, ',');
  const char* part;
  if (comma) {
   unsigned length = comma - text;
   if (length > 127) continue;
   strncpy_s(buffer, 127, text, length);
   buffer[length] = 0;
   part = buffer;
   text += length + 1;
  } else part = text;
  
  result = FUN_0099FE80(part, arg, out);
  if (result) break;
 } while (comma);
 return result;
}







