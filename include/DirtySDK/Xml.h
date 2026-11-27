#pragma once
// DirtySDK Xml: the small in-place XML reader (a position is a pointer into the
// text). All __cdecl unless marked. Read from the exe; the signatures were read
// from the instructions and the call sites (parameter names are descriptive).
// Functions that take values in registers (LTCG register conventions) cannot be
// declared in C++; they are listed at the end.

namespace DirtySDK {

unsigned char *__cdecl XmlSkip(unsigned char *p);               // 0x0044FB60
const char *__cdecl XmlFind(const char *xml, const char *path); // 0x0044FD00
unsigned char *__cdecl XmlNext(unsigned char *p);               // 0x0044FEC0
int __cdecl XmlContentGetString(const char *xml, unsigned char *dest, int size,
                                const unsigned char *fallback);   // 0x0044FF70
int __cdecl XmlContentGetInteger(unsigned char *p, int fallback); // 0x004500A0
unsigned int __cdecl XmlContentGetAddress(unsigned char *text,
                                          unsigned int fallback); // 0x00450130
int __cdecl XmlAttribGetString(const char *xml, const char *name,
                               unsigned char *dest, int size,
                               const unsigned char *fallback); // 0x004501C0
int __cdecl XmlAttribGetInteger(const char *xml, const char *name,
                                int fallback); // 0x004502A0

// Register-convention functions (arguments in registers, set by their callers;
// not declarable):
//   0x0044F860 XmlDecodeEntity (eax,esi)
//   0x0044F950 XmlContent (eax)
//   0x0044F990 XmlAttribValue (ecx,eax)
//   0x0044FAE0 XmlIsCDataStart (eax,edi)
//   0x0044FB20 XmlIsCDataEnd (eax,edi)

} // namespace DirtySDK
