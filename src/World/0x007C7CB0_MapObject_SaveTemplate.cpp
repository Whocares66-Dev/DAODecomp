#include <string.h>
namespace std {
template<class T> struct vector { vector(unsigned int n=0); void _Tidy() throw(); ~vector() throw() { _Tidy(); } void* _Myfirst; void* _Mylast; void* _Myend; char _Alval; };
}
namespace Gff4 {
class FieldType { public: unsigned int value; FieldType(unsigned int v):value(v){} FieldType(const FieldType& o):value(o.value){} };
class Template { public: int kind, fieldCount, unk8, unkC; std::vector<void*> fields; Template(int k):fields((memset(&kind,0,16),0)){kind=k;} ~Template() throw() {} void AddField(unsigned int id, FieldType typeWord); __forceinline void AddFieldInline(unsigned int id, unsigned int v){ AddField(id,FieldType(v)); } };
class RootedFile { public: int AddTemplate(Template*); };
unsigned int __cdecl DefineMapLocationStruct(void*);
unsigned int __cdecl DefineMapTravelPointStruct(void*);
}
class CGameObject { public: static void __cdecl DefineObjectIdField(void*, ...); };
class MapObject { public: static int SaveTemplate(Gff4::RootedFile*); };
// FUNCTION: 0x007C7CB0
int MapObject::SaveTemplate(Gff4::RootedFile* rf) {
 unsigned int locId=Gff4::DefineMapLocationStruct(rf);
 unsigned int travelId=Gff4::DefineMapTravelPointStruct(rf);
 Gff4::Template local(0x4f50414d);
 CGameObject::DefineObjectIdField(&local,rf);
 local.AddFieldInline(0x4192,locId | 0xc0000000);
 local.AddFieldInline(0x419c,travelId | 0xc0000000);
 local.AddFieldInline(0x419d,travelId | 0xc0000000);
 local.AddFieldInline(0x4190,0xe);
 local.AddFieldInline(0x4191,0xe);
 return rf->AddTemplate(&local);
}
