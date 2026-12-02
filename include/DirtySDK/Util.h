#pragma once
// DirtySDK utility functions: Base64, the ds_ string and time helpers,
// MergeSort. All __cdecl. Read from the exe; the signatures were read from the
// instructions and the call sites (parameter names are descriptive). Functions
// that take values in registers (custom register conventions) cannot be declared
// in C++; they are listed at the end.

struct tm;

namespace DirtySDK
{

void __cdecl Base64Encode(unsigned int length, const unsigned char *input,
                          char *output); // 0x00445D20
int __cdecl Base64Decode(int length, const char *input,
                         char *output); // 0x00445E80
int __cdecl ds_snzprintf(char *buffer, int count, const char *format,
                         ...); // 0x0044B820
unsigned char *__cdecl ds_stristr(unsigned char *haystack,
                                  unsigned char *needle); // 0x0044B860
int __cdecl ds_stricmp(const char *a, const char *b);     // 0x0044B900
int __cdecl ds_strnicmp(const char *a, const char *b,
                        unsigned int count); // 0x0044B950
char *__cdecl ds_strnzcpy(char *dest, const char *source,
                          unsigned int count); // 0x0044B9B0
int __cdecl ds_strsubzcpy(char *dest, int size, const char *source,
                          int count);                              // 0x0044B9E0
int __cdecl ds_strnzcat(char *dest, const char *source, int size); // 0x0044BA30
tm *__cdecl ds_secstotime(tm *out, unsigned int seconds);          // 0x0044BA80
unsigned int __cdecl ds_timetosecs(const tm *time);                // 0x0044BC30
unsigned int __cdecl ds_strtotime(const char *text);               // 0x0044BCC0
void __cdecl MergeSort(void *context, char *base, int count, int size,
                       int (*compare)(void *, const void *,
                                      const void *)); // 0x0044F160

} // namespace DirtySDK
