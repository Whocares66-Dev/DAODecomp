#pragma once
// DirtySDK Xml: the small in-place XML reader (a position is a pointer into the
// text). All __cdecl unless marked. Read from the exe; the signatures were read
// from the instructions and the call sites (parameter names are descriptive).
// Functions that take values in registers (custom register conventions) cannot be
// declared in C++; they are listed at the end.

namespace DirtySDK
{

const char *__cdecl XmlSkip(const char *p);                     // 0x0044FB60
const char *__cdecl XmlFind(const char *xml, const char *path); // 0x0044FD00
const char *__cdecl XmlNext(const char *p);                     // 0x0044FEC0
int __cdecl XmlContentGetString(const char *xml, char *dest, int size,
                                const char *fallback);         // 0x0044FF70
int __cdecl XmlContentGetInteger(const char *p, int fallback); // 0x004500A0
unsigned int __cdecl XmlContentGetAddress(const char *text,
                                          unsigned int fallback); // 0x00450130
int __cdecl XmlAttribGetString(const char *xml, const char *name, char *dest, int size,
                               const char *fallback); // 0x004501C0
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
