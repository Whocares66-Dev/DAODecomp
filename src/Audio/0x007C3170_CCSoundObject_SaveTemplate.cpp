#include <string.h>
// RootedFile's legacy vector declaration is independent of Template's VC8 vector.
#define vector RootedFileVector
#include "Gff4/RootedFile.h"
#undef vector
#include <vector>
// Complete the verified vector specialization's cleanup declarations.
#define end end; void _Tidy() throw(); ~vector() throw() { _Tidy(); }
#define Flag() Flag() const { return ((value >> 29) & 1) != 0; } __forceinline FieldType(unsigned int v) : value(v) {} __forceinline FieldType(const FieldType& t) : value(t.value) {} bool HeaderFlag()
#define Z() Z(int) {} Z()
#include "Gff4/Template.h"
#undef Flag
#undef Z
#undef end
inline Gff4::Template::Template(unsigned int id)
    : unkC(0), fields((memset(&templateId, 0, 16), 0)) { templateId = id; }
__forceinline void AddFieldInline(Gff4::Template& local, unsigned int id, unsigned int value) {
    Gff4::FieldType typeWord(value);
    local.AddField(id, typeWord);
}
class CCObject { public: static void __cdecl SaveSchema_IdTagPosition(void*, int); };
class CCSoundObject { public: static unsigned int __cdecl SaveTemplate(void*); };
// FUNCTION: 0x007C3170
unsigned int __cdecl CCSoundObject::SaveTemplate(void* schema) {
 Gff4::Template local(0x31444e53);
 CCObject::SaveSchema_IdTagPosition(&local,(int)schema);
 AddFieldInline(local,0x4204,0xe);
 AddFieldInline(local,0x4205,5);
 AddFieldInline(local,0x4206,0xe);
 AddFieldInline(local,0x4207,8);
 AddFieldInline(local,0x4208,8);
 AddFieldInline(local,0x4209,8);
 AddFieldInline(local,0x420a,8);
 AddFieldInline(local,0x420b,8);
 AddFieldInline(local,0x420c,8);
 AddFieldInline(local,0x420d,8);
 AddFieldInline(local,0x420e,8);
 AddFieldInline(local,0x420f,8);
 AddFieldInline(local,0x4210,5);
 AddFieldInline(local,0x4211,5);
 AddFieldInline(local,0x4212,8);
 AddFieldInline(local,0x4213,8);
 AddFieldInline(local,0x4214,8);
 AddFieldInline(local,0x4215,8);
 AddFieldInline(local,0x4216,5);
 AddFieldInline(local,0x4217,5);
 return ((Gff4::RootedFile*)schema)->AddTemplate(&local);
}
