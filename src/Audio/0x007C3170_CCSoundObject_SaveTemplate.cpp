#include <string.h>
namespace std { template<class T> struct vector { vector(unsigned int n=0); void _Tidy() throw(); ~vector() throw() { _Tidy(); } void* _Myfirst; void* _Mylast; void* _Myend; char _Alval; }; }
namespace Gff4 {
class FieldType { public: unsigned int value; FieldType(unsigned int v):value(v){} FieldType(const FieldType& o):value(o.value){} };
class Template { public: int kind, fieldCount, unk8, unkC; std::vector<void*> fields; Template(int k):fields((memset(&kind,0,16),0)){kind=k;} ~Template() throw() {} void AddField(unsigned int id, FieldType typeWord); __forceinline void AddFieldInline(unsigned int id, unsigned int v){ AddField(id,FieldType(v)); } };
class RootedFile { public: int AddTemplate(Template*); };
}
class CCObject { public: static void __cdecl SaveSchema_IdTagPosition(void*, int); };
class CCSoundObject { public: static unsigned int __cdecl SaveTemplate(void*); };
// FUNCTION: 0x007C3170
unsigned int __cdecl CCSoundObject::SaveTemplate(void* schema) {
 Gff4::Template local(0x31444e53);
 CCObject::SaveSchema_IdTagPosition(&local,(int)schema);
 local.AddFieldInline(0x4204,0xe);
 local.AddFieldInline(0x4205,5);
 local.AddFieldInline(0x4206,0xe);
 local.AddFieldInline(0x4207,8);
 local.AddFieldInline(0x4208,8);
 local.AddFieldInline(0x4209,8);
 local.AddFieldInline(0x420a,8);
 local.AddFieldInline(0x420b,8);
 local.AddFieldInline(0x420c,8);
 local.AddFieldInline(0x420d,8);
 local.AddFieldInline(0x420e,8);
 local.AddFieldInline(0x420f,8);
 local.AddFieldInline(0x4210,5);
 local.AddFieldInline(0x4211,5);
 local.AddFieldInline(0x4212,8);
 local.AddFieldInline(0x4213,8);
 local.AddFieldInline(0x4214,8);
 local.AddFieldInline(0x4215,8);
 local.AddFieldInline(0x4216,5);
 local.AddFieldInline(0x4217,5);
 return ((Gff4::RootedFile*)schema)->AddTemplate(&local);
}
