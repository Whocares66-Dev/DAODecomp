#pragma once
// DirtySDK tag lists use case-insensitive names, %XX value escapes and a '$' prefix for hexadecimal data.
// The record separator and its enable flag are stored at 0x00BF1E98 and 0x00BF1E9C.

namespace DirtySDK
{

// Remove any existing entry and return the start of the new value.
char *__cdecl TagFieldReserve(char *record, int size, const char *name,
                              int length); // 0x00443FC0
const char *__cdecl TagFieldFind(const char *record,
                                 const char *name); // 0x004441A0
int __cdecl TagFieldGetDelim(unsigned char *value, unsigned char *dest, int maxLen,
                             unsigned char *defaultValue); // 0x004442A0
int __cdecl TagFieldSetNumber(char *record, int size, const char *name,
                              int number);                      // 0x00444330
int __cdecl TagFieldGetNumber(const char *value, int fallback); // 0x00444430
unsigned int __cdecl TagFieldGetAddress(unsigned char *text,
                                        unsigned int fallback); // 0x004444A0
int __cdecl TagFieldGetString(const char *value, char *dest, int maxLen,
                              const char *defaultValue); // 0x004444F0
int __cdecl TagFieldSetBinary(char *record, int size, const char *name, const unsigned char *bytes,
                              int count); // 0x00444640
unsigned char *__cdecl TagFieldSplit(unsigned char *input, unsigned char *output,
                                     int size); // 0x004446E0
int __cdecl TagFieldDelete(char *record,
                           const char *name); // 0x00444780
int __cdecl TagFieldSetString(char *record, int size, const char *name,
                              const char *text); // 0x00444830

} // namespace DirtySDK
