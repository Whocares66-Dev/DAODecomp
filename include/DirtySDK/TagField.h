#pragma once
// DirtySDK tag lists: "name=value name=value" strings (case-insensitive names,
// value escapes with %XX, "$" prefix = hexadecimal). Every function is __cdecl;
// the separator is read from the globals 0x00BF1E98 / 0x00BF1E9C. Read from the
// exe; the signatures were read from the instructions and the call sites
// (parameter names are descriptive). Functions that take values in registers
// (LTCG register conventions) cannot be declared in C++; they are listed at the
// end.

namespace DirtySDK {

unsigned char *__cdecl
TagFieldReserve(unsigned char *record, int size, const unsigned char *name,
                int length); // 0x00443FC0; removes an old entry, returns where
                             // the new value goes
unsigned char *__cdecl TagFieldFind(unsigned char *record,
                                    unsigned char *name); // 0x004441A0
int __cdecl TagFieldGetDelim(unsigned char *value, unsigned char *dest,
                             int maxLen,
                             unsigned char *defaultValue); // 0x004442A0
int __cdecl TagFieldSetNumber(char *record, int size, const char *name,
                              int number);                      // 0x00444330
int __cdecl TagFieldGetNumber(const char *value, int fallback); // 0x00444430
unsigned int __cdecl TagFieldGetAddress(unsigned char *text,
                                        unsigned int fallback); // 0x004444A0
int __cdecl TagFieldGetString(unsigned char *value, unsigned char *dest,
                              int maxLen,
                              unsigned char *defaultValue); // 0x004444F0
int __cdecl TagFieldSetBinary(char *record, int size, const char *name,
                              const unsigned char *bytes,
                              int count); // 0x00444640
unsigned char *__cdecl TagFieldSplit(unsigned char *input,
                                     unsigned char *output,
                                     int size); // 0x004446E0
int __cdecl TagFieldDelete(unsigned char *record,
                           const unsigned char *name); // 0x00444780
int __cdecl TagFieldSetString(char *record, int size, const char *name,
                              const char *text); // 0x00444830

} // namespace DirtySDK
